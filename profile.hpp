#pragma once
#include <wincrypt.h>
#pragma comment(lib,"crypt32")
namespace profile {
using namespace std;
bool protect(const wstring& path,const string& plaintext){
 DATA_BLOB a{DWORD(plaintext.size()),(BYTE*)plaintext.data()},b{};
 if(!CryptProtectData(&a,L"Bloody profile",nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&b))return false;
 auto tmp=path+L".new";ofstream out(filesystem::path(tmp),ios::binary);
 out.write((char*)b.pbData,b.cbData);LocalFree(b.pbData);out.close();
 return out&&MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING);
}
string unprotect(const wstring& path){
 ifstream file(filesystem::path(path),ios::binary|ios::ate);if(!file)return {};
 auto size=file.tellg();if(size<=0||size>64*1024*1024)return {};
 string bytes(size_t(size),0);file.seekg(0);file.read(bytes.data(),size);if(!file)return {};
 DATA_BLOB a{DWORD(bytes.size()),(BYTE*)bytes.data()},b{};
 if(!CryptUnprotectData(&a,nullptr,nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&b))return {};
 string data((char*)b.pbData,b.cbData);SecureZeroMemory(b.pbData,b.cbData);LocalFree(b.pbData);return data;
}
}
