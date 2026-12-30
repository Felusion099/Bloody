#pragma once
#include "engine.hpp"
#include <dwmapi.h>
#pragma comment(lib,"dwmapi")
namespace blo {
struct Theme {U bg=0x160e15,rail=0x24121d,panel=0x261822,field=0x2c202a,fg=0xfff4f7,muted=0xc4adba,accent=0xff3453;};
struct Widget{int id;Box bounds;Str title;};
struct Window{
 HWND win{},edit{},tip{};HFONT font{};Engine g;Theme theme;
 virtual U fieldColor() const {return theme.field;}
 float W=0,H=0,mx=0,my=0;int hover=0,pressed=0,focus=0,editing=0;bool hand=true,tracking=false;
 vector<Widget> items;vector<int> bounds;Str tipText;Box editBounds{};Str wallpaper;thread loader;unique_ptr<Image> loaded;bool done=false;
 virtual void draw()=0;
 virtual void click(int){}
 virtual void context(int){}
 virtual void submit(int,const Str&){}
 virtual void resized(){}
 virtual bool event(UINT,WPARAM,LPARAM){return false;}
 virtual bool shortcut(UINT,bool,bool){return false;}
 virtual bool quit(){return true;}
 virtual ~Window(){if(loader.joinable())loader.join();if(font)DeleteObject(font);}
 int px(float v){return (int)round(v*g.scale);}
 RECT pixels(Box b){return {px(b.left),px(b.top),px(b.right),px(b.bottom)};}
 void redraw(){InvalidateRect(win,nullptr,FALSE);}
 void damage(Box b){auto r=pixels(b);InflateRect(&r,2,2);InvalidateRect(win,&r,FALSE);}
 void invalidate(int id){for(auto&i:items)if(i.id==id)damage(i.bounds);}
 void bind(int id,Box b,Str help){
  items.push_back({id,b,move(help)});bounds.insert(bounds.end(),{int(b.left),int(b.top),int(b.right),int(b.bottom)});
  if(focus==id)g.edge(b,theme.accent,7);
 }
 int hit(float x,float y){auto n=blo_hit(bounds.data(),bounds.size(),int(x),int(y));return n?items[n-1].id:0;}
 void button(int id,Box b,const Str& title,const Str& icon=L"",bool current=false,bool center=false,const Str& help=L""){
  if(current||hover==id||pressed==id){g.fill(b,current?theme.accent:0xffffff,9,current?.2f:pressed==id?.16f:.09f);if(current)g.edge(b,theme.accent,9,.38f);}
  float x=b.left;
  if(!icon.empty()){float iw=title.empty()?width(b):38;g.text(icon,rect(x,b.top,iw,height(b)),15,current?theme.accent:theme.fg,true,2);x+=iw;}
  if(!title.empty())g.text(title,rect(x+(!center&&icon.empty()?12:0),b.top,b.right-x-(center?0:7),height(b)),14,theme.fg,center);
  bind(id,b,help.empty()?title:help);
 }
 void toggle(int id,Box b,Str label,bool on){
  g.text(label,b,15,theme.fg);auto t=rect(b.right-44,b.top+height(b)/2-11,44,22);
  g.fill(t,on?theme.accent:0x644757,11);g.fill(rect(t.left+(on?25:3),t.top+3,16,16),0xffffff,8);
  bind(id,b,label);
 }
 void slider(int id,Box b,float fraction,Str name){
  float v=b.left+width(b)*clamp(fraction,0.f,1.f),y=(b.top+b.bottom)/2;
  g.fill(rect(b.left,y-2,width(b),4),0x5e3949,2);g.fill(rect(b.left,y-2,v-b.left,4),theme.accent,2);g.fill(rect(v-7,y-7,14,14),0xffffff,7);bind(id,b,name);
 }
 void scrollBar(int id,Box b,int full,int off){
  if(full<=height(b))return;float k=height(b)/full;
  g.fill(rect(b.left,b.top+k*off,width(b),max(15.f,k*height(b))),theme.muted,3,.65f);bind(id,b,L"Scroll");
 }
 int menu(const vector<Str>& choices){
  HMENU m=CreatePopupMenu();int k=0;for(auto&s:choices){++k;AppendMenuW(m,s.empty()?MF_SEPARATOR:MF_STRING,k,s.c_str());}
  POINT p;GetCursorPos(&p);int a=TrackPopupMenu(m,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,win,nullptr);DestroyMenu(m);return a;
 }
 void load(const Str& path){
  if(loader.joinable())loader.join();wallpaper=path;
  loader=thread([this,path]{CoInitializeEx(nullptr,COINIT_MULTITHREADED);
   try{loaded=make_unique<Image>(decode(path));}catch(...){loaded.reset();}
   CoUninitialize();PostMessage(win,WM_APP+60,0,0);});
 }
 void stopEdit(){
  if(!editing)return;editing=0;ShowWindow(edit,SW_HIDE);redraw();
 }
 Str value(){Str s(GetWindowTextLengthW(edit)+1,0);s.resize(GetWindowTextW(edit,s.data(),int(s.size())));return s;}
 void begin(int id,Box b,const Str& s,Str name){
  editing=id;editBounds=b;auto r=pixels(b);SetWindowTextW(edit,s.c_str());
  SetWindowPos(edit,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_SHOWWINDOW);
  SetFocus(edit);SendMessage(edit,EM_SETSEL,0,-1);redraw();
 }
 void changeSize(){
  if(IsIconic(win))return;
  g.resize();RECT r;GetClientRect(win,&r);W=r.right/g.scale;H=r.bottom/g.scale;
  stopEdit();resized();redraw();
 }
 static LRESULT CALLBACK field(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR data){
  auto a=(Window*)data;
  if(m==WM_KEYDOWN&&(w==VK_RETURN||w==VK_ESCAPE)){
   int i=a->editing;auto v=a->value();a->stopEdit();SetFocus(a->win);if(w==VK_RETURN)a->submit(i,v);return 0;
  }
  if(m==WM_CHAR&&(w==VK_RETURN||w==VK_ESCAPE))return 0;
  if(m==WM_KEYDOWN&&(GetKeyState(VK_CONTROL)<0)){
    if(w=='A'){SendMessage(h,EM_SETSEL,0,-1);return 0;}
    if(a->shortcut((UINT)w,true,GetKeyState(VK_SHIFT)<0))return 0;
  }
  if(m==WM_KILLFOCUS)a->stopEdit();
  return DefSubclassProc(h,m,w,l);
 }
 void fontSize(){
  auto old=font;font=CreateFontW(-px(16),0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
  SendMessage(edit,WM_SETFONT,(WPARAM)font,TRUE);if(old)DeleteObject(old);
 }
 void open(Str name){
  auto h=GetModuleHandle(nullptr);WNDCLASSW c{};c.lpfnWndProc=dispatch;c.hInstance=h;c.lpszClassName=L"BLO.Native";
  c.hCursor=LoadCursor(nullptr,IDC_ARROW);c.hIcon=(HICON)LoadImageW(nullptr,(directory()+L"assets\\bloody.ico").c_str(),IMAGE_ICON,32,32,LR_LOADFROMFILE);
  RegisterClass(&c);win=CreateWindowW(c.lpszClassName,name.c_str(),WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,1250,820,nullptr,nullptr,h,this);
  if(!win)throw E_FAIL;
  for(int n:{ICON_SMALL,ICON_BIG}){
   int size=GetSystemMetricsForDpi(n==ICON_SMALL?SM_CXSMICON:SM_CXICON,GetDpiForWindow(win));
   auto icon=LoadImageW(h,MAKEINTRESOURCEW(1),IMAGE_ICON,size,size,LR_SHARED);
   if(icon)SendMessage(win,WM_SETICON,n,(LPARAM)icon);
  }
  g.init(win);int dark=1;DwmSetWindowAttribute(win,20,&dark,4);DWORD tint=RGB(22,14,21);DwmSetWindowAttribute(win,35,&tint,4);
  edit=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|ES_AUTOHSCROLL,0,0,0,0,win,nullptr,h,nullptr);
  SetWindowSubclass(edit,field,1,(DWORD_PTR)this);fontSize();
  tip=CreateWindowEx(WS_EX_TOPMOST,TOOLTIPS_CLASS,nullptr,WS_POPUP|TTS_NOPREFIX|TTS_ALWAYSTIP,0,0,0,0,win,nullptr,h,nullptr);
  TOOLINFO t{sizeof(t)};t.uFlags=TTF_SUBCLASS|TTF_IDISHWND;t.hwnd=win;t.uId=(UINT_PTR)win;t.lpszText=LPSTR_TEXTCALLBACK;SendMessage(tip,TTM_ADDTOOL,0,(LPARAM)&t);
  changeSize();
 }
 static LRESULT CALLBACK dispatch(HWND h,UINT m,WPARAM w,LPARAM l){
  auto a=(Window*)GetWindowLongPtr(h,GWLP_USERDATA);
  if(m==WM_NCCREATE){a=(Window*)((CREATESTRUCT*)l)->lpCreateParams;a->win=h;SetWindowLongPtr(h,GWLP_USERDATA,(LONG_PTR)a);}
  if(!a||!a->g.hwnd)return DefWindowProc(h,m,w,l);
  try{return a->proc(m,w,l);}catch(...){OutputDebugString(L"BLO event failed\n");return 0;}
 }
 LRESULT proc(UINT m,WPARAM w,LPARAM l){
  if(event(m,w,l))return 0;
  switch(m){
   case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize={px(710),px(500)};return 0;
   case WM_CTLCOLOREDIT:{
    U c=fieldColor();COLORREF bg=RGB(c>>16,c>>8,c);
    SetTextColor((HDC)w,RGB(255,245,250));SetBkColor((HDC)w,bg);
    SetDCBrushColor((HDC)w,bg);return (LRESULT)GetStockObject(DC_BRUSH);
   }
   case WM_ERASEBKGND:return 1;
   case WM_DPICHANGED:{auto r=(RECT*)l;SetWindowPos(win,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER);changeSize();fontSize();return 0;}
   case WM_SIZE:changeSize();return 0;
   case WM_APP+60:if(loader.joinable())loader.join();if(loaded){g.upload(*loaded);loaded.reset();redraw();}else MessageBox(win,L"Choose a valid image up to 32 megapixels.",L"Wallpaper",MB_OK);return 0;
   case WM_PAINT:{
    PAINTSTRUCT ps;BeginPaint(win,&ps);auto r=ps.rcPaint;float k=g.scale;
    items.clear();bounds.clear();
    bool ok=g.frame(RectF(r.left/k,r.top/k,r.right/k,r.bottom/k),[&]{draw();});EndPaint(win,&ps);
    if(!ok){changeSize();if(!wallpaper.empty())load(wallpaper);}return 0;}
   case WM_NOTIFY:if(((NMHDR*)l)->code==TTN_GETDISPINFO){
    tipText.clear();for(auto&i:items)if(i.id==hover)tipText=i.title;((NMTTDISPINFO*)l)->lpszText=tipText.data();return 0;}break;
   case WM_MOUSEMOVE:{
    mx=GET_X_LPARAM(l)/g.scale;my=GET_Y_LPARAM(l)/g.scale;
    if(!tracking){TRACKMOUSEEVENT t{sizeof(t),TME_LEAVE,win,0};TrackMouseEvent(&t);tracking=true;}
    int id=hit(mx,my);if(id!=hover){invalidate(hover);hover=id;invalidate(hover);SendMessage(tip,TTM_POP,0,0);}
    SetCursor(LoadCursor(nullptr,hover&&hand?IDC_HAND:IDC_ARROW));return 0;}
   case WM_MOUSELEAVE:tracking=false;invalidate(hover);hover=0;return 0;
   case WM_LBUTTONDOWN:mx=GET_X_LPARAM(l)/g.scale;my=GET_Y_LPARAM(l)/g.scale;SetFocus(win);invalidate(focus);focus=0;pressed=hit(mx,my);SetCapture(win);invalidate(pressed);return 0;
   case WM_LBUTTONUP:{int id=pressed;pressed=0;ReleaseCapture();invalidate(id);mx=GET_X_LPARAM(l)/g.scale;my=GET_Y_LPARAM(l)/g.scale;if(id&&id==hit(mx,my))click(id);return 0;}
   case WM_CAPTURECHANGED:invalidate(pressed);pressed=0;return 0;
   case WM_RBUTTONUP:context(hit(GET_X_LPARAM(l)/g.scale,GET_Y_LPARAM(l)/g.scale));return 0;
   case WM_KEYDOWN:{
    bool shift=GetKeyState(VK_SHIFT)<0;if(shortcut((UINT)w,GetKeyState(VK_CONTROL)<0,shift))return 0;
    if(w==VK_TAB&&!items.empty()){
     int i=0,n=(int)items.size();while(i<n&&items[i].id!=focus)i++;invalidate(focus);
     focus=items[i==n?(shift?n-1:0):(i+n+(shift?-1:1))%n].id;invalidate(focus);return 0;
    }
    if((w==VK_RETURN||w==VK_SPACE)&&focus){click(focus);return 0;}break;}
   case WM_CLOSE:if(quit())DestroyWindow(win);return 0;
   case WM_DESTROY:done=true;return 0;
  }
  return DefWindowProc(win,m,w,l);
 }
};
}
