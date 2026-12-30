#define COBJMACROS
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <oleauto.h>
#include <wincrypt.h>
#include <shellapi.h>
#include <strsafe.h>
#include "out/samples.h"
#define TITLE L"Công Thức STEM"
static const GUID cls={0x87a81e11,0x1525,0x4f72,{0x8b,0x35,0x44,0x76,0x75,0x12,0x68,0x5b}};
static const GUID ext={0xb65ad801,0xabaf,0x11d0,{0xbb,0x8b,0x00,0xa0,0xc9,0x0f,0x27,0x44}};
static const GUID rib={0x000c0396,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static HMODULE module;
static LONG objects;
BOOL WINAPI DllMain(HINSTANCE m,DWORD why,LPVOID p){
  if(why==DLL_PROCESS_ATTACH) module=m;
  return TRUE;
}
static BOOL asset(WCHAR *path,const WCHAR *name){
  DWORD count=GetModuleFileNameW(module,path,MAX_PATH);
  if(!count||count>=MAX_PATH)return FALSE;
  WCHAR *tail=wcsrchr(path,L'\\');
  return tail && SUCCEEDED(StringCchCopyW(tail+1,MAX_PATH-(tail+1-path),name));
}
static BSTR readXML(const WCHAR *name){
  WCHAR path[MAX_PATH];
  if(!asset(path,name))return NULL;
  HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
  if(f==INVALID_HANDLE_VALUE)return NULL;
  DWORD n=GetFileSize(f,NULL),got=0;
  char *bytes=n>0&&n<262144?HeapAlloc(GetProcessHeap(),0,n):NULL;
  BSTR result=NULL;
  if(bytes&&ReadFile(f,bytes,n,&got,NULL)&&got==n){
    int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes,n,NULL,0);
    if(size>0 && (result=SysAllocStringLen(NULL,size)))MultiByteToWideChar(CP_UTF8,0,bytes,n,result,size);
  }
  if(bytes)HeapFree(GetProcessHeap(),0,bytes);
  CloseHandle(f);
  return result;
}
// Office Automation accepts arguments in reverse order.
static HRESULT invoke(IDispatch *d,WCHAR *name,WORD mode,VARIANT *args,UINT n,VARIANT *out){
  if(!d)return E_POINTER;
  DISPID id;
  HRESULT hr=IDispatch_GetIDsOfNames(d,&IID_NULL,&name,1,LOCALE_USER_DEFAULT,&id);
  if(FAILED(hr))return hr;
  DISPPARAMS params={args,NULL,n,0};
  return IDispatch_Invoke(d,id,&IID_NULL,LOCALE_USER_DEFAULT,mode,&params,out,NULL,NULL);
}
static IDispatch *child(IDispatch *d,WCHAR *name){
  VARIANT v={0};
  if(SUCCEEDED(invoke(d,name,DISPATCH_PROPERTYGET,NULL,0,&v))&&v.vt==VT_DISPATCH)return v.pdispVal;
  VariantClear(&v);
  return NULL;
}
static void drop(IDispatch *d){if(d)IDispatch_Release(d);}
static HRESULT insert(IDispatch *app,int index,IDispatch *testTarget){
  WCHAR name[32],path[MAX_PATH];
  VARIANT host={0},result={0};
  HRESULT hr=invoke(app,L"Name",DISPATCH_PROPERTYGET,NULL,0,&host);
  if(FAILED(hr)||host.vt!=VT_BSTR){VariantClear(&host);return E_FAIL;}
  BOOL word=wcsstr(host.bstrVal,L"Word")!=NULL,excel=wcsstr(host.bstrVal,L"Excel")!=NULL;
  VariantClear(&host);
  StringCchPrintfW(name,32,L"ct%d.%s",index,word?L"xml":L"png");
  if(word){
    IDispatch *sel=testTarget?NULL:child(app,L"Selection"),*range=testTarget?testTarget:child(sel,L"Range");
    if(testTarget)IDispatch_AddRef(range);
    VARIANT xml={.vt=VT_BSTR,.bstrVal=readXML(name)};
    hr=xml.bstrVal?invoke(range,L"InsertXML",DISPATCH_METHOD,&xml,1,&result):E_FAIL;
    VariantClear(&xml);drop(range);drop(sel);
  }else{
    if(!asset(path,name))return E_FAIL;
    IDispatch *win=NULL,*view=NULL,*target=NULL,*cell=NULL;
    float left=48,top=80;
    if(testTarget){target=testTarget;IDispatch_AddRef(target);}
    else if(excel){
      target=child(app,L"ActiveSheet");cell=child(app,L"ActiveCell");
      VARIANT x={0},y={0};
      if(SUCCEEDED(invoke(cell,L"Left",DISPATCH_PROPERTYGET,NULL,0,&x))&&x.vt==VT_R8)left=x.dblVal;
      if(SUCCEEDED(invoke(cell,L"Top",DISPATCH_PROPERTYGET,NULL,0,&y))&&y.vt==VT_R8)top=y.dblVal;
      VariantClear(&x);VariantClear(&y);
    }else{
      win=child(app,L"ActiveWindow");view=child(win,L"View");target=child(view,L"Slide");
    }
    IDispatch *shapes=child(target,L"Shapes");
    VARIANT a[7]={{.vt=VT_R4,.fltVal=samples[index].h},{.vt=VT_R4,.fltVal=samples[index].w},
      {.vt=VT_R4,.fltVal=top},{.vt=VT_R4,.fltVal=left},{.vt=VT_I4,.lVal=-1},
      {.vt=VT_I4,.lVal=0},{.vt=VT_BSTR,.bstrVal=SysAllocString(path)}};
    hr=invoke(shapes,L"AddPicture",DISPATCH_METHOD,a,7,&result);
    VariantClear(&a[6]);drop(shapes);drop(cell);drop(target);drop(view);drop(win);
  }
  VariantClear(&result);
  return hr;
}
// Only write through object references returned by Add. Never use the user's selection in a test.
static IDispatch *addObject(IDispatch *collection,VARIANT *args,UINT n,HRESULT *status){
  VARIANT v={0};
  *status=invoke(collection,L"Add",DISPATCH_METHOD,args,n,&v);
  if(SUCCEEDED(*status)&&v.vt==VT_DISPATCH&&v.pdispVal)return v.pdispVal;
  if(SUCCEEDED(*status))*status=E_UNEXPECTED;
  VariantClear(&v);
  return NULL;
}
static LONG itemCount(IDispatch *target,BOOL word){
  IDispatch *items=child(target,word?L"OMaths":L"Shapes");
  VARIANT n={0};
  LONG result=-1;
  if(SUCCEEDED(invoke(items,L"Count",DISPATCH_PROPERTYGET,NULL,0,&n))&&
     SUCCEEDED(VariantChangeType(&n,&n,0,VT_I4)))result=n.lVal;
  VariantClear(&n);drop(items);return result;
}
// Local test evidence. No document text or user identifiers are collected.
static BOOL recordCheck(const WCHAR *host,const WCHAR *version,LONG before,LONG after,HRESULT hr){
  WCHAR dll[MAX_PATH],path[MAX_PATH],leaf[64];
  if(!GetModuleFileNameW(module,dll,MAX_PATH))return FALSE;
  HANDLE file=CreateFileW(dll,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,0,NULL);
  if(file==INVALID_HANDLE_VALUE)return FALSE;
  DWORD size=GetFileSize(file,NULL),got=0,len=32;
  BYTE hash[32],*data=size>0&&size<=4194304?HeapAlloc(GetProcessHeap(),0,size):NULL;
  BOOL ok=data&&ReadFile(file,data,size,&got,NULL)&&got==size&&
    CryptHashCertificate2(L"SHA256",0,NULL,data,size,hash,&len)&&len==32;
  CloseHandle(file);
  if(data)HeapFree(GetProcessHeap(),0,data);
  if(!ok)return FALSE;
  char hex[65],line[640],ver[40]="unknown";
  for(int i=0;i<32;i++)StringCchPrintfA(hex+2*i,3,"%02x",(unsigned)hash[i]);
  if(version&&wcslen(version)<32&&wcsspn(version,L"0123456789.")==wcslen(version))
    WideCharToMultiByte(CP_UTF8,0,version,-1,ver,sizeof(ver),NULL,NULL);
  SYSTEMTIME st;GetSystemTime(&st);
  const char *app=wcsstr(host,L"Word")?"Word":wcsstr(host,L"Excel")?"Excel":"PowerPoint";
  if(FAILED(StringCchPrintfA(line,sizeof(line),
    "{\"host\":\"%s\",\"version\":\"%s\",\"bits\":%u,\"utc\":\"%04u-%02u-%02uT%02u:%02u:%02uZ\",\"sample\":24,\"before\":%ld,\"after\":%ld,\"hresult\":\"0x%08X\",\"dll_sha256\":\"%s\",\"passed\":%s}\n",
    app,ver,(unsigned)(sizeof(void*)*8),st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond,
    before,after,(unsigned)hr,hex,SUCCEEDED(hr)?"true":"false")))return FALSE;
  StringCchPrintfW(leaf,64,L"office-%S.json",app);
  if(!asset(path,leaf))return FALSE;
  WCHAR tmp[MAX_PATH];
  if(FAILED(StringCchPrintfW(tmp,MAX_PATH,L"%s.%lu.tmp",path,GetCurrentProcessId())))return FALSE;
  file=CreateFileW(tmp,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
  if(file==INVALID_HANDLE_VALUE)return FALSE;
  size=lstrlenA(line);
  ok=WriteFile(file,line,size,&got,NULL)&&got==size;
  CloseHandle(file);
  if(!ok||!MoveFileExW(tmp,path,MOVEFILE_REPLACE_EXISTING)){DeleteFileW(tmp);return FALSE;}
  return TRUE;
}
static void checkOffice(IDispatch *app){
  if(MessageBoxW(NULL,L"Thử chèn tọa độ trong tài liệu mới và ghi kết quả JSON cục bộ? Không lưu tài liệu hay gửi dữ liệu.",TITLE,MB_OKCANCEL|MB_ICONQUESTION)!=IDOK)return;
  VARIANT host={0},version={0};
  HRESULT hr=invoke(app,L"Name",DISPATCH_PROPERTYGET,NULL,0,&host);
  if(FAILED(hr)||host.vt!=VT_BSTR){VariantClear(&host);MessageBoxW(NULL,L"Không đọc được tên ứng dụng Office.",TITLE,MB_ICONWARNING);return;}
  invoke(app,L"Version",DISPATCH_PROPERTYGET,NULL,0,&version);
  BOOL word=wcsstr(host.bstrVal,L"Word")!=NULL, excel=wcsstr(host.bstrVal,L"Excel")!=NULL;
  IDispatch *collection=child(app,word?L"Documents":excel?L"Workbooks":L"Presentations");
  IDispatch *doc=addObject(collection,NULL,0,&hr),*target=NULL,*slides=NULL,*range=NULL;
  if(doc){
    if(word){target=doc;IDispatch_AddRef(target);range=child(doc,L"Content");}
    else if(excel)target=child(doc,L"ActiveSheet");
    else{
      slides=child(doc,L"Slides");
      VARIANT args[2]={{.vt=VT_I4,.lVal=12},{.vt=VT_I4,.lVal=1}};
      target=addObject(slides,args,2,&hr);
    }
  }
  LONG before=itemCount(target,word),after=-1;
  if(before!=0||(word&&!range)){if(SUCCEEDED(hr))hr=E_FAIL;}
  else{
    hr=insert(app,24,word?range:target);
    after=itemCount(target,word);
    if(SUCCEEDED(hr)&&after!=1)hr=E_FAIL;
  }
  WCHAR info[450];
  StringCchPrintfW(info,450,L"%s %s · %u-bit · RC2\n%s\n%s: %ld → %ld\nHRESULT 0x%08X\n\nChỉ kiểm tra chèn mẫu trong ứng dụng này. Hãy kiểm tra hiển thị và đóng tài liệu thử khi xong.",
    host.bstrVal,version.vt==VT_BSTR?version.bstrVal:L"",(unsigned)(sizeof(void*)*8),
    SUCCEEDED(hr)?L"Đạt kiểm tra chèn mẫu":L"Chưa đạt kiểm tra chèn mẫu",word?L"Phương trình":L"Đối tượng",before,after,(unsigned)hr);
  BOOL logged=recordCheck(host.bstrVal,version.vt==VT_BSTR?version.bstrVal:NULL,before,after,hr);
  StringCchCatW(info,450,logged?L"\nĐã ghi JSON trong %LOCALAPPDATA%\\LongNgo.CongThucSTEM.":L"\nKhông ghi được JSON.");
  drop(range);drop(target);drop(slides);drop(doc);drop(collection);VariantClear(&version);VariantClear(&host);
  MessageBoxW(NULL,info,TITLE,SUCCEEDED(hr)?MB_ICONINFORMATION:MB_ICONWARNING);
}
// Two dual interfaces share identity, lifetime and callback dispatch.
typedef struct Addin Addin;
typedef struct {const void *vt; Addin *owner;} Face;
struct Addin {Face connect,ribbon; LONG refs; IDispatch *app;};
#define COM HRESULT STDMETHODCALLTYPE
static ULONG STDMETHODCALLTYPE retain(Face *f){return InterlockedIncrement(&f->owner->refs);}
static ULONG STDMETHODCALLTYPE release(Face *f){
  Addin *a=f->owner;LONG r=InterlockedDecrement(&a->refs);
  if(!r){drop(a->app);HeapFree(GetProcessHeap(),0,a);InterlockedDecrement(&objects);}
  return r;
}
static COM query(Face *f,REFIID iid,void **out){
  if(!out)return E_POINTER;
  *out=NULL;
  if(IsEqualGUID(iid,&IID_IUnknown)||IsEqualGUID(iid,&IID_IDispatch)||IsEqualGUID(iid,&ext))*out=&f->owner->connect;
  else if(IsEqualGUID(iid,&rib))*out=&f->owner->ribbon;
  else return E_NOINTERFACE;
  retain(f);return S_OK;
}
static COM count(Face *f,UINT *n){*n=0;return S_OK;}
static COM typeinfo(Face *f,UINT i,LCID l,ITypeInfo **p){return DISP_E_BADINDEX;}
static COM names(Face *f,REFIID id,LPOLESTR *n,UINT size,LCID l,DISPID *out){
  if(size!=1)return DISP_E_UNKNOWNNAME;
  *out=DISPID_UNKNOWN;
  if(!_wcsicmp(*n,L"OpenEditor"))*out=100;
  if(!_wcsicmp(*n,L"CheckOffice"))*out=103;
  if(!_wcsicmp(*n,L"AboutStem"))*out=101;
  if(!_wcsicmp(*n,L"GetCustomUI"))*out=102;
  for(int i=0;i<ARRAYSIZE(samples);i++)if(!_wcsicmp(*n,samples[i].name))*out=200+i;
  return *out==DISPID_UNKNOWN?DISP_E_UNKNOWNNAME:S_OK;
}
static COM ui(Face *f,BSTR id,BSTR *out){
  if(!out)return E_POINTER;
  *out=readXML(L"ribbon.xml");return *out?S_OK:E_FAIL;
}
static COM action(Face *f,DISPID id,REFIID riid,LCID l,WORD flags,DISPPARAMS *params,VARIANT *v,EXCEPINFO *ex,UINT *arg){
  if(v)VariantInit(v);
  if(id==102&&v){v->vt=VT_BSTR;return ui(f,NULL,&v->bstrVal);}
  if(id==103){checkOffice(f->owner->app);return S_OK;}
  if(id==101){
    MessageBoxW(NULL,L"Đặt con trỏ trong Word, chọn trang chiếu hoặc ô Excel rồi bấm tên mẫu.\nWord chèn phương trình. Excel và PowerPoint chèn ảnh.\nSoạn công thức mở trình soạn ngoại tuyến để xuất PNG.\n\nLong Ngo · 1.0.0 RC2",TITLE,MB_ICONINFORMATION);
    return S_OK;
  }
  if(id==100){
    WCHAR path[MAX_PATH];
    if(!asset(path,L"demo.html")||(INT_PTR)ShellExecuteW(NULL,L"open",path,NULL,NULL,SW_SHOWNORMAL)<=32)
      MessageBoxW(NULL,L"Không mở được trình soạn ngoại tuyến. Hãy kiểm tra trình duyệt mặc định.",TITLE,MB_ICONWARNING);
    return S_OK;
  }
  if(id<200||id>=200+ARRAYSIZE(samples))return DISP_E_MEMBERNOTFOUND;
  HRESULT hr=insert(f->owner->app,id-200,NULL);
  if(FAILED(hr)){
    WCHAR tip[240];StringCchPrintfW(tip,240,L"Không chèn được mẫu (0x%08X). Hãy chọn vị trí có thể chỉnh sửa hoặc dùng Soạn công thức để tải PNG.",(unsigned)hr);
    MessageBoxW(NULL,tip,TITLE,MB_ICONWARNING);
  }
  return S_OK;
}
static COM onConnect(Face *f,IDispatch *app,LONG mode,IDispatch *obj,SAFEARRAY **custom){
  if(!app)return E_POINTER;
  IDispatch_AddRef(app);drop(f->owner->app);f->owner->app=app;return S_OK;
}
static COM disconnect(Face *f,LONG mode,SAFEARRAY **custom){
  IDispatch *d=f->owner->app;f->owner->app=NULL;drop(d);return S_OK;
}
static COM event(Face *f,SAFEARRAY **custom){return S_OK;}
static const void *const connectionVT[]={query,retain,release,count,typeinfo,names,action,onConnect,disconnect,event,event,event};
static const void *const ribbonVT[]={query,retain,release,count,typeinfo,names,action,ui};
static ULONG STDMETHODCALLTYPE factoryRef(IClassFactory *p){return 2;}
static ULONG STDMETHODCALLTYPE factoryDrop(IClassFactory *p){return 1;}
static COM factoryQuery(IClassFactory *p,REFIID iid,void **out){
  if(!out)return E_POINTER;
  *out=NULL;
  if(!IsEqualGUID(iid,&IID_IUnknown)&&!IsEqualGUID(iid,&IID_IClassFactory))return E_NOINTERFACE;
  *out=p;return S_OK;
}
static COM create(IClassFactory *p,IUnknown *outer,REFIID iid,void **out){
  if(outer)return CLASS_E_NOAGGREGATION;
  Addin *a=HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,sizeof(*a));
  if(!a)return E_OUTOFMEMORY;
  InterlockedIncrement(&objects);
  a->refs=1;a->connect=(Face){connectionVT,a};a->ribbon=(Face){ribbonVT,a};
  HRESULT hr=query(&a->connect,iid,out);release(&a->connect);return hr;
}
static COM lock(IClassFactory *p,BOOL on){InterlockedExchangeAdd(&objects,on?1:-1);return S_OK;}
static IClassFactoryVtbl factoryVT={factoryQuery,factoryRef,factoryDrop,create,lock};
static IClassFactory factory={&factoryVT};
STDAPI DllGetClassObject(REFCLSID id,REFIID iid,void **out){
  if(!IsEqualGUID(id,&cls))return CLASS_E_CLASSNOTAVAILABLE;
  return factoryQuery(&factory,iid,out);
}
STDAPI DllCanUnloadNow(void){return objects?S_FALSE:S_OK;}
