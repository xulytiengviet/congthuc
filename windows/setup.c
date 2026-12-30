#define UNICODE
#define _UNICODE
#include <windows.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <strsafe.h>
#include "out/payload.h"
#define TITLE L"Công Thức STEM"
#define PROG L"LongNgo.CongThucSTEM"
#define CLS L"{87A81E11-1525-4F72-8B35-44767512685B}"
#define CLKEY L"Software\\Classes\\CLSID\\" CLS
#define PRKEY L"Software\\Classes\\" PROG
#define HOST(n) L"Software\\Microsoft\\Office\\" n L"\\Addins\\" PROG
static const WCHAR *hosts[]={HOST(L"Word"),HOST(L"Excel"),HOST(L"PowerPoint")};
static WCHAR dir[MAX_PATH];
static BOOL path(WCHAR *p,const WCHAR *leaf){
  return SUCCEEDED(StringCchPrintfW(p,MAX_PATH,L"%s\\%s",dir,leaf));
}
static BOOL busy(void){
  HANDLE h=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
  if(h==INVALID_HANDLE_VALUE)return TRUE;
  PROCESSENTRY32W e={.dwSize=sizeof(e)};
  BOOL found=FALSE;
  if(Process32FirstW(h,&e))do{
    if(!_wcsicmp(e.szExeFile,L"WINWORD.EXE")||!_wcsicmp(e.szExeFile,L"EXCEL.EXE")||!_wcsicmp(e.szExeFile,L"POWERPNT.EXE")){found=TRUE;break;}
  }while(Process32NextW(h,&e));
  CloseHandle(h);
  return found;
}
static BOOL value(REGSAM view,const WCHAR *key,const WCHAR *name,const WCHAR *data){
  HKEY k;DWORD behavior=3;
  if(RegCreateKeyExW(HKEY_CURRENT_USER,key,0,NULL,0,KEY_SET_VALUE|view,NULL,&k,NULL))return FALSE;
  LSTATUS r=data?RegSetValueExW(k,name,0,REG_SZ,(BYTE*)data,(lstrlenW(data)+1)*2):
                 RegSetValueExW(k,name,0,REG_DWORD,(BYTE*)&behavior,sizeof behavior);
  RegCloseKey(k);return r==ERROR_SUCCESS;
}
static BOOL erase(REGSAM view,const WCHAR *key){
  LSTATUS r=RegDeleteKeyExW(HKEY_CURRENT_USER,key,view,0);
  return !r||r==ERROR_FILE_NOT_FOUND||r==ERROR_PATH_NOT_FOUND;
}
static BOOL registerView(REGSAM view,BOOL remove){
  WCHAR dll[MAX_PATH];
  if(remove){
    BOOL ok=TRUE;
    for(int i=0;i<ARRAYSIZE(hosts);i++)ok &= erase(view,hosts[i]);
    ok &= erase(view,CLKEY L"\\InprocServer32");
    ok &= erase(view,CLKEY L"\\ProgID");
    ok &= erase(view,CLKEY);
    ok &= erase(view,PRKEY L"\\CLSID");
    ok &= erase(view,PRKEY);
    return ok;
  }
  if(!path(dll,view==KEY_WOW64_64KEY?L"x86_64.dll":L"x86.dll")||
    !value(view,PRKEY,NULL,TITLE)||!value(view,PRKEY L"\\CLSID",NULL,CLS)||
    !value(view,CLKEY,NULL,TITLE)||!value(view,CLKEY L"\\ProgID",NULL,PROG)||
    !value(view,CLKEY L"\\InprocServer32",NULL,dll)||
    !value(view,CLKEY L"\\InprocServer32",L"ThreadingModel",L"Apartment"))return FALSE;
  for(int i=0;i<ARRAYSIZE(hosts);i++){
    if(!value(view,hosts[i],L"FriendlyName",TITLE)||
       !value(view,hosts[i],L"Description",L"Công thức Toán, Vật lý, Hóa học, Sinh học và Địa lý")||
       !value(view,hosts[i],L"LoadBehavior",NULL))return FALSE;
  }
  return TRUE;
}
static BOOL files(BOOL remove){
  if(!remove&&!CreateDirectoryW(dir,NULL)&&GetLastError()!=ERROR_ALREADY_EXISTS)return FALSE;
  DWORD attrs=GetFileAttributesW(dir);
  if(attrs==INVALID_FILE_ATTRIBUTES)return remove&&GetLastError()==ERROR_FILE_NOT_FOUND;
  if((attrs&FILE_ATTRIBUTE_REPARSE_POINT)||!(attrs&FILE_ATTRIBUTE_DIRECTORY))return FALSE;
  for(int i=0;i<ARRAYSIZE(payload);i++){
    WCHAR p[MAX_PATH];
    if(!path(p,payload[i].name))return FALSE;
    if(remove){
      if(!DeleteFileW(p)&&GetLastError()!=ERROR_FILE_NOT_FOUND)return FALSE;
    }else{
      WCHAR tmp[MAX_PATH];
      if(!GetTempFileNameW(dir,L"cts",0,tmp))return FALSE;
      HANDLE f=CreateFileW(tmp,GENERIC_WRITE,0,NULL,TRUNCATE_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
      DWORD done=0;
      BOOL ok=f!=INVALID_HANDLE_VALUE&&WriteFile(f,payload[i].bytes,payload[i].size,&done,NULL)&&done==payload[i].size;
      if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);
      if(!ok||!MoveFileExW(tmp,p,MOVEFILE_REPLACE_EXISTING)){DeleteFileW(tmp);return FALSE;}
    }
  }
  if(remove)RemoveDirectoryW(dir);
  return TRUE;
}
int WINAPI WinMain(HINSTANCE hi,HINSTANCE prev,LPSTR args,int show){
  int choice=MessageBoxW(NULL,L"Công Thức STEM 1.0.0 RC3 · Long Ngo · Chưa ký số\n\nYes  —  Cài đặt hoặc cập nhật cho Word, Excel và PowerPoint trên tài khoản này.\nNo  —  Gỡ tiện ích.\nCancel  —  Thoát.\n\nHãy lưu tài liệu và đóng ba ứng dụng Office trước khi tiếp tục.",TITLE,MB_YESNOCANCEL|MB_ICONQUESTION);
  if(choice!=IDYES&&choice!=IDNO)return 0;
  BOOL remove=choice==IDNO,wide=FALSE;
  if(remove&&MessageBoxW(NULL,L"Gỡ Công Thức STEM khỏi Office?",TITLE,MB_OKCANCEL|MB_DEFBUTTON2)!=IDOK)return 0;
  while(busy())if(MessageBoxW(NULL,L"Hãy lưu tài liệu, đóng Word, Excel, PowerPoint và thử lại.",TITLE,MB_RETRYCANCEL|MB_ICONWARNING)!=IDRETRY)return 1;
  if(FAILED(SHGetFolderPathW(NULL,CSIDL_LOCAL_APPDATA,NULL,SHGFP_TYPE_CURRENT,dir))||
    FAILED(StringCchCatW(dir,MAX_PATH,L"\\LongNgo.CongThucSTEM"))||!IsWow64Process(GetCurrentProcess(),&wide))goto fail;
  if(!remove&&!files(FALSE))goto fail;
  if(!registerView(KEY_WOW64_32KEY,remove)||(wide&&!registerView(KEY_WOW64_64KEY,remove)))goto fail;
  if(remove&&!files(TRUE))goto fail;
  MessageBoxW(NULL,remove?L"Đã gỡ Công Thức STEM.":L"Đã đăng ký Công Thức STEM. Mở lại Word, Excel và PowerPoint. Trong từng ứng dụng, chọn Công Thức STEM → Kiểm tra Office để thử chèn vào tài liệu mới.\n\nĐể gỡ, chạy lại tệp này và chọn No.",TITLE,MB_ICONINFORMATION);
  return 0;
fail:
  MessageBoxW(NULL,L"Thao tác chưa hoàn tất. Kiểm tra quyền ghi trong LocalAppData và chính sách COM Add-ins. Hãy chạy lại để sửa hoặc gỡ.",TITLE,MB_ICONERROR);
  return 2;
}
