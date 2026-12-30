#include "blo.hpp"
#include "chromium.hpp"
#include "bloody.hpp"
int RunWinMain(HINSTANCE h,LPTSTR cmd,int show,void* sandbox,cef_version_info_t* info){
 if(!sandbox||!info)return 2;
 SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
 cef_main_args_t args{h};
 if(wcsstr(GetCommandLine(),L"--type=")){
  cef_api_hash(CEF_API_VERSION,0);return cef_execute_process(&args,nullptr,sandbox);
 }
 SetCurrentProcessExplicitAppUserModelID(L"Bloody.BLO.Alpha");
 CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
 int rc=0;
 try{
  Desktop a;a.browser.args=args;a.browser.sandbox=sandbox;
  a.launch();MSG m{};
  while(!a.done&&!a.launchEngine&&GetMessage(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
  if(!a.done){
   cef_api_hash(CEF_API_VERSION,0);
   if(cef_execute_process(&args,nullptr,sandbox)!=-1)return 3;
   if(a.browser.start(a.priv)){cef_run_message_loop();a.browser.end();}
   else {MessageBox(a.win,L"Chromium failed to initialize. Close other Bloody BLO windows and try again.",L"Bloody",MB_OK);rc=4;}
   if(!a.done)DestroyWindow(a.win);
  }
 }catch(...){MessageBox(nullptr,L"Could not start the native window.",L"Bloody",MB_OK);rc=1;}
 CoUninitialize();return rc;
}
