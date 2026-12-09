// Made by Tiger Fury. Test build: data-only aspect correction after SafeDisc unlocks.
#include <windows.h>
#pragma comment(lib, "user32.lib")
#include <cmath>
#include <cstring>
#include <cstdio>
static HMODULE self;
static volatile LONG started=0;
static volatile LONG modesPatched=0;
static wchar_t logpath[MAX_PATH];
static BOOL CALLBACK RefreshChooser(HWND hwnd,LPARAM state){
 DWORD pid=0;GetWindowThreadProcessId(hwnd,&pid);
 if(pid!=GetCurrentProcessId()||!GetDlgItem(hwnd,0x404)||!GetDlgItem(hwnd,0x424))return TRUE;
 // The original dialog explicitly handles this message by rebuilding its mode list.
 if(PostMessageW(hwnd,0x503,0,0))*reinterpret_cast<bool*>(state)=true;
 return FALSE;
}
static bool QueueChooserRefresh(){bool queued=false;EnumWindows(RefreshChooser,reinterpret_cast<LPARAM>(&queued));return queued;}
static void Log(const char* text){HANDLE h=CreateFileW(logpath,FILE_APPEND_DATA,FILE_SHARE_READ,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);if(h!=INVALID_HANDLE_VALUE){DWORD n;WriteFile(h,text,(DWORD)strlen(text),&n,nullptr);CloseHandle(h);}}
static bool Readable(void* p,size_t n){MEMORY_BASIC_INFORMATION m{};return VirtualQuery(p,&m,sizeof(m))&&m.State==MEM_COMMIT&&!(m.Protect&(PAGE_NOACCESS|PAGE_GUARD))&&reinterpret_cast<BYTE*>(p)+n<=reinterpret_cast<BYTE*>(m.BaseAddress)+m.RegionSize;}
static float ReadFloat(BYTE* base,size_t rva){float f;memcpy(&f,base+rva,4);return f;}
static bool StoreFloat(BYTE* p,float value){DWORD old;if(!VirtualProtect(p,4,PAGE_READWRITE,&old))return false;LONG bits;memcpy(&bits,&value,4);InterlockedExchange(reinterpret_cast<volatile LONG*>(p),bits);DWORD unused;return !!VirtualProtect(p,4,old,&unused);}
static float AspectFactor(float w,float h){return (w/h)/(4.0f/3.0f);}
static bool InstallModePatches(BYTE* base){
 const BYTE oldAspect[]={0x0f,0x85,0xd1,0,0,0};const BYTE nop6[]={0x90,0x90,0x90,0x90,0x90,0x90};
 const BYTE oldWidth[]={0x3d,0x40,0x06,0,0};const BYTE newWidth[]={0x3d,0x00,0x1e,0,0};
 const BYTE oldRefresh[]={0x0f,0x87,0x8f,0,0,0};
 if(!Readable(base+0x344b,0x48))return false;
 if((memcmp(base+0x344b,oldAspect,6)&&memcmp(base+0x344b,nop6,6)) || (memcmp(base+0x345c,oldWidth,5)&&memcmp(base+0x345c,newWidth,5)) || (memcmp(base+0x348d,oldRefresh,6)&&memcmp(base+0x348d,nop6,6)))return false;
 DWORD old;if(!VirtualProtect(base+0x344b,0x48,PAGE_EXECUTE_READWRITE,&old))return false;
 memcpy(base+0x344b,nop6,6);memcpy(base+0x345c,newWidth,5);memcpy(base+0x348d,nop6,6);
 DWORD unused;BOOL restored=VirtualProtect(base+0x344b,0x48,old,&unused);BOOL flushed=FlushInstructionCache(GetCurrentProcess(),base+0x344b,0x48);
 if(restored&&flushed){InterlockedExchange(&modesPatched,1);return true;}return false;
}
static bool FullLocalInstall(){
 wchar_t path[MAX_PATH];if(!GetModuleFileNameW(self,path,MAX_PATH))return false;
 wchar_t* name=wcsrchr(path,L'\\');if(!name)return false;
 if(wcscpy_s(name+1,MAX_PATH-(name+1-path),L"wsc2005.dat"))return false;
 WIN32_FILE_ATTRIBUTE_DATA a{};return GetFileAttributesExW(path,GetFileExInfoStandard,&a)&&!(a.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)&&(a.nFileSizeHigh!=0||a.nFileSizeLow>=512692515);
}
static bool InstallLocalDiscCheck(BYTE* base,bool fullInstall){
 if(!fullInstall||!Readable(base+0x864b0,8))return false;
 const BYTE before[]={0x81,0xec,0x08,0x04,0,0,0x53,0x55};
 const BYTE after[]={0xb8,1,0,0,0,0xc2,4,0};
 if(!memcmp(base+0x864b0,after,8))return true;
 if(memcmp(base+0x864b0,before,8))return false;
 DWORD old;if(!VirtualProtect(base+0x864b0,8,PAGE_EXECUTE_READWRITE,&old))return false;
 memcpy(base+0x864b0,after,8);DWORD unused;BOOL restored=VirtualProtect(base+0x864b0,8,old,&unused);BOOL flushed=FlushInstructionCache(GetCurrentProcess(),base+0x864b0,8);return restored&&flushed;
}
static bool ApplyAspect(BYTE* base,float factor,float last){
 if(!std::isfinite(factor)||factor<0.25f||factor>4.0f||last<=0)return false;
 float current=ReadFloat(base,0x3c75b0);if(fabsf(current-last)>0.00001f)return false;
 if(!StoreFloat(base+0x3c75b0,factor))return false;
 float active=ReadFloat(base,0x3c799c);
 return !std::isfinite(active)||active<=0||active>=16||StoreFloat(base+0x3c799c,active*(factor/last));
}
static DWORD WINAPI Worker(void*){
 HMODULE pin;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(&Worker),&pin);
 GetModuleFileNameW(self,logpath,MAX_PATH);wchar_t* end=wcsrchr(logpath,L'.');if(end)wcscpy_s(end,MAX_PATH-(end-logpath),L".log");
 Log("WSC2005 widescreen test: waiting for decrypted display code.\r\n");
 BYTE* base=reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
 const BYTE signature[]={0xd9,0x05,0xb0,0x75,0x7c,0x00,0x83,0xec,0x1c};
 const BYTE multiply[]={0xd8,0x0d,0x68,0x07,0x77,0x00};
 for(unsigned i=0;i<12000;i++){
  if(Readable(base+0x558b0,9)&&Readable(base+0x558ca,6)&&!memcmp(base+0x558b0,signature,9)&&!memcmp(base+0x558ca,multiply,6)&&InstallModePatches(base))goto ready;
  Sleep(10);
 }
 Log("Unsupported build or game did not unlock in time; no changes applied.\r\n");return 0;
