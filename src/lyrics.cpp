#include "lyric_sources.h"
#include "audio/ffmpeg_reader.h"
#include <mutex>
#include <sstream>
#include <shlwapi.h>
#include <xmllite.h>
namespace pm {
namespace {
double timestamp(View tag){
    if(tag.empty()||tag.size()>32)return -1;
    auto unit=tag.ends_with(L"ms")?.001:1.;
    if(tag.ends_with(L"s"))tag.remove_suffix(unit==1?1:2);
    if(tag.empty()||tag.find_first_not_of(L"0123456789:.")!=View::npos)return -1;
    double time=0;
    for(int field=0;field<3;++field){
        auto split=tag.find(L':');
        auto value=Str(tag.substr(0,split));
        wchar_t* end{};
        double part=wcstod(value.c_str(),&end);
        if(value.empty()||*end||part<0||part*unit>=360000||(field&&part>=60))return -1;
        time=60*time+part;
        if(split==View::npos)return time*unit<360000?time*unit:-1;
        tag.remove_prefix(split+1);
    }
    return -1;
}
// Only start-only LRC needs an estimate. Learn a typical pace from neighbouring
// vocal lines, excluding long pauses. Count CJK syllables independently of
// whitespace and never give combining marks or a trailing surrogate extra time.
double vocalUnits(View text){
    double units=1.25;
    for(auto c:text){
        if(c<=32||(c>=0x300&&c<=0x36f)||(c>=0xdc00&&c<=0xdfff)||iswpunct(c))continue;
        if((c>=0x3040&&c<=0x30ff)||(c>=0xac00&&c<=0xd7af)||(c>=0x3400&&c<=0x9fff))units+=1;
        else units+=.26;
    }
    return units;
}
bool rest(View s){
    if(s.empty()||s.find_first_not_of(L" \r\n\t\u00a0\u3000♪♫♬♩…・.·—-[]()【】")==View::npos)return true;
    if(s.size()<3||s.size()>64||!View(L"[（(【").contains(s.front())||!View(L"]）)】").contains(s.back()))return false;
    auto name=lower(trim(s.substr(1,s.size()-2)));
    return name==L"instrumental"||name==L"interlude"||name==L"間奏"||name==L"nhạc dạo"||name==L"dạo nhạc";
}
void addCaption(Lyric& line,View language,View text){
    auto value=trim(text);
    if(value.empty()||value==line.text||line.captions.size()>=12||value.size()>4096)return;
    if(!line.caption(language).empty())return;
    line.captions.push_back({Str(language.substr(0,32)),std::move(value)});
}
void indexCaptions(Lyrics& result){
    if(result.language.empty()&&std::ranges::any_of(result.lines,[&](auto& l){return result.japanese(l.text);}))
        result.language=L"ja";
    for(auto& line:result.lines)for(auto& c:line.captions){
        if(result.captionLanguages.size()==12)return;
        if(std::ranges::find(result.captionLanguages,c.language)==result.captionLanguages.end())
            result.captionLanguages.push_back(c.language);
    }
}
// ytm-rs split_part and line_synced_parts_with. Text positions for
// DirectWrite are UTF-16, but durations count Unicode scalar values and
// exclude spaces. A line without word times fades in 50 ms apart.
void prepareTokens(Lyric& line){
    auto split=[&](LyricCue cue,bool timed){
        auto space=[](wchar_t c){return iswspace(c)||c==L'\u3000'||c==L'\xa0';};
        auto visible=[&](wchar_t c){return !space(c)&&!(c>=0xdc00&&c<=0xdfff);};
        auto count=std::count_if(line.text.begin()+cue.first,line.text.begin()+cue.last,visible);
        if(!count)return;
        size_t n=0;
        auto boundary=[&]{
            if(!timed)return cue.start+line.tokens.size()*.05;
            return cue.start+std::round((cue.end-cue.start)*n*1000./count)*.001;
        };
        for(size_t j=cue.first;j<cue.last;){
            if(space(line.text[j])){++j;continue;}
            size_t first=j;
            auto start=boundary();
            while(j<cue.last&&!space(line.text[j]))n+=visible(line.text[j++]);
            line.tokens.push_back({start,timed?boundary():start,first,j,cue.backing});
        }
    };
    if(line.words.empty())split({line.time,line.time,0,line.text.size()},false);
    else for(auto word:line.words)split(word,true);
}
void finishLyrics(Lyrics& result){
    if(!result.timed){indexCaptions(result);return;}
    auto& lines=result.lines;
    // A TTML paragraph can start during the instrumental pickup. If all
    // visible text is timed, its first vocal span defines the real onset.
    std::unordered_map<double,double> vocalStarts;
    for(auto& line:lines){
        // A separate timed whitespace (or a music-note span) is not a
        // vocal cue. Keep its space in the text and its pause in the clock.
        std::erase_if(line.words,[&](auto& word){
            return word.first>=word.last||word.last>line.text.size()||
                rest(View(line.text).substr(word.first,word.last-word.first));
        });
        if(line.words.empty())continue;
        auto& first=line.words.front();
        if(first.start>line.time&&rest(trim(View(line.text).substr(0,first.first)))){
            vocalStarts.try_emplace(line.time,first.start);
            line.time=first.start;
        }
    }
    // An untimed translation shares the paragraph stamp, even when it is
    // listed before the vocal line. Leave actual rest markers in place.
    if(!vocalStarts.empty())for(auto& line:lines){
        if(!line.words.empty()||rest(line.text))continue;
        if(auto hit=vocalStarts.find(line.time);hit!=vocalStarts.end())line.time=hit->second;
    }
    std::stable_sort(lines.begin(),lines.end(),[](auto& a,auto& b){return a.time<b.time;});
    // Bilingual LRC places two texts at the same stamp. Preserve the leading
    // vocal timing, including any word cues, and expose the other as a caption.
    size_t written=0;
    for(size_t i=0;i<lines.size();++i){
        auto& row=lines[i];
        if(written&&std::abs(row.time-lines[written-1].time)<.0005){
            auto& main=lines[written-1];
            if(rest(row.text))continue;
            if(rest(main.text)){main=std::move(row);continue;}
            if(main.words.empty()&&!row.words.empty())std::swap(main,row);
            if(main.end<=main.time&&row.end>row.time)main.end=row.end;
            if(std::ranges::none_of(main.captions,[&](auto& alt){return alt.text==row.text;})){
                Str label=L"Second line";
                for(int slot=3;slot<=13&&!main.caption(label).empty();++slot)
                    label=std::format(L"Line {}",slot);
                addCaption(main,label,row.text);
            }
            for(auto& alt:row.captions)addCaption(main,alt.language,alt.text);
            continue;
        }
        if(written!=i)lines[written]=std::move(row);
        ++written;
    }
    lines.resize(written);
    std::vector<double> rates;
    for(size_t i=1;i<lines.size();++i){
        auto& prev=lines[i-1];
        auto dt=lines[i].time-prev.time;
        if(dt<.9||dt>6.0||rest(prev.text))continue;
        auto rate=dt/vocalUnits(prev.text);
        if(rate>=.13&&rate<=.70)rates.push_back(rate);
    }
    double rate=.37;
    if(rates.size()>=3){
        auto mid=rates.begin()+rates.size()/2;
        std::nth_element(rates.begin(),mid,rates.end());
        rate=std::clamp(*mid,.23,.52);
    }
    for(size_t i=0;i<lines.size();++i){
        auto& line=lines[i];
        double next=i+1<lines.size()?lines[i+1].time:360000.;
        double limit=next>line.time?next:360000.;
        // TTML may have two agents singing at once across paragraphs.
        if(result.ttml&&!line.words.empty()&&line.end>line.time)limit=line.end;
        if(line.end>line.time)limit=std::min(limit,line.end);
        // TTML sometimes encloses the entire break in <p>. The final vocal
        // span is a better boundary. Respect an explicit held syllable.
        double last=0;
        for(size_t j=0;j<line.words.size();++j){
            auto& cue=line.words[j];
            // A following span is a hint only for a missing end. Cutting
            // an explicit lead note at the start of a backing vocal makes
            // the karaoke colour jump forward on duets.
            double until=limit;
            if(cue.end<=cue.start){
                if(j+1<line.words.size()&&line.words[j+1].start>cue.start)
                    until=std::min(limit,line.words[j+1].start);
                cue.end=until;
                if(j+1==line.words.size()&&cue.end-cue.start>2.5){
                    auto word=View(line.text).substr(cue.first,cue.last-cue.first);
                    cue.end=std::min(until,cue.start+std::clamp(vocalUnits(word)*rate,.42,1.8));
                }
            }
            cue.end=std::clamp(cue.end,cue.start,std::max(cue.start,until));
            last=std::max(last,cue.end);
        }
        if(last>line.time)line.end=std::min(last,limit);
        else{
            double expected=std::clamp(vocalUnits(line.text)*rate,1.5,7.);
            double span=limit-line.time;
            // Some line-only providers copy the following onset into the
            // previous end, even across a long interlude. Never shorten a
            // timed word or a genuine, independent end stamp this way.
            bool copied=i+1<lines.size()&&std::abs(next-line.end)<.05&&span>std::max(9.,expected*2.4);
            bool infer=line.end<=line.time||copied;
            line.end=infer&&span>std::max(3.,expected*1.45)?line.time+expected:limit;
        }
        // ytm-rs keeps a completed line selected until the next line, or
        // 50 ms beyond its vocal end for a rest. It inserts instrumental
        // rows for gaps over 5 s. Don't give that time to the last word.
        line.visibleUntil=line.end;
        if(!line.words.empty()){
            line.visibleUntil+=.05;
            if(next>line.end&&next-line.end<=5.)line.visibleUntil=std::max(line.visibleUntil,next);
        }
    }
    // Keep timestamp-only markers until after sorting. They end the previous
    // sentence even for files with repeated chorus stamps or unordered rows.
    std::erase_if(lines,[](auto& line){return rest(line.text);});
    result.timed=!lines.empty();
    result.rich=result.wordTimed();
    for(auto& line:lines)prepareTokens(line);
    indexCaptions(result);
}
Lyric richLine(View raw,double time,double first){
    Lyric line{time};
    while(!raw.empty()){
        auto a=raw.find(L'<'),b=raw.find(L'>',a);
        if(b==View::npos){line.text+=raw;break;}
        auto value=timestamp(raw.substr(a+1,b-a-1));
        if(value<0||!raw.substr(a,b-a).contains(L':')){
            line.text+=raw.substr(0,b+1);raw.remove_prefix(b+1);continue;
        }
        line.text+=raw.substr(0,a);raw.remove_prefix(b+1);
        double at=value+time-first;
        if(line.words.empty()&&!raw.empty()&&!line.text.empty()&&at>time)
            line.words.push_back({time,at,0,line.text.size()});
        if(!line.words.empty()){
            auto& prev=line.words.back();
            prev.last=line.text.size();prev.end=at;
            if(prev.first==prev.last)line.words.pop_back();
        }
        if(!raw.empty())line.words.push_back({at,0,line.text.size(),0});
        else line.end=at;
    }
    if(!line.words.empty())line.words.back().last=line.text.size();
    return line;
}
void cleanParagraph(Lyric& line){
    // Pretty-printed TTML may wrap spans onto different lines. Normalize
    // the whitespace and map the original UTF-16 cue boundaries with it.
    for(auto& cue:line.words){
        auto word=trim(View(line.text).substr(cue.first,cue.last-cue.first));
        if(!word.empty()&&rest(word)&&word.find_first_of(L"♪♫♬♩…[(【")!=Str::npos)
            std::fill(line.text.begin()+cue.first,line.text.begin()+cue.last,L' ');
    }
    std::vector<size_t> indices(line.text.size()+1);
    size_t written=0;
    for(size_t i=0;i<line.text.size();++i){
        indices[i]=written;
        auto ch=line.text[i];
        if(ch==L' '||ch==L'\r'||ch==L'\n'||ch==L'\t'){
            if(written&&line.text[written-1]!=L' ')line.text[written++]=L' ';
        }else line.text[written++]=ch;
    }
    if(written&&line.text[written-1]==L' ')--written;
    indices.back()=written;
    line.text.resize(written);
    for(auto& cue:line.words){
        cue.first=std::min(written,indices[cue.first]);
        cue.last=std::min(written,indices[cue.last]);
    }
}
Lyrics parseTtml(View input){
    Lyrics out;
    out.ttml=true;
    if(input.size()>2*1024*1024)return {};
    auto bytes=utf8(input);
    ComPtr<IStream> data;
    data.Attach(SHCreateMemStream(reinterpret_cast<const BYTE*>(bytes.data()),UINT(bytes.size())));
    ComPtr<IXmlReader> reader;
    if(!data||FAILED(CreateXmlReader(IID_PPV_ARGS(&reader),nullptr))||
       FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit))||
       FAILED(reader->SetProperty(XmlReaderProperty_MaxElementDepth,32))||
       FAILED(reader->SetInput(data.Get())))return {};
    auto attribute=[&](const wchar_t* name,const wchar_t* ns=nullptr)->Str{
        if(reader->MoveToAttributeByName(name,ns)!=S_OK)return {};
        const wchar_t* value{};UINT size{};
        Str s;
        if(SUCCEEDED(reader->GetValue(&value,&size))&&size<=64)s.assign(value,size);
        reader->MoveToElement();return s;
    };
    // TTML uses several namespaces for line keys and translation references.
    // Match the local attribute name independently of the provider's prefix.
    auto localAttribute=[&](View name){
        Str value;
        for(HRESULT status=reader->MoveToFirstAttribute();status==S_OK;status=reader->MoveToNextAttribute()){
            const wchar_t* p{};UINT n{};
            if(SUCCEEDED(reader->GetLocalName(&p,&n))&&View(p,n)==name){
                if(SUCCEEDED(reader->GetValue(&p,&n))&&n<=80)value.assign(p,n);
                break;
            }
        }
        reader->MoveToElement();
        return value;
    };
    auto attr=[&](const wchar_t* name){return timestamp(attribute(name));};
    auto endTime=[&](double begin){
        double end=attr(L"end");
        if(end>begin)return end;
        double duration=attr(L"dur");
        return begin>=0&&duration>0?begin+duration:-1.;
    };
    Lyric line;
    bool inLine=false;
    struct TimedSpan {int depth;size_t count;LyricCue cue;};
    std::vector<TimedSpan> timed;
    std::unordered_map<Str,std::vector<LyricCaption>> captions;
    Str key,defaultLanguage,language,reference,translation,inlineText,inlineLanguage;
    int annotation=-1,annotationText=-1,inlineDepth=-1,backingDepth=-1;
    size_t captionBytes=0;
    XmlNodeType type{};HRESULT hr{};
    while((hr=reader->Read(&type))==S_OK){
        if(type==XmlNodeType_Element||type==XmlNodeType_EndElement){
            const wchar_t* local{};UINT size{};
            if(FAILED(reader->GetLocalName(&local,&size)))return {};
            Str name{local,size};
            UINT nesting{};if(FAILED(reader->GetDepth(&nesting)))return {};
            bool opening=type==XmlNodeType_Element;
            // XmlLite reports the closing element before popping the stack.
            auto depth=int(nesting)-(opening?0:1);
            if(!inLine){
                if(name==L"translations")defaultLanguage=opening?localAttribute(L"lang"):Str{};
                if(name==L"translation"||name==L"transliteration"){
                    if(opening&&!reader->IsEmptyElement()){
                        annotation=depth;
                        language=name==L"transliteration"?L"Romanization":localAttribute(L"lang");
                        if(language.empty())language=defaultLanguage.empty()?L"Translation":defaultLanguage;
                    }
                }
                if(annotation>=0){
                    if(opening&&!reader->IsEmptyElement()&&annotationText<0){
                        reference=localAttribute(L"for");
                        if(!reference.empty()){annotationText=depth;translation.clear();}
                    }else if(!opening){
                        if(depth==annotationText){
                            auto& list=captions[reference];
                            if(list.size()<12&&!translation.empty())list.push_back({language,trim(translation)});
                            annotationText=-1;
                        }
                        if(depth==annotation)annotation=-1;
                    }
                    continue;
                }
            }
            if(inlineDepth>=0){
                if(!opening&&depth==inlineDepth){
                    addCaption(line,inlineLanguage,inlineText);inlineDepth=-1;
                }
                continue;
            }
            if(type==XmlNodeType_Element&&(name==L"tt"||name==L"body"||name==L"p")&&out.language.empty())
                out.language=localAttribute(L"lang");
            if(type==XmlNodeType_EndElement){
                if(depth==backingDepth)backingDepth=-1;
                if(name==L"span"&&!timed.empty()&&timed.back().depth==depth){
                    auto wrapper=timed.back();timed.pop_back();
                    // A timed wrapper can contain finer syllable times.
                    // Use the leaf timings instead of stretching them out
                    // over the whole wrapper, including any trailing rest.
                    if(wrapper.count==line.words.size()&&wrapper.cue.first<line.text.size()){
                        wrapper.cue.last=line.text.size();
                        line.words.push_back(wrapper.cue);
                    }
                }
                if(name==L"p"&&inLine){
                    cleanParagraph(line);
                    if(line.time<0&&!line.words.empty())line.time=line.words.front().start;
                    if(auto entry=captions.find(key);entry!=captions.end()){
                        for(auto& alt:entry->second){
                            captionBytes+=alt.text.size()*sizeof(wchar_t);
                            if(captionBytes>4*1024*1024)return {};
                            addCaption(line,alt.language,alt.text);
                        }
                    }
                    if(line.time>=0||!line.text.empty())out.lines.push_back(std::move(line));
                    if(out.lines.size()>=10000)return {};
                    inLine=false;timed.clear();
                }
            }else if(name==L"p"&&!inLine){
                auto begin=attr(L"begin");
                if(reader->IsEmptyElement()){
                    // A timed empty paragraph closes the preceding phrase.
                    if(begin>=0)out.lines.push_back({begin});
                    if(out.lines.size()>=10000)return {};
                    continue;
                }
                key=localAttribute(L"key");
                line={begin,{},endTime(begin)};inLine=true;
            }else if(inLine&&name==L"span"&&!reader->IsEmptyElement()){
                auto role=localAttribute(L"role");
                if(role==L"x-bg"&&backingDepth<0)backingDepth=depth;
                if(role==L"x-translation"||role==L"x-roman"||role==L"x-romanization"){
                    inlineLanguage=role==L"x-translation"?localAttribute(L"lang"):L"Romanization";
                    if(inlineLanguage.empty())inlineLanguage=L"Translation";
                    inlineDepth=depth;inlineText.clear();continue;
                }
                auto begin=attr(L"begin");
                if(begin>=0)timed.push_back({depth,line.words.size(),{begin,endTime(begin),line.text.size(),0,backingDepth>=0}});
            }else if(inLine&&name==L"br")line.text+=L' ';
        }else if((inLine||annotationText>=0)&&(type==XmlNodeType_Text||type==XmlNodeType_Whitespace||type==XmlNodeType_CDATA)){
            const wchar_t* value{};UINT size{};
            auto& dst=inlineDepth>=0?inlineText:annotationText>=0?translation:line.text;
            if(FAILED(reader->GetValue(&value,&size))||dst.size()+size>4096)return {};
            dst.append(value,size);
        }
    }
    if(FAILED(hr))return {};
    out.timed=std::ranges::any_of(out.lines,[](auto& x){return x.time>=0&&!rest(x.text);});
    if(out.timed)std::erase_if(out.lines,[](auto& x){return x.time<0;});
    else{
        std::erase_if(out.lines,[](auto& x){return rest(x.text);});
        for(auto& x:out.lines)x.time=0;
    }
    finishLyrics(out);return out;
}
}
View Lyric::caption(View locale)const{
    for(auto& alt:captions)if(alt.language==locale)return alt.text;
    return {};
}
// Fractional UTF-16 position within this line. Real word spans take
// precedence over a continuous line sweep, including pauses between words.
double Lyric::progress(double seconds)const{
    if(seconds<time)return 0;
    if(seconds>=end)return double(text.size());
    if(words.empty())return text.size()*std::clamp((seconds-time)/std::max(.001,end-time),0.,1.);
    for(auto& word:words){
        if(seconds<word.start)return double(word.first);
        if(seconds<word.end)return word.first+(word.last-word.first)*(seconds-word.start)/std::max(.001,word.end-word.start);
    }
    return double(text.size());
}
double LyricClock::tick(double position,bool playing,double now,double speed){
    // Interpolate in source time at the rate of the audible block.
    auto dt=std::max(0.,now-wall);
    auto predicted=shown+dt*speed;
    auto error=position-predicted;
    if(!playing||!running||!wall||std::abs(error)>.25)shown=position;
    else shown=std::max(shown,predicted+error*std::min(dt*6.,1.));
    running=playing;wall=now;
    return shown;
}
LyricTime Lyrics::at(double position,int trackOffset)const{
    LyricTime cursor{position+(trackOffset+offset)*.001};
    if(!timed)return cursor;
    // Allow for floating-point rounding when seeking back to a millisecond stamp.
    double t=cursor.seconds+1.e-8;
    auto it=std::upper_bound(lines.begin(),lines.end(),t,[](double at,const Lyric& row){return at<row.time;});
    cursor.anchor=int(it-lines.begin())-1;
    if(it!=lines.end())cursor.nextVocal=it->time;
    if(cursor.anchor>=0&&t<lines[cursor.anchor].visibleUntil){
        auto& line=lines[cursor.anchor];
        // Some providers keep two phrases separated by an instrumental
        // break in the same paragraph. A short breath keeps the line on
        // screen, but a real rest should not animate as if it were sung.
        double last=line.time,following=line.end;
        for(auto& word:line.words){
            if(t<word.start)following=std::min(following,word.start);
            else last=std::max(last,word.end);
        }
        if(last>line.time&&t>=last&&following-last>=2.0&&following<line.end){
            cursor.nextVocal=following;
            return cursor;
        }
        cursor.displayed=cursor.anchor;
        if(t<line.end)cursor.active=cursor.anchor;
        if(cursor.anchor>0&&t<lines[cursor.anchor-1].end)cursor.overlapping=cursor.anchor-1;
    }
    return cursor;
}
bool Lyrics::wordTimed()const{
    return std::ranges::any_of(lines,[](auto& line){return !line.words.empty();});
}
bool Lyrics::japanese(View text)const{
    if(std::ranges::any_of(text,[](wchar_t ch){return (ch>=0x3041&&ch<=0x30ff)||(ch>=0xff66&&ch<=0xff9d);}))return true;
    return (language.starts_with(L"ja")||language==L"jp")&&
        std::ranges::any_of(text,[](wchar_t ch){return ch>=0x3400&&ch<=0x9fff;});
}
Lyrics parseLyrics(View input){
    if(auto first=input.find_first_not_of(L" \r\n\t\ufeff");first!=View::npos){
        input.remove_prefix(first);
        if(input.front()==L'<'){
            auto root=input.substr(1,input.find_first_of(L" />\r\n\t")-1);
            if(input.starts_with(L"<?xml")||root==L"tt"||root.ends_with(L":tt"))return parseTtml(input);
        }
    }
    Lyrics result;std::wistringstream file{Str(input)};Str line;
    while(std::getline(file,line)&&result.lines.size()<30000){
        auto text=trim(line);if(text.empty())continue;
        std::vector<double> times;
        while(text.starts_with(L"[")&&times.size()<64){
            auto last=text.find(L']');if(last==Str::npos)break;
            Str tag=text.substr(1,last-1);
            if(tag.starts_with(L"lang:")||tag.starts_with(L"language:"))result.language=tag.substr(tag.find(L':')+1,32);
            if(tag.starts_with(L"offset:"))result.offset=std::clamp(_wtoi(tag.c_str()+7),-60000,60000);
            if(double stamp=timestamp(tag);stamp>=0&&tag.contains(L':'))
                times.push_back(stamp);
            else if(!tag.contains(L":"))break;
            text=trim(View(text).substr(last+1));
        }
        if(times.empty()){
            if(!result.timed&&!text.empty())result.lines.push_back({0,text});
        }else{
            if(!result.timed)result.lines.clear();
            result.timed=true;
            for(double t:times){
                auto row=richLine(text,t,times.front());
                result.lines.push_back(std::move(row));
            }
        }
    }
    finishLyrics(result);
    return result;
}
Lyrics parseQrc(View text,const Track& track){
    // Portato/QQ represents syllables as text(startMs,durationMs).
    if(text.empty()||text.size()>2*1024*1024)return {};
    if(auto start=text.find(L"LyricContent=\"");start!=View::npos){
        text.remove_prefix(start+14);
        text=text.substr(0,text.find(L"\""));
    }
    auto pair=[](View raw,double& a,double& b){
        auto comma=raw.find(L',');
        if(!comma||comma==View::npos||comma>9||raw.size()-comma-1>9||comma+1==raw.size()||
            raw.find_first_not_of(L"0123456789,")!=View::npos||raw.rfind(L',')!=comma)return false;
        a=_wtoi(Str(raw.substr(0,comma)).c_str())*.001;
        b=_wtoi(Str(raw.substr(comma+1)).c_str())*.001;
        return a<360000&&b<360000;
    };
    Lyrics result;
    while(!text.empty()&&result.lines.size()<10000){
        auto eol=text.find_first_of(L"\r\n");
        auto row=text.substr(0,eol);
        text.remove_prefix(eol==View::npos?text.size():eol+1);
        auto bracket=row.find(L']');
        double start{},duration{};
        if(row.size()>32768||!row.starts_with(L"[")||bracket==View::npos||
            !pair(row.substr(1,bracket-1),start,duration))continue;
        row.remove_prefix(bracket+1);
        Lyric line{start,{},start+duration};
        size_t at=0;
        while(at<row.size()){
            auto open=row.find(L'(',at);
            if(open==View::npos)break;
            auto close=row.substr(open,23).find(L')');
            double begin{},length{};
            if(close==View::npos||!pair(row.substr(open+1,close-1),begin,length)){
                at=open+1;continue;
            }
            auto first=line.text.size();
            line.text+=row.substr(0,open);
            line.words.push_back({begin,begin+length,first,line.text.size()});
            row.remove_prefix(open+close+1);at=0;
        }
        if(line.words.empty())continue;
        cleanParagraph(line);
        if(start<10){
            auto name=searchKey(line.text);
            if(name==searchKey(track.title)||name==searchKey(track.artist)||
                name.starts_with(L"作词")||name.starts_with(L"作曲")||name.starts_with(L"编曲")||
                name.starts_with(L"lyrics by")||name.starts_with(L"composed by"))continue;
        }
        if(!rest(line.text))result.lines.push_back(std::move(line));
    }
    result.timed=!result.lines.empty();
    finishLyrics(result);
    return result;
}
namespace {
// SRT and WebVTT both delimit cues with blank lines. Keep their explicit
// end times, skip cue identifiers and discard styling and speaker markup.
Lyrics subtitles(View input){
    Lyrics out;
    Lyric cue;
    bool valid=false,skip=false;
    auto finish=[&]{
        if(valid&&!rest(cue.text))out.lines.push_back(std::move(cue));
        cue={};valid=skip=false;
    };
    auto stamp=[](View value){
        Str field=trim(value);
        if(auto end=field.find_first_of(L" \t");end!=Str::npos)field.resize(end);
        if(!field.contains(L':'))return -1.;
        std::replace(field.begin(),field.end(),L',',L'.');
        return timestamp(field);
    };
    while(!input.empty()&&out.lines.size()<10000){
        auto eol=input.find(L'\n');
        auto row=trim(input.substr(0,eol));
        input.remove_prefix(eol==View::npos?input.size():eol+1);
        if(row.empty()){finish();continue;}
        if(skip)continue;
        if(!valid&&(row==L"NOTE"||row.starts_with(L"NOTE ")||row==L"STYLE"||row==L"REGION")){
            skip=true;continue;
        }
        if(auto split=row.find(L"-->");split!=Str::npos){
            finish();
            cue.time=stamp(View(row).substr(0,split));
            cue.end=stamp(View(row).substr(split+3));
            valid=cue.time>=0&&cue.end>cue.time;
            continue;
        }
        if(!valid||row.size()+cue.text.size()>16384)continue;
        if(!cue.text.empty())cue.text+=L' ';
        View tail=row;
        while(!tail.empty()){
            if(tail.front()==L'<'){
                auto end=tail.substr(0,256).find(L'>');
                if(end!=View::npos){tail.remove_prefix(end+1);continue;}
            }
            if(tail.starts_with(L"&amp;")){cue.text+=L'&';tail.remove_prefix(5);}
            else if(tail.starts_with(L"&lt;")){cue.text+=L'<';tail.remove_prefix(4);}
            else if(tail.starts_with(L"&gt;")){cue.text+=L'>';tail.remove_prefix(4);}
            else if(tail.starts_with(L"&nbsp;")){cue.text+=L' ';tail.remove_prefix(6);}
            else{cue.text+=tail.front();tail.remove_prefix(1);}
        }
    }
    finish();
    out.timed=!out.lines.empty();
    finishLyrics(out);
    return out;
}
}
Lyrics parseLyricFile(View text,const Track& track){
    auto first=text.find_first_not_of(L" \r\n\t\ufeff");
    if(first==View::npos||text.size()>2*1024*1024)return {};
    text.remove_prefix(first);
    auto head=text.substr(0,2048);
    if(head.contains(L"LyricContent=\"")||(head.starts_with(L"[")&&head.contains(L",")&&head.contains(L"("))){
        auto qrc=parseQrc(text,track);
        if(!qrc.lines.empty()||head.contains(L"LyricContent=\""))return qrc;
    }
    if(head.starts_with(L"WEBVTT")||(iswdigit(head.front())&&head.contains(L"-->")))return subtitles(text);
    return parseLyrics(text);
}
fs::path lyricPath(const fs::path& root,Id id){return root/L"cache"/std::format(L"{}.lrc",id);}
Lyrics readLyrics(const Track& t,const fs::path& dir,LyricSource source,std::stop_token stop){
    // An explicit import is a user choice. Among sidecars prefer real
    // word spans to start-only LRC, and either one to unsynced text.
    if(stop.stop_requested())return {};
    Lyrics chosen;
    auto offer=[&](Lyrics row,View name){
        if(row.lines.empty())return;
        if(chosen.lines.empty()||(row.timed&&!chosen.timed)||(row.wordTimed()&&!chosen.wordTimed())){
            chosen=std::move(row);chosen.source=name;
        }
    };
    const bool local=!t.online()&&!t.path.empty();
    if(source==LyricSource::Auto||source==LyricSource::Files){
        offer(parseLyricFile(readText(dir/L"lyrics"/std::format(L"{}.lrc",t.id)),t),L"Imported file");
        if(!chosen.lines.empty())return chosen;
        if(local)for(View ext:{L".lrc",L".ttml",L".qrc",L".srt",L".vtt",L".txt"}){
            if(stop.stop_requested())return {};
            auto data=readText(fs::path(t.path).replace_extension(ext));
            if(data.empty())continue;
            auto row=parseLyricFile(data,t);
            if(!row.timed&&(ext==L".srt"||ext==L".vtt"||ext==L".qrc"))continue;
            auto format=Str(ext.substr(1));
            CharUpperBuffW(format.data(),DWORD(format.size()));
            offer(std::move(row),L"Local file · "+format);
            if(chosen.wordTimed())return chosen;
        }
    }
    if(local&&(source==LyricSource::Auto||source==LyricSource::Embedded)&&audioPath(t.path)){
        for(auto& value:embeddedLyrics(t.path,stop)){
            offer(parseLyricFile(value,t),L"Embedded tags");
            if(chosen.wordTimed())break;
        }
    }
    if(!chosen.lines.empty()||stop.stop_requested()||(source!=LyricSource::Auto&&source!=LyricSource::Lrclib))return chosen;
    auto cached=parseLyrics(readText(lyricPath(dir,t.id)));
    if(!fitsLyrics(cached,t))return {};
    cached.source=L"LRCLIB";
    cached.refreshTiming=source==LyricSource::Auto&&t.music()&&lyricRank(cached)>=6;
    return cached;
}
namespace {
// Only the lyric worker writes this folder. Serialize with explicit clears
// and limit changes on the file worker. Never retain a list of song paths.
struct LyricBudget {
    std::mutex mutex;
    fs::path folder;
    uintmax_t bytes{};
    unsigned writes{};
};
LyricBudget budget;
constexpr uintmax_t MiB=1024*1024;
void sweepLyrics(const fs::path& dir,uintmax_t limit){
    budget.folder.clear();
    std::error_code ec;
    if(!fs::is_directory(dir,ec))return;
    uintmax_t bytes=0;
    struct Entry {fs::path file;fs::file_time_type age;uintmax_t size;};
    std::vector<Entry> files;
    for(fs::directory_iterator it(dir,ec),end;!ec&&it!=end;it.increment(ec)){
        auto& e=*it;
        if(!fs::is_regular_file(e.symlink_status(ec)))continue;
        if(!limit){fs::remove(e.path(),ec);continue;}
        auto n=e.file_size(ec);if(ec)return;
        auto age=e.last_write_time(ec);if(ec)return;
        bytes+=n;
        files.push_back({e.path(),age,n});
    }
    if(ec||!limit)return;
    if(bytes>limit){
        std::sort(files.begin(),files.end(),[](auto& a,auto& b){return a.age<b.age;});
        for(auto& e:files){
            if(bytes<=limit)break;
            if(fs::remove(e.file,ec))bytes-=e.size;
        }
    }
    budget.folder=dir;
    budget.bytes=bytes;
    budget.writes=0;
}
}
void trimCache(const fs::path& dir,size_t limitMb){
    std::scoped_lock guard(budget.mutex);
    sweepLyrics(dir,limitMb*MiB);
}
void cacheLyrics(const fs::path& file,View text,size_t limitMb){
    if(!limitMb)return;
    const auto dir=file.parent_path();
    std::scoped_lock guard(budget.mutex);
    std::error_code ec;
    fs::create_directories(dir,ec);
    if(ec||!writeText(file,text)){budget.folder.clear();return;}
    // Count a replacement as a new file. This overestimates until the
    // next sweep, so we always recheck actual sizes before evicting.
    auto size=fs::file_size(file,ec);
    const auto limit=limitMb*MiB;
    if(!ec&&budget.folder==dir&&++budget.writes<25&&budget.bytes<=limit&&size<=limit-budget.bytes){
        budget.bytes+=size;
        return;
    }
    sweepLyrics(dir,limit);
}
}
