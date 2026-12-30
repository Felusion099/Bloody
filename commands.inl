void editBar(int id,const Str& s){
 auto b=address;begin(id,rect(b.left+38,b.top+7,width(b)-78,25),s,L"Address");
}
void submit(int id,const Str& raw)override{
 Str s=clean(raw);while(!s.empty()&&s.back()==' ')s.pop_back();while(!s.empty()&&s.front()==' ')s.erase(0,1);
 if(id==FIND||id==URL){go(s);return;}
 if(id==ADDURL){
  if(s.empty())return;if(!chromium::web(s))s=L"https://"+s;
  if(!chromium::web(s)||s.find(L' ')!=Str::npos||sites.size()>=500){notify(L"Enter a web address");return;}
  auto domain=s.substr(s.find(L"://")+3);domain=domain.substr(0,domain.find(L"/"));
  if(domain.empty())return;
  sites.insert(sites.begin(),{domain,s});offset=leftOff=0;
 }else if(id==NAMEEDIT||id==GROUPEDIT){
  Site* t=nullptr;
  if(fieldOwner>=100000)t=findTab(fieldOwner-100000);else if(fieldOwner>=1000&&fieldOwner-1000<sites.size())t=&sites[fieldOwner-1000];
  if(!t)return;
  if(id==NAMEEDIT&&!s.empty())t->title=s.substr(0,80);
  if(id==GROUPEDIT){
   t->group=s.substr(0,30);
   auto sortBy=[](auto&a,auto&b){return a.pin==b.pin?a.group<b.group:a.pin>b.pin;};
   if(fieldOwner>=100000)stable_sort(tabs.begin(),tabs.end(),sortBy);else stable_sort(sites.begin(),sites.end(),sortBy);
  }
 }
 persist();redraw();
}
void context(int id)override{
 if(id>=2000&&id<2500)id-=1000;
 if(id>=1000&&id<1500){
  size_t i=id-1000;if(i>=sites.size())return;
  auto s=sites[i];auto k=menu({L"Open in new tab",s.pin?L"Unpin":L"Pin to top",L"Move up",L"Move down",L"Rename…",L"Group…",L"Remove"});
  if(k==1){newTab();navigate(s.url);}
  if(k==2){sites[i].pin=!sites[i].pin;stable_partition(sites.begin(),sites.end(),[](auto&s){return s.pin;});}
  if(k==3&&i&&sites[i-1].pin==s.pin)swap(sites[i],sites[i-1]);
  if(k==4&&i+1<sites.size()&&sites[i+1].pin==s.pin)swap(sites[i],sites[i+1]);
  if(k==5||k==6){fieldOwner=id;editBar(k==5?NAMEEDIT:GROUPEDIT,k==5?s.title:s.group);}
  if(k==7)sites.erase(sites.begin()+i);
 }else if(id>=100000){
  if(id>=200000)id-=100000;
  auto t=findTab(id-100000);if(!t)return;
  int k=menu({t->pin?L"Unpin tab":L"Pin tab",L"Group…",L"Move up",L"Move down",t->eligible?L"Keep awake":L"Allow sleep (pauses audio and scripts)",L"Duplicate",L"Close tab"});
  auto index=t-tabs.data();int key=t->id;
  if(k==1){t->pin=!t->pin;if(t->pin&&t->frozen){browser.freeze(key,false);t->frozen=false;}stable_partition(tabs.begin(),tabs.end(),[](auto&t){return t.pin;});}
  if(k==2){fieldOwner=id;editBar(GROUPEDIT,t->group);}
  if(k==3&&index>0&&tabs[index-1].pin==t->pin)swap(tabs[index],tabs[index-1]);
  if(k==4&&index+1<tabs.size()&&tabs[index+1].pin==t->pin)swap(tabs[index],tabs[index+1]);
  if(k==5){t->eligible=!t->eligible;if(t->frozen){browser.freeze(key,false);t->frozen=false;}t->last=GetTickCount64();SetTimer(win,2,2500,nullptr);}
  if(k==6){Str url=t->url;newTab();if(!url.empty())navigate(url);}
  if(k==7)closeTab(key);
 }else{
  int k=menu({L"New tab",L"Add shortcut…",L"Customize",L"Performance",L"Private window"});
  if(k)click(vector<int>{0,NEW,NEWLINK,CONFIG,PERF,PRIVATE}[k]);
 }
 redraw();persist();
}
void click(int id)override{
 if(closing)return;
 if(id>=200000){closeTab(id-200000);return;}
 if(id>=100000){select(id-100000);return;}
 if(id>=3000&&id-3000<history.size()){go(history[id-3000].url);return;}
 if(id>=1000&&id<2500&&(id%1000)<sites.size()){go(sites[id%1000].url);return;}
 if(id>=500&&id<540&&id-500<extensions.size()){
   auto& ext=extensions[id-500];auto k=menu({ext.second?L"Disable":L"Enable",L"Show folder",L"Remove registration"});
   if(k==1){ext.second=!ext.second;syncExtensions();}
   if(k==2&&validExtension(ext.first))ShellExecute(win,L"open",ext.first.c_str(),nullptr,nullptr,SW_SHOW);
   if(k==3){extensions.erase(extensions.begin()+id-500);syncExtensions();}
  }
  if(id>=400&&id<404)search=id-400;
 if(id>=410&&id<414){accent=id-410;theme.accent=colors[accent];}
 if(id>=430&&id<433){
  mode=id-430;for(auto&t:tabs)if(!mode&&t.frozen){browser.freeze(t.id,false);t.frozen=false;}
  SetTimer(win,2,2000,nullptr);
 }
 switch(id){
  case TOGGLE:case LAYOUT:compact=!compact;place();break;
  case NEW:newTab();break;
  case URL:editBar(URL,active().url);break;
  case GO:if(fieldOwner==-1){fieldOwner=0;auto v=value();if(!v.empty()){go(v);break;}}[[fallthrough]];
  case FIND:begin(FIND,rect(query.left+48,query.top+15,width(query)-98,27),L"",L"Search");break;
  case NEWLINK:case PLUS:editBar(ADDURL,L"https://");break;
  case BACK:if(page)panel(0);else browser.action(current,1);break;
  case NEXT:browser.action(current,2);break;
  case RELOAD:if(page)panel(0);else if(browser.has(current))browser.action(current,active().bits&1?4:3);else if(!active().url.empty())navigate(active().url);break;
  case STAR:
   if(active().url.empty()){panel(BOOKMARKS);break;}
   if(bookmarked())erase_if(sites,[&](auto&s){return s.url==active().url;});
   else if(sites.size()<500)sites.push_back({active().title,active().url});
   break;
  case CUSTOM:case CONFIG:panel(CONFIG);break;
  case BOOKMARKS:case HISTORY:case DOWNLOADS:case EXTENSIONS:case PERF:panel(id);break;
  case CLOSEPAGE:panel(0);break;
  case DENSITY:dense=!dense;place();break;
  case POINTER:hand=!hand;break;
  case QUICK:quick=!quick;break;
  case CLOCK:clockOn=!clockOn;break;
  case ANIM:animate=!animate;break;
  case RESTORE:restore=!restore;break;
  case CHOOSE:{
   wchar_t path[MAX_PATH]{};OPENFILENAME of{sizeof(of)};of.hwndOwner=win;of.lpstrFile=path;of.nMaxFile=MAX_PATH;
   of.lpstrFilter=L"Images\0*.jpg;*.jpeg;*.png;*.bmp\0";of.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
   if(GetOpenFileName(&of)){wall=path;load(wall);}break;}
  case DEFAULTBG:wall.clear();brightness=100;load(directory()+L"assets\\sky.jpg");break;
  case SLIDER:brightness=clamp(int(20+80*(mx-levelBox.left)/width(levelBox)),20,100);break;
  case SCROLL:offset=int(max(0,full-int(H-177))*clamp((my-view.top-88)/(height(view)-100),0.f,1.f));break;
  case SIDESCROLL:leftOff=int(max(0,sideFull-int(H-265))*clamp((my-112)/(H-265),0.f,1.f));break;
  case PRIVATE:ShellExecute(win,L"open",(directory()+L"Bloody.exe").c_str(),L"--private",directory().c_str(),SW_SHOW);break;
  case WIPE:browser.clear();notify(L"Cache clearing requested");break;
  case CLEARH:if(MessageBox(win,L"Clear this browser's local history list?",L"History",MB_YESNO)==IDYES){history.clear();offset=0;}break;
  case OPENFOLDER:{PWSTR folder=nullptr;if(SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads,0,nullptr,&folder))){ShellExecute(win,L"open",folder,nullptr,nullptr,SW_SHOW);CoTaskMemFree(folder);}break;}
  case EXTADD:{
   wchar_t path[MAX_PATH]{};OPENFILENAME of{sizeof(of)};of.hwndOwner=win;of.lpstrFile=path;of.nMaxFile=MAX_PATH;
   of.lpstrFilter=L"Extension manifest\0manifest.json\0";of.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
   if(GetOpenFileName(&of)&&fs::path(path).filename()==L"manifest.json"){
    Str folder=fs::path(path).parent_path().wstring();
    if(MessageBox(win,(L"Only use a trusted extension. It may read and change data on sites you visit. Changes made to this folder will also run after restart.\n\n"+folder+L"\n\nAllow this extension?").c_str(),L"Extension access",MB_YESNO|MB_DEFBUTTON2)==IDYES)addExtension(folder);
   }break;}
  case 460:go(L"https://chromewebstore.google.com/");break;
  case 461:go(L"https://microsoftedge.microsoft.com/addons/");break;
 }
 redraw();persist();
}
bool shortcut(UINT k,bool ctrl,bool shift)override{
 if(k==VK_ESCAPE&&page){panel(0);return true;}
 if(k==VK_F5){click(RELOAD);return true;}
 if(!ctrl)return false;
 switch(k){
 case 'T':newTab();editBar(URL,L"");break;
 case 'W':closeTab(current);break;
 case 'L':editBar(URL,active().url);break;
 case 'B':click(TOGGLE);break;
 case 'R':click(RELOAD);break;
 case 'D':click(STAR);break;
 case 'H':panel(HISTORY);break;
 case 'J':panel(DOWNLOADS);break;
 case 'G':click(mode==2?431:432);notify(mode==2?L"Game mode":L"Balanced");break;
 case VK_TAB:{auto i=&active()-tabs.data();select(tabs[(i+tabs.size()+(shift?-1:1))%tabs.size()].id);break;}
 default:return false;
 }return true;
}
