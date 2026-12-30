#pragma once
#include "include/capi/cef_app_capi.h"
#include "include/cef_sandbox_win.h"
#include "include/cef_version.h"
#include <atomic>
#include <set>
namespace chromium {
using namespace std;
using Str=wstring;
inline cef_string_t cs(const Str& v){return {(char16_t*)v.c_str(),v.size(),nullptr};}
inline Str str(const cef_string_t* s){return s&&s->str?Str((wchar_t*)s->str,s->length):L"";}
inline Str take(cef_string_userfree_t s){auto x=str(s);if(s)cef_string_userfree_free(s);return x;}
template<class T>void release(T* t){if(t){auto b=(cef_base_ref_counted_t*)t;b->release(b);}}
template<class T>T* retain(T* t){if(t)t->base.add_ref(&t->base);return t;}
template<class T>struct Handler {
 T api{};atomic<int> count{1};
 Handler(){
  api.base.size=sizeof(T);
  api.base.add_ref=[](cef_base_ref_counted_t*b){++((Handler*)b)->count;};
  api.base.release=[](cef_base_ref_counted_t*b)->int{auto p=(Handler*)b;if(--p->count)return 0;delete p;return 1;};
  api.base.has_one_ref=[](cef_base_ref_counted_t*b)->int{return ((Handler*)b)->count==1;};
  api.base.has_at_least_one_ref=[](cef_base_ref_counted_t*b)->int{return ((Handler*)b)->count>0;};
 }
};
template<class T>T* make(){return &(new Handler<T>)->api;}
inline bool web(Str s){transform(s.begin(),s.end(),s.begin(),::towlower);return s.starts_with(L"https://")||s.starts_with(L"http://");}
using Browser=cef_browser_t;
enum Notice{ADDRESS,TITLE,LOAD,CLOSED,POPUP,DOWNLOAD,KEY,FAILURE};
struct Engine{
 inline static Engine* instance=nullptr;
 function<void(Notice,int,Str,int)> notice;
 HWND owner{};cef_main_args_t args{};void* sandbox=nullptr;
 bool started=false,ready=false,closing=false;
 Str profile,cachePath,logFile,extensions;
 map<int,Browser*> pages;map<int,HWND> windows;
 cef_client_t* client{};cef_life_span_handler_t* life{};cef_display_handler_t* display{};
 cef_load_handler_t* loading{};cef_keyboard_handler_t* keys{};cef_download_handler_t* downloads{};
 cef_permission_handler_t* perms{};cef_request_handler_t* requests{};cef_app_t* app{};cef_browser_process_handler_t* proc{};
 int id(Browser*b){for(auto&[key,page]:pages)if(page->get_identifier(page)==b->get_identifier(b))return key;return 0;}
 void emit(Notice what,Browser*b,Str s={},int k=0){int i=id(b);if(i)notice(what,i,move(s),k);}
 static Engine& e(){return *instance;}
 void handlers(){
  client=make<cef_client_t>();life=make<cef_life_span_handler_t>();display=make<cef_display_handler_t>();
  loading=make<cef_load_handler_t>();keys=make<cef_keyboard_handler_t>();downloads=make<cef_download_handler_t>();
  perms=make<cef_permission_handler_t>();requests=make<cef_request_handler_t>();
  app=make<cef_app_t>();proc=make<cef_browser_process_handler_t>();
  app->on_before_command_line_processing=[](cef_app_t*,const cef_string_t*type,cef_command_line_t*cl){
   if(str(type).empty()&&!e().extensions.empty()){
    Str flag=L"load-extension";auto name=cs(flag),value=cs(e().extensions);
    cl->append_switch_with_value(cl,&name,&value);
   }
   release(cl);
  };
  app->get_browser_process_handler=[](cef_app_t*){return retain(e().proc);};
  proc->on_context_initialized=[](cef_browser_process_handler_t*){e().ready=true;PostMessage(e().owner,WM_APP+3,0,0);};
  client->get_life_span_handler=[](cef_client_t*){return retain(e().life);};
  client->get_display_handler=[](cef_client_t*){return retain(e().display);};
  client->get_load_handler=[](cef_client_t*){return retain(e().loading);};
  client->get_keyboard_handler=[](cef_client_t*){return retain(e().keys);};
  client->get_download_handler=[](cef_client_t*){return retain(e().downloads);};
  client->get_permission_handler=[](cef_client_t*){return retain(e().perms);};
  client->get_request_handler=[](cef_client_t*){return retain(e().requests);};
  requests->on_render_process_terminated=[](cef_request_handler_t*,Browser*b,cef_termination_status_t,int,const cef_string_t*){e().emit(FAILURE,b,L"Renderer stopped. Reload to retry.");release(b);};
  requests->on_before_browse=[](cef_request_handler_t*,Browser*b,cef_frame_t*f,cef_request_t*r,int,int)->int{
   auto u=take(r->get_url(r));bool deny=f->is_main(f)&&!web(u)&&u!=L"about:blank";
   release(r);release(f);release(b);return deny;
  };
  life->on_before_popup=[](cef_life_span_handler_t*,Browser*b,cef_frame_t*f,int,const cef_string_t*u,const cef_string_t*,cef_window_open_disposition_t,int gesture,const cef_popup_features_t*,cef_window_info_t*,cef_client_t**,cef_browser_settings_t*,cef_dictionary_value_t** extra,int*)->int{
   auto url=str(u);if(gesture&&web(url))e().emit(POPUP,b,url);if(extra&&*extra){release(*extra);*extra=nullptr;}release(f);release(b);return 1;
  };
  life->do_close=[](cef_life_span_handler_t*,Browser*b){
   PostMessage(e().owner,WM_APP+7,e().id(b),0);release(b);return 1;
  };
  life->on_before_close=[](cef_life_span_handler_t*,Browser*b){
   auto& a=e();int i=a.id(b);if(i){
    auto p=a.pages.at(i);a.windows.erase(i);a.pages.erase(i);release(p);a.notice(CLOSED,i,L"",0);
   }
   release(b);if(a.closing&&a.pages.empty())cef_quit_message_loop();
  };
  display->on_address_change=[](cef_display_handler_t*,Browser*b,cef_frame_t*f,const cef_string_t*u){
   if(f->is_main(f)&&web(str(u)))e().emit(ADDRESS,b,str(u));release(f);release(b);
  };
  display->on_title_change=[](cef_display_handler_t*,Browser*b,const cef_string_t*s){e().emit(TITLE,b,str(s));release(b);};
  loading->on_loading_state_change=[](cef_load_handler_t*,Browser*b,int l,int back,int next){e().emit(LOAD,b,L"",l+2*back+4*next);release(b);};
  keys->on_pre_key_event=[](cef_keyboard_handler_t*,Browser*b,const cef_key_event_t*k,cef_event_handle_t,int*)->int{
   bool handle=k->type==KEYEVENT_RAWKEYDOWN&&(k->modifiers&EVENTFLAG_CONTROL_DOWN)&&Str(L"LTWBRDHGJ").find((wchar_t)k->windows_key_code)!=Str::npos;
   if(handle)PostMessage(e().owner,WM_APP+5,k->windows_key_code,0);release(b);return handle;
  };
  downloads->can_download=[](cef_download_handler_t*,Browser*b,const cef_string_t*u,const cef_string_t*)->int{
   release(b);return web(str(u))||str(u).starts_with(L"blob:https://");
  };
  downloads->on_before_download=[](cef_download_handler_t*,Browser*b,cef_download_item_t*d,const cef_string_t*,cef_before_download_callback_t*cb){
   cef_string_t path{};cb->cont(cb,&path,1);release(cb);release(d);release(b);return 1;
  };
  downloads->on_download_updated=[](cef_download_handler_t*,Browser*b,cef_download_item_t*d,cef_download_item_callback_t*cb){
   auto file=take(d->get_suggested_file_name(d));auto pct=d->get_percent_complete(d);
   if(!file.empty())e().emit(DOWNLOAD,b,file+(d->is_complete(d)?L"   •   Saved":d->is_canceled(d)?L"   •   Cancelled":pct<0?L"   •   Downloading":L"   •   "+to_wstring(pct)+L"%"),d->get_id(d));
   release(cb);release(d);release(b);
  };
  perms->on_request_media_access_permission=[](cef_permission_handler_t*,Browser*b,cef_frame_t*f,const cef_string_t*,uint32_t,cef_media_access_callback_t*cb){
   cb->cancel(cb);release(cb);release(f);release(b);return 1;
  };
  perms->on_show_permission_prompt=[](cef_permission_handler_t*,Browser*b,uint64_t,const cef_string_t*o,uint32_t kind,cef_permission_prompt_callback_t*cb){
   bool yes=kind==CEF_PERMISSION_TYPE_GEOLOCATION&&str(o).starts_with(L"https://")&&MessageBox(e().owner,(L"Allow this site to use your location?\n"+str(o)).c_str(),L"Bloody  •  Permission",MB_YESNO|MB_DEFBUTTON2)==IDYES;
   cb->cont(cb,yes?CEF_PERMISSION_RESULT_ACCEPT:CEF_PERMISSION_RESULT_DENY);release(cb);release(b);return 1;
  };
 }
 bool start(bool priv){
  instance=this;handlers();
  cef_settings_t cfg{};cfg.size=sizeof(cfg);cfg.command_line_args_disabled=1;
  cfg.root_cache_path=cs(profile);cachePath=profile+L"\\Default";if(!priv)cfg.cache_path=cs(cachePath);
  cfg.log_severity=LOGSEVERITY_ERROR;logFile=profile+L"\\errors.log";cfg.log_file=cs(logFile);
  Str locale=L"en-US";cfg.locale=cs(locale);
  started=cef_initialize(&args,&cfg,app,sandbox)!=0;return started;
 }
 void show(int i,RECT r){
  for(auto& [id,w]:windows){
   if(id==i)SetWindowPos(w,HWND_TOP,r.left,r.top,max(1L,r.right-r.left),max(1L,r.bottom-r.top),SWP_SHOWWINDOW|SWP_NOACTIVATE);
   else if(IsWindowVisible(w))ShowWindow(w,SW_HIDE);
  }
 }
 bool has(int id){return pages.contains(id);}
 void go(int i,const Str& url,RECT r){
  if(!ready||!web(url))return;
  auto u=cs(url);
  if(has(i)){auto b=pages[i];auto f=b->get_main_frame(b);if(f){f->load_url(f,&u);release(f);}return;}
  cef_window_info_t w{};w.size=sizeof(w);w.parent_window=owner;w.style=WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN;
  w.runtime_style=CEF_RUNTIME_STYLE_ALLOY;w.bounds={(int)r.left,(int)r.top,(int)(r.right-r.left),(int)(r.bottom-r.top)};
  cef_browser_settings_t s{};s.size=sizeof(s);
  auto b=cef_browser_host_create_browser_sync(&w,retain(client),&u,&s,nullptr,nullptr);
  if(!b){notice(FAILURE,i,L"Chromium could not open the page.",0);return;}
  pages[i]=b;auto h=b->get_host(b);windows[i]=h->get_window_handle(h);h->set_focus(h,1);release(h);
 }
 void action(int i,int code){
  if(!has(i))return;auto b=pages[i];
  if(code==1)b->go_back(b);if(code==2)b->go_forward(b);if(code==3)b->reload(b);if(code==4)b->stop_load(b);
  if(code==5){auto h=b->get_host(b);h->close_browser(h,0);release(h);}
 }
 void freeze(int i,bool on){
  if(!has(i))return;auto b=pages[i];auto h=b->get_host(b);
  string msg=string("{\"id\":21,\"method\":\"Page.setWebLifecycleState\",\"params\":{\"state\":\"")+(on?"frozen":"active")+"\"}}";
  h->send_dev_tools_message(h,msg.data(),msg.size());release(h);
 }
 void clear(){
  auto ctx=cef_request_context_get_global_context();if(ctx){ctx->clear_http_cache(ctx,nullptr);release(ctx);}
 }
 void end(){
  if(!started)return;
  cef_shutdown();release(client);release(display);release(life);release(keys);release(loading);release(downloads);release(perms);release(requests);release(app);release(proc);
 }
};
}
