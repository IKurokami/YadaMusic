// SPDX-License-Identifier: GPL-3.0-only
// Reads only local beatmap metadata. Never open the user's Realm for writing.
using Microsoft.Win32;
using Realms;
using System.Text.Json;
using static System.IO.Path;
using static System.Environment;

var roots=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
var folders=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
var songs=new Dictionary<string,Song>(StringComparer.OrdinalIgnoreCase);
var charts=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
int failures=0;
void Try(Action run){
    try{run();}catch(Exception){failures++;}
}
string Setting(string file,string key){
    if(!File.Exists(file))return "";
    foreach(var line in File.ReadLines(file)){
        var p=line.Split('=',2);
        if(p.Length==2&&p[0].Trim().Equals(key,StringComparison.OrdinalIgnoreCase))
            return p[1].Trim().Trim('"');
    }
    return "";
}
void Root(string path){
    if(string.IsNullOrEmpty(path)||!Directory.Exists(path))return;
    roots.Add(GetFullPath(path));
    var config=Combine(path,"storage.ini");
    var custom=Setting(config,"FullPath");
    if(custom.Length==0&&File.Exists(config))custom=File.ReadLines(config).FirstOrDefault()?.Trim()??"";
    if(custom.Length>0&&Directory.Exists(custom))roots.Add(GetFullPath(custom));
}
void Add(string audio,string name,string artist,string title,string chart,string bg,string diff,string mode,double stars,double length,string mapper,string grade,string[] collections){
    if(!File.Exists(audio)||!File.Exists(chart)||!charts.Add(chart))return;
    if(!songs.TryGetValue(audio,out var song)){
        song=new(audio,name,artist??"",title??"",[]);
        songs.Add(audio,song);
    }
    song.maps.Add(new(chart,bg??"",diff??"",mode??"osu",stars,length,mapper??"",grade??"",collections??[]));
}
void Lazer(string root){
    string source=Combine(root,"client.realm");
    if(!File.Exists(source))return;
    // Keep locks, management files and any Realm maintenance off the live database.
    var scratch=Directory.CreateTempSubdirectory("YadaMusic-osu-");
    try{
        string path=Combine(scratch.FullName,"client.realm");
        File.Copy(source,path);
        using var db=Realm.GetInstance(new RealmConfiguration(path){IsReadOnly=true,IsDynamic=true});
        string Blob(string hash)=>hash?.Length==64&&hash.All(Uri.IsHexDigit)?
            Combine(root,"files",hash[..1],hash[..2],hash):"";
        // This player has no osu! account. Show the existing best local
        // result for each beatmap and ruleset. Never compute or save a score.
        var best=new Dictionary<(string,string),(long points,DateTimeOffset date,string grade)>();
        Try(()=>{
            string[] ranks={"D","C","B","A","S","SH","SS","SSH"};
            foreach(dynamic score in db.DynamicApi.All("Score")){
                if(score.DeletePending||score.Ruleset==null)continue;
                int rank=(int)score.Rank;
                if(rank<0||rank>=ranks.Length)continue;
                var key=((string)score.BeatmapHash,(string)score.Ruleset.ShortName);
                long points=score.TotalScore;
                DateTimeOffset date=score.Date;
                if(!best.TryGetValue(key,out var old)||points>old.points||(points==old.points&&date<old.date))
                    best[key]=(points,date,ranks[rank]);
            }
        });
        var memberships=new Dictionary<string,List<string>>(StringComparer.OrdinalIgnoreCase);
        Try(()=>{
            foreach(dynamic collection in db.DynamicApi.All("BeatmapCollection")){
                foreach(string hash in collection.BeatmapMD5Hashes){
                    if(!memberships.TryGetValue(hash,out var names))memberships[hash]=names=[];
                    names.Add((string)collection.Name);
                }
            }
        });
        foreach(dynamic set in db.DynamicApi.All("BeatmapSet")){
            if(set.DeletePending)continue;
            var files=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
            foreach(dynamic file in set.Files){
                string key=file.Filename;
                files[key.Replace('\\','/')]=Blob((string)file.File.Hash);
            }
            string Resolve(string file)=>files.GetValueOrDefault((file??"").Replace('\\','/'),"");
            foreach(dynamic b in set.Beatmaps){
                Try(()=>{
                    dynamic m=b.Metadata;
                    string name=m.AudioFile;
                    string hash=b.Hash,mode=b.Ruleset.ShortName;
                    string mapper=m.Author==null?"":(string)m.Author.Username;
                    Add(Resolve(name),name,(string)m.Artist,(string)m.Title,Blob(hash),
                        Resolve((string)m.BackgroundFile),(string)b.DifficultyName,mode,
                        (double)b.StarRating,(double)b.Length,mapper,best.GetValueOrDefault((hash,mode)).grade,
                        memberships.GetValueOrDefault((string)b.MD5Hash??"")?.ToArray());
                });
            }
        }
    }finally{scratch.Delete(true);}
}
void Stable(string chart){
    string root=GetDirectoryName(chart);
    var fields=new Dictionary<string,string>();
    string bg="",section="";
    foreach(var line in File.ReadLines(chart)){
        if(line.StartsWith('[')){section=line;if(section=="[HitObjects]")break;continue;}
        if(section=="[Events]"&&line.StartsWith("0,0,"))bg=line.Split('"').ElementAtOrDefault(1)??"";
        if(section=="[General]"||section=="[Metadata]"){
            var kv=line.Split(':',2);
            if(kv.Length==2)fields[kv[0].Trim()]=kv[1].Trim();
        }
    }
    string Get(string key)=>fields.GetValueOrDefault(key,"");
    string Resolve(string file){
        if(file.Length==0||IsPathRooted(file)||file.Contains(':'))return "";
        string full=GetFullPath(file,root);
        return full.StartsWith(root+DirectorySeparatorChar,StringComparison.OrdinalIgnoreCase)?full:"";
    }
    var mode=Get("Mode") switch {"1"=>"taiko","2"=>"fruits","3"=>"mania",_=>"osu"};
    var name=Get("AudioFilename");
    Add(Resolve(name),name,Get("Artist"),Get("Title"),chart,Resolve(bg),Get("Version"),mode,0,0,Get("Creator"),"",[]);
}
if(args.Length==1)Root(args[0]); // Isolated library fixture for tests.
else{
    foreach(var dir in new[]{SpecialFolder.ApplicationData,SpecialFolder.LocalApplicationData,SpecialFolder.ProgramFiles,SpecialFolder.ProgramFilesX86,SpecialFolder.MyDocuments}){
        Root(Combine(GetFolderPath(dir),"osu!"));
        Root(Combine(GetFolderPath(dir),"osu"));
    }
    foreach(var drive in DriveInfo.GetDrives().Where(d=>d.DriveType==DriveType.Fixed)){
        Root(Combine(drive.Name,"osu!"));Root(Combine(drive.Name,"osu"));
        Root(Combine(drive.Name,"Games","osu!"));
    }
    foreach(var ext in new[]{".osu",".osz"}){
        Try(()=>{
            string type=Registry.ClassesRoot.OpenSubKey(ext)?.GetValue(null) as string;
            if(string.IsNullOrEmpty(type))return;
            var cmd=Registry.ClassesRoot.OpenSubKey(type+@"\shell\open\command")?.GetValue(null) as string;
            int end=cmd?.IndexOf(".exe",StringComparison.OrdinalIgnoreCase)??-1;
            if(end>0)Root(GetDirectoryName(cmd[..(end+4)].Trim('"')));
        });
    }
    foreach(var key in new[]{@"osu\shell\open\command",@"osu!\shell\open\command",@"osu!\DefaultIcon",@"osu! beatmap\shell\open\command"}){
        Try(()=>{
            var cmd=Registry.ClassesRoot.OpenSubKey(key)?.GetValue(null) as string;
            if(cmd==null)return;
            int end=cmd.IndexOf(".exe",StringComparison.OrdinalIgnoreCase);
            if(end>0)Root(GetDirectoryName(cmd[..(end+4)].Trim('"')));
        });
    }
}
foreach(var root in roots){
    Try(()=>Lazer(root));
    Try(()=>{
        folders.Add(Combine(root,"Songs"));
        foreach(var cfg in Directory.EnumerateFiles(root,"osu!.*.cfg")){
            var songsPath=Setting(cfg,"BeatmapDirectory");
            if(songsPath.Length>0)folders.Add(GetFullPath(songsPath,root));
        }
    });
}
foreach(var dir in folders.Where(Directory.Exists)){
    Try(()=>{
        var opts=new EnumerationOptions{RecurseSubdirectories=true,IgnoreInaccessible=true,AttributesToSkip=FileAttributes.ReparsePoint};
        foreach(string file in Directory.EnumerateFiles(dir,"*.osu",opts))Try(()=>Stable(file));
    });
}
JsonSerializer.Serialize(Console.OpenStandardOutput(),new { failures,songs=songs.Values });
record Song(string audio,string name,string artist,string title,List<Chart> maps);
record Chart(string path,string background,string difficulty,string mode,double stars,double length,string mapper,string grade,string[] collections);