ready:
 Log("Native resolution menu unlocked: non-4:3 modes, widths up to 7680 and higher refresh rates.\r\n");
 Log(InstallLocalDiscCheck(base,FullLocalInstall())?"Verified local game data; additional game CD check disabled for this session.\r\n":"Additional CD check unchanged (local data or code did not match).\r\n");
 if(!Readable(base+0x3c75b0,4)||!Readable(base+0x3c7398,8)||!Readable(base+0x3c799c,4)){Log("Display data unavailable; skipped.\r\n");return 0;}
 if(ReadFloat(base,0x3c75b0)!=1.0f){Log("Aspect multiplier already modified; skipped to avoid conflict.\r\n");return 0;}
 float last=1.0f;
 bool chooserRefreshed=false;unsigned refreshChecks=0;
 Log("Verified display code. Monitoring native render dimensions.\r\n");
 for(;;){
  if(!chooserRefreshed&&refreshChecks++<300){chooserRefreshed=QueueChooserRefresh();if(chooserRefreshed)Log("Queued original graphics chooser refresh (message 0x503).\r\n");}
  float w=ReadFloat(base,0x3c7398),h=ReadFloat(base,0x3c739c);
  if(std::isfinite(w)&&std::isfinite(h)&&w>=320&&w<=16384&&h>=240&&h<=16384){
   float factor=AspectFactor(w,h);
   if(factor>=0.25f&&factor<=4.0f&&fabsf(factor-last)>0.00001f){
    float current=ReadFloat(base,0x3c75b0);
    if(fabsf(current-last)>0.00001f){Log("Another mod changed the multiplier; monitoring stopped.\r\n");return 0;}
    if(!ApplyAspect(base,factor,last)){Log("Could not update aspect data.\r\n");return 0;}
    char message[160];sprintf_s(message,"Render %.0fx%.0f: aspect multiplier %.6f -> %.6f\r\n",w,h,last,factor);Log(message);last=factor;
   }
  }
  Sleep(200);
 }
}
extern "C" __declspec(dllexport) void InitializeASI(){if(InterlockedCompareExchange(&started,1,0)==0){
 // D3D8 is loaded before mode enumeration. Patch synchronously if already unlocked.
 InstallModePatches(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)));
 HANDLE h=CreateThread(nullptr,0,Worker,nullptr,0,nullptr);if(h)CloseHandle(h);
}}
BOOL WINAPI DllMain(HINSTANCE h,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH){self=h;InitializeASI();}return TRUE;}

