U fieldColor() const override{
 static constexpr U focused[]={0xa73e50,0x784467,0xa64940,0x685058};
 return editing==FIND?focused[accent]:theme.field;
}
void draw()override{
 const U white=theme.fg,muted=theme.muted;bool slim=rail<100;
 g.fill(rect(0,0,W,H),theme.bg);
 g.fill(rect(0,0,rail-3,H),theme.rail);
 g.logo(12,12,26,theme.accent);
 if(!slim)g.text(priv?L"Private":L"Bloody",rect(41,5,rail-44,39),22,white,false,1);
 button(NEW,rect(9,62,rail-21,40),slim?L"":L"New tab",L"\xE710",true,false,L"New tab   Ctrl+T");
 if(rail>220)g.text(L"Ctrl T",rect(rail-63,62,48,40),12,muted,true);
 float row=dense?32:40;float cutoff=H-153;
 sideFull=(int)((sites.size()+tabs.size())*row+95);
 leftOff=blo_scroll(leftOff,0,sideFull,(int)(cutoff-112));
 float y=112.f-leftOff;
 auto visible=[&]{return y>=111&&y+row<=cutoff+1;};
 auto section=[&](Str name){if(y>=111&&y+35<=cutoff&&!slim)g.text(name,rect(21,y,rail-36,35),12,muted,false,3);y+=36;};
 g.clip(rect(0,111,rail,cutoff-111));
 section(L"Favorites");
 for(int i=0;i<sites.size();i++){
  auto&s=sites[i];if(visible())button(1000+i,rect(8,y,rail-20,row-3),slim?L"":s.title,siteIcon(s),false,false,s.title+L"   •   Right-click to organize");y+=row;
 }
 y+=10;section(L"Tabs    "+to_wstring(tabs.size()));
 for(auto&t:tabs){
  if(visible()){
   Str title=t.group.empty()?t.title:t.group+L"  /  "+t.title;
   Str ic=t.pin?L"\xE718":t.frozen?L"\xE708":t.url.empty()?L"\xE80F":!browser.has(t.id)?L"\xE823":L"\xE774";
   button(100000+t.id,rect(8,y,rail-20-(slim?0:29),row-3),slim?L"":title,ic,t.id==current&&!page,false,title);
   if(!slim)button(200000+t.id,rect(rail-40,y+2,29,row-7),L"",L"\xE711",false,true,L"Close tab");
  }y+=row;
 }
 g.pop();scrollBar(SIDESCROLL,rect(rail-7,112,4,cutoff-112),sideFull,leftOff);
 g.line(12,cutoff+4,rail-15,cutoff+4,0xffffff,.13f);
 auto nav=[&](int id,int n,Str name,Str ic){button(id,rect(8,cutoff+10+n*34,rail-20,32),slim?L"":name,ic,page==id,false,name);};
 nav(BOOKMARKS,0,L"Bookmarks",L"\xE734");nav(HISTORY,1,L"History",L"\xE81C");nav(DOWNLOADS,2,L"Downloads",L"\xE896");nav(CONFIG,3,L"Settings",L"\xE713");
 auto icon=[&](int id,float x,Str ic,Str tip){button(id,rect(x,10,36,39),L"",ic,false,true,tip);};
 icon(TOGGLE,rail,L"\xE700",L"Toggle sidebar   Ctrl+B");
 icon(BACK,rail+39,L"\xE72B",L"Back");icon(NEXT,rail+77,L"\xE72A",L"Forward");
 icon(RELOAD,rail+115,active().bits&1?L"\xE711":L"\xE72C",active().bits&1?L"Stop":L"Reload");
 address=rect(rail+159,10,W-rail-258,39);
 g.fill(address,theme.field,12);g.edge(address,white,12,.14f);
 g.text(L"\xE774",rect(address.left,10,39,39),15,white,true,2);
 if(editing!=URL)g.text(active().url.empty()?L"Search or enter address":active().url,rect(address.left+39,10,width(address)-80,39),14,active().url.empty()?muted:white);
 bind(URL,address,L"Address   Ctrl+L");icon(STAR,address.right-38,bookmarked()?L"\xE735":L"\xE734",L"Bookmark   Ctrl+D");
 icon(EXTENSIONS,W-91,L"\xEA86",L"Extensions");icon(PERF,W-49,L"\xE945",L"Performance");
 if(active().bits&1)g.fill(rect(address.left,50,width(address),2),theme.accent);
 if(page)sheet();else if(active().url.empty())home();else if(!browser.has(current)){
  g.text(L"Opening Chromium…",view,18,white,true);
 }
 if(GetTickCount64()<until){
  float w=min(width(address),440.f);Box b=rect(address.left,9,w,41);
  g.fill(b,0x492037,11);g.text(toast,b,13,white,true);
 }
}
Str siteIcon(const Site& s){
 if(s.url==L"https://github.com/")return L"\xE943";
 if(s.url==L"https://www.youtube.com/")return L"\xE768";
 if(s.url==L"https://mail.google.com/")return L"\xE715";
 return s.pin?L"\xE718":L"\xE734";
}
bool bookmarked(){for(auto&s:sites)if(s.url==active().url)return true;return false;}
void home(){
 float cx=(view.left+view.right)/2,cy=view.top+height(view)*.38f;
 float sz=clamp(width(view)*.057f,46.f,85.f);
 auto now=GetTickCount64();float a=!animate||!fade?1.f:blo_tween(U(min<ULONGLONG>(now-fade,600)),600)/1000.f;
 g.fill(view,0x361323);g.image(view,(brightness/100.f)*(.60f+.40f*a));
 if(accent)g.fill(view,theme.accent,0,.13f);
 g.edge(view,0xffffff,1,.13f);
 if(clockOn){
  SYSTEMTIME st{};GetLocalTime(&st);wchar_t time[40],date[96];GetTimeFormatEx(nullptr,TIME_NOSECONDS,&st,L"HH':'mm",time,40);
  GetDateFormatEx(nullptr,0,&st,L"dddd, MMM d",date,96,nullptr);
  g.text(time,rect(view.right-130,view.top+19,112,34),26,theme.fg,true);
  g.text(date,rect(view.right-170,view.top+53,153,23),13,0xe6c6d0,true);
 }
 g.logo(cx-2.01f*sz,cy-.48f*sz-18*(1-a),sz*.93f,theme.accent);
 g.text(L"Bloody",rect(cx-1.15f*sz,cy-sz*.72f,sz*3.9f,sz*1.42f),sz,theme.fg,false,1);
 float w=(float)blo_center((U)width(view),570,32);
 query=rect(cx-w/2,cy+sz*.5f+29,w,56);
 if(editing==FIND)g.fill(query,fieldColor(),18);
 else g.fill(query,0xfff2fb,18,.15f);
 g.edge(query,0xffffff,18,editing==FIND?.72f:.36f);
 g.text(L"\xE721",rect(query.left+5,query.top,44,56),17,theme.fg,true,2);
 if(editing!=FIND)g.text(L"Search "+engines[search]+L" or enter a URL",rect(query.left+50,query.top,w-110,56),16,theme.fg);
 bind(FIND,query,L"Search");g.fill(rect(query.right-47,query.top+9,38,38),0xffffff,10,.12f);button(GO,rect(query.right-47,query.top+9,38,38),L"",L"\xE72A",false,true,L"Go");
 if(quick){
  int n=min(4,(int)sites.size());float stride=min(121.f,(w-38)/max(1,n));float x=cx-(stride*n+38)/2;
  for(int i=0;i<n;i++){auto b=rect(x,query.bottom+19,stride-10,39);g.fill(b,0x210513,11,.51f);g.edge(b,0xffffff,11,.20f);
    button(2000+i,b,sites[i].title,siteIcon(sites[i]));x+=stride;}
  button(PLUS,rect(x,query.bottom+19,38,39),L"",L"\xE710",false,true,L"Add shortcut");
 }
 button(CUSTOM,rect(view.right-148,view.bottom-58,130,39),L"Customize",L"\xE70F",true);
}
void sheet(){
 g.fill(view,theme.panel,15);g.edge(view,0xffffff,15,.09f);
 float w=min(700.f,width(view)-54),x=(view.left+view.right-w)/2;
 Str title=page==HISTORY?L"History":page==DOWNLOADS?L"Downloads":page==BOOKMARKS?L"Bookmarks":page==EXTENSIONS?L"Extensions":page==PERF?L"Performance":L"Customize";
 g.text(title,rect(x,view.top+15,w-52,58),32,theme.fg,false,1);
 button(CLOSEPAGE,rect(x+w-41,view.top+24,41,39),L"",L"\xE711",false,true,L"Back to tab");
 float top=view.top+88,bottom=view.bottom-18,y=top-offset;g.clip(rect(x,top,w,bottom-top));
 auto ok=[&](float h){return y>=top&&y+h<=bottom;};
 auto note=[&](Str s){if(ok(34))g.text(s,rect(x,y,w,34),14,theme.muted);y+=36;};
 auto head=[&](Str s){if(ok(40))g.text(s,rect(x,y,w,40),17,theme.fg,false,3);y+=43;};
 auto action=[&](int id,Str s,Str ic){if(ok(40))button(id,rect(x,y,w,40),s,ic,true);y+=48;};
 auto sw=[&](int id,Str label,bool on){if(ok(38))toggle(id,rect(x,y,w,38),label,on);y+=44;};
 if(page==CONFIG){
  head(L"Search engine");if(ok(40))for(int i=0;i<4;i++)button(400+i,rect(x+i*w/4,y,w/4-5,39),engines[i],L"",i==search,true);y+=48;
  head(L"Accent");if(ok(40))for(int i=0;i<4;i++){auto b=rect(x+i*59,y,49,35);g.fill(b,colors[i],11);if(i==accent)g.edge(b,0xffffff,11);bind(410+i,b,L"Accent color");}y+=46;
  head(L"Wallpaper");action(CHOOSE,L"Choose an image…",L"\xEB9F");action(DEFAULTBG,L"Restore Blood mountains",L"\xE72C");
  note(L"Wallpaper brightness");if(ok(35)){levelBox=rect(x+10,y,w-20,34);slider(SLIDER,levelBox,(brightness-20)/80.f,L"Brightness");}y+=47;
  sw(QUICK,L"Show shortcuts",quick);sw(CLOCK,L"Clock and date",clockOn);sw(ANIM,L"Opening animation",animate);sw(DENSITY,L"Compact rows",dense);
  sw(POINTER,L"Hand cursor on buttons",hand);sw(LAYOUT,L"Collapse sidebar",compact);
  if(!priv){sw(RESTORE,L"Restore tabs on launch",restore);action(PRIVATE,L"Open private window",L"\xE72E");}
  action(PERF,L"Performance",L"\xE945");action(EXTENSIONS,L"Extensions",L"\xEA86");
 }else if(page==PERF){
  head(g.accelerated?L"Direct2D   /   Hardware":L"Direct2D   /   Software fallback");
  note(meters.memory);if(!meters.adapter.empty())note(meters.adapter);
  MEMORYSTATUSEX m{sizeof(m)};GlobalMemoryStatusEx(&m);
  note(to_wstring(m.dwMemoryLoad)+L"% system memory used    •    "+to_wstring(browser.pages.size())+L" web views");
  head(L"Background tabs");vector<Str> modes={L"Always live",L"Balanced",L"Game"};
  if(ok(40))for(int i=0;i<3;i++)button(430+i,rect(x+i*w/3,y,w/3-5,40),modes[i],L"",i==mode,true);y+=50;
  note(L"Right-click a tab to allow sleep. Pinned tabs stay awake.");
  note(L"Game requests sleep after 4 seconds on eligible tabs.");
  note(L"Leave calls, music, games and work in progress awake.");
  if(browser.ready)action(WIPE,L"Clear Chromium HTTP cache",L"\xE74D");
 }else if(page==EXTENSIONS){
  head(L"Unpacked extensions");
  if(!priv){
   action(EXTADD,L"Select manifest.json…",L"\xE710");
   note(L"Select a registration to manage it. Restart after changes.");
   for(int i=0;i<extensions.size();i++){
    auto& [dir,on]=extensions[i];
    if(ok(40))button(500+i,rect(x,y,w,40),fs::path(dir).filename().wstring()+(validExtension(dir)?(on?L"   •   Enabled":L"   •   Disabled"):L"   •   Missing"),L"\xEA86",false,false,dir);
    y+=44;
   }
  }else note(L"Folder registrations are disabled in private windows.");
  head(L"Extension stores");note(L"Direct store installation is unavailable.");
  note(L"Store links open for browsing only.");
  action(460,L"Browse Chrome Web Store",L"\xE8A7");action(461,L"Browse Edge Add-ons",L"\xE8A7");
 }else if(page==DOWNLOADS){
  action(OPENFOLDER,L"Open Downloads folder",L"\xE896");if(downloads.empty())note(L"No downloads this session.");
  for(auto& [k,v]:downloads)note(v);
 }else{
  bool marks=page==BOOKMARKS;auto& v=marks?sites:history;
  if(marks){action(NEWLINK,L"Add website",L"\xE710");note(L"Right-click a row to rename, pin, group, move or remove.");}
  else if(!history.empty())action(CLEARH,L"Clear history",L"\xE74D");
  if(v.empty())note(priv?L"Private browsing history is off.":L"No entries yet.");
  for(int i=0;i<v.size();i++){
   if(ok(42))button((marks?1000:3000)+i,rect(x,y,w,42),v[i].group.empty()?v[i].title:v[i].group+L"   /   "+v[i].title,siteIcon(v[i]),false,false,v[i].url);
   y+=44;
  }
 }
 g.pop();full=int(y+offset-top)+32;scrollBar(SCROLL,rect(view.right-12,top,5,bottom-top),full,offset);
}
