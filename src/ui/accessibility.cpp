#include "ui/windows.h.inl"
#include <ole2.h>
#include <uiautomation.h>
#include <bit>
namespace pm {
struct Element {
    int id{};Str label,status;Rect bounds;
    bool range{},selected{},edit{},disabled{},discrete{},text{};
    double value{},lo{},hi{};
};
struct Accessibility::Data{
    HWND window{};
    std::mutex mutex;
    std::vector<Element> nodes;
    int focus{};
    std::atomic<bool> requested{};
};
class Provider final: public IRawElementProviderSimple,public IRawElementProviderFragment,
    public IRawElementProviderFragmentRoot,public IInvokeProvider,public IRangeValueProvider {
    std::atomic<ULONG> refs{1};
    std::shared_ptr<Accessibility::Data> data;
    int key;
    bool get(Element& e){
        std::lock_guard lock(data->mutex);
        if(!data->window)return false;
        if(!key){e.label=L"YadaMusic";RECT r{};GetWindowRect(data->window,&r);
            e.bounds={float(r.left),float(r.top),float(r.right-r.left),float(r.bottom-r.top)};return true;}
        for(auto& n:data->nodes)if(n.id==key){e=n;return true;}
        return false;
    }
    HRESULT send(int code,LPARAM value=0){
        std::lock_guard lock(data->mutex);
        if(!data->window)return UIA_E_ELEMENTNOTAVAILABLE;
        return PostMessageW(data->window,Accessibility::command,(WPARAM(key)<<2)|code,value)?S_OK:E_FAIL;
    }
public:
    Provider(std::shared_ptr<Accessibility::Data> state,int id):data(std::move(state)),key(id){}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,void** result) override {
        if(!result)return E_POINTER;
        *result=nullptr;
        if(riid==IID_IUnknown||riid==__uuidof(IRawElementProviderSimple))*result=static_cast<IRawElementProviderSimple*>(this);
        else if(riid==__uuidof(IRawElementProviderFragment))*result=static_cast<IRawElementProviderFragment*>(this);
        else if(!key&&riid==__uuidof(IRawElementProviderFragmentRoot))*result=static_cast<IRawElementProviderFragmentRoot*>(this);
        else if(key&&riid==__uuidof(IInvokeProvider))*result=static_cast<IInvokeProvider*>(this);
        else if(key&&riid==__uuidof(IRangeValueProvider))*result=static_cast<IRangeValueProvider*>(this);
        else return E_NOINTERFACE;
        AddRef();return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return ++refs;}
    ULONG STDMETHODCALLTYPE Release()override{auto n=--refs;if(!n)delete this;return n;}
    HRESULT STDMETHODCALLTYPE get_ProviderOptions(ProviderOptions* p)override{*p=ProviderOptions_ServerSideProvider;return S_OK;}
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern,IUnknown** p)override{
        *p=nullptr;Element n;if(!get(n))return UIA_E_ELEMENTNOTAVAILABLE;
        if(key&&n.range&&pattern==UIA_RangeValuePatternId)*p=static_cast<IRangeValueProvider*>(this);
        if(key&&!n.range&&!n.text&&pattern==UIA_InvokePatternId)*p=static_cast<IInvokeProvider*>(this);
        if(*p)AddRef();return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID id,VARIANT* p)override{
        VariantInit(p);Element n;if(!get(n))return UIA_E_ELEMENTNOTAVAILABLE;
        switch(id){
        case UIA_NamePropertyId:p->vt=VT_BSTR;p->bstrVal=SysAllocString(n.label.c_str());break;
        case UIA_AutomationIdPropertyId:p->vt=VT_BSTR;p->bstrVal=SysAllocString(std::format(L"yadamusic-{}",key).c_str());break;
        case UIA_ControlTypePropertyId:p->vt=VT_I4;p->lVal=!key?UIA_WindowControlTypeId:n.text?UIA_TextControlTypeId:n.range?UIA_SliderControlTypeId:n.edit?UIA_EditControlTypeId:UIA_ButtonControlTypeId;break;
        case UIA_IsContentElementPropertyId:case UIA_IsControlElementPropertyId:p->vt=VT_BOOL;p->boolVal=VARIANT_TRUE;break;
        case UIA_IsEnabledPropertyId:case UIA_IsKeyboardFocusablePropertyId:
            p->vt=VT_BOOL;p->boolVal=n.disabled||(n.text&&id==UIA_IsKeyboardFocusablePropertyId)?VARIANT_FALSE:VARIANT_TRUE;break;
        case UIA_HasKeyboardFocusPropertyId:{
            std::lock_guard lock(data->mutex);p->vt=VT_BOOL;p->boolVal=key==data->focus?VARIANT_TRUE:VARIANT_FALSE;break;
        }
        case UIA_ItemStatusPropertyId:
            if(!n.status.empty()||n.selected){
                p->vt=VT_BSTR;p->bstrVal=SysAllocString(n.status.empty()?L"Selected":n.status.c_str());
            }
            break;
        default:break;
        }return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_HostRawElementProvider(IRawElementProviderSimple** p)override{
        *p=nullptr;if(key)return S_OK;
        HWND hwnd;
        {std::lock_guard lock(data->mutex);hwnd=data->window;}
        return hwnd?UiaHostProviderFromHwnd(hwnd,p):UIA_E_ELEMENTNOTAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE Navigate(NavigateDirection direction,IRawElementProviderFragment** out)override{
        *out=nullptr;std::lock_guard lock(data->mutex);auto& list=data->nodes;
        if(!data->window)return UIA_E_ELEMENTNOTAVAILABLE;
        if(!key){
            if(!list.empty()&&direction==NavigateDirection_FirstChild)*out=new Provider(data,list.front().id);
            if(!list.empty()&&direction==NavigateDirection_LastChild)*out=new Provider(data,list.back().id);
        }else if(direction==NavigateDirection_Parent)*out=new Provider(data,0);
        else for(size_t i=0;i<list.size();++i)if(list[i].id==key){
            if(direction==NavigateDirection_PreviousSibling&&i>0)*out=new Provider(data,list[i-1].id);
            if(direction==NavigateDirection_NextSibling&&i+1<list.size())*out=new Provider(data,list[i+1].id);
            break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeId(SAFEARRAY** a)override{
        *a=nullptr;if(!key)return S_OK;
        *a=SafeArrayCreateVector(VT_I4,0,2);if(!*a)return E_OUTOFMEMORY;
        LONG i=0;int tag=UiaAppendRuntimeId;SafeArrayPutElement(*a,&i,&tag);++i;SafeArrayPutElement(*a,&i,&key);return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_BoundingRectangle(UiaRect* p)override{
        Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;
        *p={e.bounds.x,e.bounds.y,e.bounds.w,e.bounds.h};return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetEmbeddedFragmentRoots(SAFEARRAY** p)override{*p=nullptr;return S_OK;}
    HRESULT STDMETHODCALLTYPE SetFocus()override{
        Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;
        return e.text?UIA_E_INVALIDOPERATION:send(0);
    }
    HRESULT STDMETHODCALLTYPE get_FragmentRoot(IRawElementProviderFragmentRoot** p)override{*p=new Provider(data,0);return S_OK;}
    HRESULT STDMETHODCALLTYPE ElementProviderFromPoint(double x,double y,IRawElementProviderFragment** p)override{
        *p=nullptr;std::lock_guard lock(data->mutex);
        for(auto i=data->nodes.rbegin();i!=data->nodes.rend();++i)if(i->bounds.has(float(x),float(y))){*p=new Provider(data,i->id);break;}
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFocus(IRawElementProviderFragment** p)override{
        std::lock_guard lock(data->mutex);*p=data->focus?new Provider(data,data->focus):nullptr;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Invoke()override{
        Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;
        return e.disabled?UIA_E_ELEMENTNOTENABLED:send(1);
    }
    HRESULT STDMETHODCALLTYPE SetValue(double d)override{
        Element n;if(!get(n))return UIA_E_ELEMENTNOTAVAILABLE;
        if(!std::isfinite(d)||d<n.lo||d>n.hi)return E_INVALIDARG;
        return send(2,std::bit_cast<LPARAM>(d));
    }
    HRESULT STDMETHODCALLTYPE get_IsReadOnly(BOOL* p)override{*p=FALSE;return S_OK;}
    HRESULT STDMETHODCALLTYPE get_Value(double* p)override{Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;*p=e.value;return S_OK;}
    HRESULT STDMETHODCALLTYPE get_Minimum(double* p)override{Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;*p=e.lo;return S_OK;}
    HRESULT STDMETHODCALLTYPE get_Maximum(double* p)override{Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;*p=e.hi;return S_OK;}
    HRESULT STDMETHODCALLTYPE get_LargeChange(double* p)override{Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;*p=(e.hi-e.lo)/10;return S_OK;}
    HRESULT STDMETHODCALLTYPE get_SmallChange(double* p)override{Element e;if(!get(e))return UIA_E_ELEMENTNOTAVAILABLE;*p=e.discrete?1:(e.hi-e.lo)/100;return S_OK;}
};
Accessibility::Accessibility(HWND hwnd):data(std::make_shared<Data>()){data->window=hwnd;}
Accessibility::~Accessibility(){
    HWND hwnd;
    {std::lock_guard lock(data->mutex);hwnd=data->window;data->window=nullptr;data->nodes.clear();}
    if(data->requested)UiaReturnRawElementProvider(hwnd,0,0,nullptr);
}
LRESULT Accessibility::get(WPARAM w,LPARAM l){
    data->requested=true;
    auto root=new Provider(data,0);
    auto result=UiaReturnRawElementProvider(data->window,w,l,root);root->Release();return result;
}
void Accessibility::sync(const UI& ui,float scale){
    if(!data->requested)return;
    POINT pt{};ClientToScreen(ui.window(),&pt);int focus=ui.focused();
    bool changed=false;
    {
        std::lock_guard lock(data->mutex);
        changed=focus!=data->focus;data->focus=focus;auto& nodes=data->nodes;
        nodes.resize(ui.controls().size());
        size_t i=0;
        for(auto n:ui.controls()){
            Rect r=n->bounds;
            auto& e=nodes[i++];e.id=n->key;e.label=n->label;e.bounds={pt.x+r.x*scale,pt.y+r.y*scale,r.w*scale,r.h*scale};
            e.status=n->status;e.text=n->action.type==A::Text;
            if(n->action.type==A::MusicFilter)e.label=L"Search filter, "+e.label;
            if(n->action.type==A::SearchSource)e.label=L"Search in "+e.label;
            e.discrete=n->action.type==A::MixValue||n->action.type==A::Enhance||n->action.type==A::Band||n->action.type==A::Fade;
            e.range=n->range;e.selected=n->selected;e.edit=n->edit;e.disabled=n->disabled;e.value=n->value;e.lo=n->lo;e.hi=n->hi;
        }
    }
    if(changed&&focus&&UiaClientsAreListening()){
        auto target=new Provider(data,focus);UiaRaiseAutomationEvent(target,UIA_AutomationFocusChangedEventId);target->Release();
    }
}
void Accessibility::apply(UI& ui,WPARAM w,LPARAM l){
    int id=int(w>>2);
    switch(w&3){
    case 0:ui.focusControl(id);break;
    case 1:ui.invoke(id);break;
    case 2:ui.setValue(id,std::bit_cast<double>(l));break;
    }
}
}
