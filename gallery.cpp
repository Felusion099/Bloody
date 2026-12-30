#include "blo.hpp"
using namespace blo;
struct Gallery:Window{
 bool light=false;float level=.62;Str label=L"Reusable native controls";
 void draw()override{
  g.fill(rect(0,0,W,H),light?0x594653:theme.bg);
  float x=(W-510)/2,y=(H-336)/2;
  g.fill(rect(x,y,510,336),theme.panel,22);g.logo(x+30,y+28,39,theme.accent);
  g.text(L"BLO   /   Component gallery",rect(x+78,y+23,410,48),22,theme.fg,false,3);
  button(1,rect(x+30,y+95,450,44),label,L"\xE70F",true);
  toggle(2,rect(x+30,y+154,450,44),L"Lighten background",light);
  slider(3,rect(x+30,y+211,450,32),level,L"Intensity");
  button(4,rect(x+30,y+267,450,40),L"Native menu",L"\xE700");
  g.fill(rect(x+30,y+252,450,2),theme.accent,0,level);
 }
 void submit(int,const Str& s)override{label=s;redraw();}
 void click(int i)override{
  if(i==1)begin(1,rect((W-510)/2+42,(H-336)/2+106,425,24),label,L"Label");
  if(i==2)light=!light;if(i==3)level=std::clamp((mx-(W-510)/2-30)/450,0.f,1.f);
  if(i==4){auto k=menu({L"Blood",L"Iris",L"Ocean"});if(k)theme.accent=k==1?0xff3453:k==2?0xb788ff:0x459fff;}
  redraw();
 }
};
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){
 SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);CoInitialize(nullptr);
 Gallery a;a.open(L"BLO Gallery");ShowWindow(a.win,SW_SHOW);
 MSG m;while(!a.done&&GetMessage(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}return 0;
}
