#pragma once
#include <tlhelp32.h>
#include <psapi.h>
#include <dxgi1_4.h>
#pragma comment(lib,"dxgi.lib")
namespace blo {
struct Measures{
 std::wstring memory,adapter;
 void sample(){
  auto parent=GetCurrentProcessId();std::set<DWORD> ids{parent};
  HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
  if(snap==INVALID_HANDLE_VALUE)return;
  PROCESSENTRY32W pe{sizeof(pe)};std::vector<std::pair<DWORD,DWORD>> tree;
  if(Process32FirstW(snap,&pe))do{
   if(!_wcsicmp(pe.szExeFile,L"Bloody.exe"))tree.emplace_back(pe.th32ParentProcessID,pe.th32ProcessID);
  }while(Process32NextW(snap,&pe));
  CloseHandle(snap);
  bool more=true;while(more){more=false;for(auto [p,c]:tree)if(ids.contains(p)&&ids.insert(c).second)more=true;}
  SIZE_T total=0;int count=0;
  for(auto pid:ids){
   HANDLE h=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|PROCESS_VM_READ,FALSE,pid);
   if(h){PROCESS_MEMORY_COUNTERS c{sizeof(c)};if(GetProcessMemoryInfo(h,&c,sizeof(c))){total+=c.WorkingSetSize;++count;}CloseHandle(h);}
  }
  memory=std::to_wstring(total>>20)+L" MiB working set    •    "+std::to_wstring(count)+L" processes";
  Microsoft::WRL::ComPtr<IDXGIFactory1> factory;Microsoft::WRL::ComPtr<IDXGIAdapter1> gpu;
  Microsoft::WRL::ComPtr<IDXGIAdapter3> monitor;
  if(SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))&&SUCCEEDED(factory->EnumAdapters1(0,&gpu))&&SUCCEEDED(gpu.As(&monitor))){
   DXGI_ADAPTER_DESC1 d{};gpu->GetDesc1(&d);DXGI_QUERY_VIDEO_MEMORY_INFO q{};
   if(SUCCEEDED(monitor->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_LOCAL,&q)))
    adapter=std::wstring(d.Description)+L"   •   "+std::to_wstring(q.CurrentUsage>>20)+L" MiB local GPU memory (host)";
  }
 }
};
}
