#pragma once
#include <filesystem>
#include <fstream>
#include <commdlg.h>
#include <shlobj.h>
#include <shellapi.h>
#include <sstream>
#include "profile.hpp"
#include "metrics.hpp"
#pragma comment(lib,"comdlg32")
using namespace blo;
using namespace std;
namespace fs=std::filesystem;
struct Site{Str title,url,group;bool pin=false;};
struct Tab:Site{
 int id=0,bits=0;bool frozen=false,eligible=false;ULONGLONG last=0;
};
static Str clean(Str s){
 for(auto&c:s)if(c<32||c==0x7f||(c>=0x202a&&c<=0x202e)||(c>=0x2066&&c<=0x2069))c=L' ';
 return s;
}
static Str encode(const Str& s){
 int n=WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),nullptr,0,nullptr,nullptr);
 string u(n,' ');WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),u.data(),n,nullptr,nullptr);
 Str out;for(unsigned char c:u)if(isalnum(c)||c=='-'||c=='.'||c=='_')out+=c;else{wchar_t b[4];swprintf_s(b,L"%%%02X",c);out+=b;}return out;
}
struct Desktop:Window{
 chromium::Engine browser;
 Measures meters;
 bool launchEngine=false,priv=false,compact=false,dense=false,animate=true,clockOn=true,quick=true,restore=true,closing=false;
 int page=0,current=0,seq=0,accent=0,search=0,mode=1,leftOff=0,offset=0,full=0,sideFull=0,target=0,fieldOwner=0;
 int brightness=100,groupEdit=0;float rail=0;
 Box address{},query{},custom{},levelBox{},view{};
 Str data,wall,toast,queuedUrl;ULONGLONG started=GetTickCount64(),fade=0,until=0;
 vector<Tab> tabs;vector<Site> sites={{L"GitHub",L"https://github.com/"},{L"YouTube",L"https://www.youtube.com/"},{L"Gmail",L"https://mail.google.com/"}},history;
 map<int,Str> downloads;
 vector<pair<Str,bool>> extensions;
 bool validExtension(const Str& path){
  error_code ec;
  return path.size()>3&&path[1]==L':'&&path.find(L',')==Str::npos&&fs::is_regular_file(fs::path(path)/L"manifest.json",ec);
 }
 void syncExtensions(){
  if(priv)return;
  if(browser.started){notify(L"Restart Bloody to apply changes");return;}
  browser.extensions.clear();
  for(auto& [dir,on]:extensions)if(on&&validExtension(dir)){
   if(!browser.extensions.empty())browser.extensions+=L",";
   browser.extensions+=dir;
  }
 }
 void addExtension(Str path){
  if(priv)return;
  if(!validExtension(path)){notify(L"Select a local folder containing manifest.json");return;}
  for(auto& [p,on]:extensions)if(!_wcsicmp(p.c_str(),path.c_str())){notify(L"Folder already registered");return;}
  if(extensions.size()>=40)return;
  extensions.emplace_back(path,true);syncExtensions();persist();redraw();
 }
 vector<Str> engines={L"DuckDuckGo",L"Google",L"Bing",L"Brave"};
 vector<Str> urls={L"https://duckduckgo.com/?q=",L"https://www.google.com/search?q=",L"https://www.bing.com/search?q=",L"https://search.brave.com/search?q="};
 vector<U> colors={0xff3658,0xc38eff,0xff9666,0x58d5cb};
 enum{TOGGLE=1,NEW,BACK,NEXT,RELOAD,URL,STAR,CONFIG,FIND,GO,CUSTOM,HISTORY,DOWNLOADS,EXTENSIONS,BOOKMARKS,CLOSEPAGE,PLUS,SCROLL,SIDESCROLL,PRIVATE,PERF,WIPE,NEWLINK,ADDURL,LAYOUT,ANIM,CLOCK,QUICK,POINTER,CHOOSE,DEFAULTBG,DENSITY,SLIDER,RESTORE,CLEARH,OPENFOLDER,GROUPEDIT,NAMEEDIT,EXTFOLDER,EXTADD};
 Tab* findTab(int id){for(auto&t:tabs)if(t.id==id)return &t;return nullptr;}
 Tab& active(){return *findTab(current);}
 void notify(Str s){toast=s;until=GetTickCount64()+3000;SetTimer(win,4,3050,nullptr);redraw();}
 void save(){
  if(priv||tabs.empty())return;
  Str file=data+L"\\session.bin";ostringstream o(ios::binary);
  auto word=[&](int n){o.write((char*)&n,4);};
  auto text=[&](Str s){word((int)s.size());o.write((char*)s.data(),s.size()*2);};
  word(408);for(int n:{int(compact),int(dense),int(animate),int(clockOn),int(quick),int(hand),int(restore),search,accent,brightness,mode})word(n);
  text(wall);
  auto row=[&](const Site&s){text(s.title);text(s.url);text(s.group);word(s.pin);};
  word((int)sites.size());for(auto&s:sites)row(s);
  word((int)history.size());for(auto&s:history)row(s);
  word(restore?(int)tabs.size():0);if(restore)for(auto&t:tabs)row(t);
  word((int)extensions.size());for(auto& [path,on]:extensions){text(path);word(on);}
  if(!profile::protect(file,o.str()))notify(L"Could not save the local profile");
 }
 void persist(){if(!priv&&!closing)SetTimer(win,5,400,nullptr);}
 void read(){
  if(priv)return;
  auto saved=profile::unprotect(data+L"\\session.bin");if(saved.empty())return;istringstream in(saved,ios::binary);
  in.exceptions(ios::badbit|ios::failbit);
  auto word=[&](int cap=1){int n;in.read((char*)&n,4);if(n<0||n>cap)throw 1;return n;};
  auto text=[&](){Str s(word(65536),0);in.read((char*)s.data(),s.size()*2);return clean(s);};
  auto row=[&](){Site s{text(),text(),text(),bool(word())};if(!s.url.empty()&&!chromium::web(s.url))throw 1;return s;};
  try{
   if(word(408)!=408)return;
   compact=word();dense=word();animate=word();clockOn=word();quick=word();hand=word();restore=word();search=word(3);accent=word(3);brightness=word(100);mode=word(2);
   wall=text();int n=word(500);sites.clear();while(n--)sites.push_back(row());
   n=word(300);while(n--)history.push_back(row());
   n=word(500);while(n--){Tab t;static_cast<Site&>(t)=row();if(t.url.empty())continue;t.id=++seq;tabs.push_back(t);}
   n=word(40);while(n--){Str path=text();bool on=word();extensions.emplace_back(path,on);}
  }catch(...){tabs.clear();history.clear();wall.clear();extensions.clear();}
 }
 void place(){
  rail=(float)blo_rail((U)W,compact,dense);
  view=rect(rail+4,60,max(1.f,W-rail-15),max(1.f,H-71));
  if(current)browser.show(page?0:current,pixels(view));
 }
 void resized()override{place();}
 void launch(){
  priv=wcsstr(GetCommandLine(),L"--private")!=nullptr;
  wchar_t path[MAX_PATH];SHGetFolderPath(nullptr,CSIDL_LOCAL_APPDATA,nullptr,0,path);
  data=Str(path)+L"\\Bloody\\BLO";fs::create_directories(data);
  browser.profile=data+(priv?L"\\Private-"+to_wstring(GetCurrentProcessId()):L"\\Profile");
  browser.notice=[this](auto n,int i,Str s,int k){notice(n,i,move(s),k);};
  read();syncExtensions();theme.accent=colors[accent];
  Tab t;t.title=L"New tab";t.id=current=++seq;tabs.push_back(t);
  open(priv?L"Bloody   •   Private":L"Bloody");browser.owner=win;
  place();ShowWindow(win,SW_SHOWMAXIMIZED);UpdateWindow(win);
  load(wall.empty()?directory()+L"assets\\sky.jpg":wall);
  SetTimer(win,1,30000,nullptr);SetTimer(win,2,3000,nullptr);
  testStart();
 }
 void notice(chromium::Notice n,int i,Str s,int k){
  #ifdef BLO_TEST
  sampleNotice(n,s,k);
  #endif
  if(closing)return;
  auto t=findTab(i);if(!t)return;
  switch(n){
   case chromium::CLOSED:erase(i);return;
   case chromium::FAILURE:t->bits=0;notify(s);return;
   case chromium::KEY:break;
   case chromium::ADDRESS:t->url=clean(s);t->eligible=false;persist();break;
   case chromium::TITLE:t->title=clean(s.substr(0,200));persist();break;
   case chromium::LOAD:
    if((t->bits&1)&&!(k&1)&&!priv&&!t->url.empty()){
     if(history.empty()||history.front().url!=t->url)history.insert(history.begin(),*t);
     if(history.size()>300)history.pop_back();persist();
    }
    t->bits=k;break;
   case chromium::POPUP:queuedUrl=s;PostMessage(win,WM_APP+4,0,0);return;
   case chromium::DOWNLOAD:downloads[k]=clean(s);if(page==DOWNLOADS)redraw();return;
  }
  damage(rect(0,0,rail,H));if(i==current)damage(rect(rail,0,W-rail,60));
 }
 void newTab(){
  if(tabs.size()>=500){notify(L"Tab limit reached");return;}
  Tab t;t.id=++seq;t.title=L"New tab";tabs.push_back(t);leftOff=INT_MAX/2;select(t.id);
 }
 void select(int id){
  auto t=findTab(id);if(!t)return;
  if(auto old=findTab(current))old->last=GetTickCount64();
  stopEdit();page=0;current=id;offset=0;focus=0;
  if(t->frozen){browser.freeze(id,false);t->frozen=false;}
  place();if(!t->url.empty()&&!browser.has(id))navigate(t->url);
  redraw();persist();
 }
 void erase(int id){
  for(size_t j=0;j<tabs.size();j++)if(tabs[j].id==id){
   tabs.erase(tabs.begin()+j);if(tabs.empty())newTab();
   else if(id==current)select(tabs[min(j,tabs.size()-1)].id);
   persist();redraw();return;
  }
 }
 void closeTab(int id){
  auto t=findTab(id);if(!t)return;
  if(t->frozen)browser.freeze(id,false);
  if(browser.has(id))browser.action(id,5);else erase(id);
 }
 void navigate(Str url){
  if(!chromium::web(url))return;
  stopEdit();page=0;auto&t=active();t.url=url;t.title=clean(url.substr(0,120));t.bits=1;
  place();persist();redraw();
  if(!browser.started){launchEngine=true;return;}
  if(browser.ready)browser.go(current,url,pixels(view));
 }
 void go(Str s){
  if(s.size()>16000||s.empty())return;
  if(!chromium::web(s)){
   if(s.find(L' ')==Str::npos&&s.find(L"://")==Str::npos&&(s.find(L'.')!=Str::npos||s.starts_with(L"localhost")))s=(s.starts_with(L"localhost")?L"http://":L"https://")+s;
   else s=urls[search]+encode(s);
  }
  for(auto&t:tabs)if(t.url==s&&t.id!=current){select(t.id);notify(L"Switched to the open tab");return;}
  navigate(s);
 }
 void panel(int p){stopEdit();page=p;offset=0;focus=0;place();
  if(p==PERF){meters.sample();SetTimer(win,6,3000,nullptr);}else KillTimer(win,6);
  redraw();}
 void timer(int id){
  if(id==6){if(page==PERF){meters.sample();damage(view);}else KillTimer(win,6);return;}
  if(id==1){if(!page&&clockOn&&active().url.empty())damage(rect(W-245,60,240,102));return;}
  if(id==2){
   MEMORYSTATUSEX m{sizeof(m)};GlobalMemoryStatusEx(&m);
   for(auto&t:tabs)if(t.id!=current&&t.eligible&&!t.frozen&&!t.pin&&!(t.bits&1)&&browser.has(t.id)&&
    blo_sleep(mode,m.dwMemoryLoad,U((GetTickCount64()-t.last)/1000),0)){
     browser.freeze(t.id,true);t.frozen=true;damage(rect(0,0,rail,H));
   }
   SetTimer(win,2,blo_cadence((U)browser.pages.size(),mode),nullptr);return;
  }
  if(id==3){
   if(GetTickCount64()-fade>600)KillTimer(win,3);
   if(!page&&active().url.empty())damage(view);return;
  }
  if(id==4){KillTimer(win,4);redraw();}if(id==5){KillTimer(win,5);save();}
 }
 bool event(UINT msg,WPARAM w,LPARAM l)override{
  if(msg==WM_LBUTTONUP&&pressed>=100000&&pressed<200000){
   int over=hit(GET_X_LPARAM(l)/g.scale,GET_Y_LPARAM(l)/g.scale);
   if(over>=100000&&over<200000&&over!=pressed){
    Tab* a=findTab(pressed-100000);Tab* b=findTab(over-100000);
    if(a&&b&&a->pin==b->pin){
     if(a<b)rotate(a,a+1,b+1);else rotate(b,a,a+1);
     persist();redraw();
    }
    pressed=0;ReleaseCapture();return true;
   }
  }
  if(msg==WM_LBUTTONDOWN&&editing==FIND&&hit(GET_X_LPARAM(l)/g.scale,GET_Y_LPARAM(l)/g.scale)==GO)fieldOwner=-1;
  if(msg==WM_APP+7){auto it=browser.windows.find((int)w);if(it!=browser.windows.end())DestroyWindow(it->second);return true;}
  if(msg==WM_APP+3){if(!active().url.empty())browser.go(current,active().url,pixels(view));place();return true;}
  if(msg==WM_APP+4){newTab();go(queuedUrl);return true;}
  if(msg==WM_APP+5){shortcut((UINT)w,true,false);return true;}
  if(msg==WM_APP+60&&animate){fade=GetTickCount64();SetTimer(win,3,10,nullptr);}
  if(msg==WM_XBUTTONUP){click(GET_XBUTTON_WPARAM(w)==XBUTTON1?BACK:NEXT);return true;}
  if(msg==WM_TIMER){if(w>=90)testTick();else timer((int)w);return true;}
  if(msg==WM_MOUSEWHEEL){
   int d=-GET_WHEEL_DELTA_WPARAM(w)/WHEEL_DELTA*75;
   if(mx<rail)leftOff=blo_scroll(leftOff,d,sideFull,int(H-265));else offset=blo_scroll(offset,d,full,int(H-177));
   redraw();return true;
  }
  if(msg==WM_MOUSEMOVE&&(pressed==SCROLL||pressed==SIDESCROLL)){my=GET_Y_LPARAM(l)/g.scale;click(pressed);}
  if(msg==WM_MOUSEMOVE&&pressed==SLIDER){mx=GET_X_LPARAM(l)/g.scale;click(SLIDER);}
  if(msg==WM_MBUTTONUP){int id=hit(mx,my);if(id>=100000&&id<200000)closeTab(id-100000);return true;}
  return false;
 }
 bool quit()override{
  if(closing)return false;
  save();closing=true;
  if(!browser.started)return true;
  browser.closing=true;ShowWindow(win,SW_HIDE);
  if(browser.pages.empty())cef_quit_message_loop();
  else{auto copy=browser.pages;for(auto [i,b]:copy){if(auto t=findTab(i);t&&t->frozen)browser.freeze(i,false);auto h=b->get_host(b);h->close_browser(h,1);chromium::release(h);}}
  return false;
 }
 #include "design.inl"
 #include "commands.inl"
 #ifdef BLO_TEST
 #include "test.inl"
 #else
 void testStart(){}void testTick(){}
 #endif
};
