#include "vault.h"
#include <wincrypt.h>
#include <fstream>
namespace pm::vault {
namespace {
struct Bytes {
    DATA_BLOB value{};
    ~Bytes(){if(value.pbData){SecureZeroMemory(value.pbData,value.cbData);LocalFree(value.pbData);}}
};
std::string crypt(std::string_view bytes,View purpose,bool encrypt){
    if(bytes.empty()||bytes.size()>1024*1024)throw std::runtime_error("Invalid protected data");
    DATA_BLOB input{DWORD(bytes.size()),reinterpret_cast<BYTE*>(const_cast<char*>(bytes.data()))};
    DATA_BLOB entropy{DWORD(purpose.size()*sizeof(wchar_t)),reinterpret_cast<BYTE*>(const_cast<wchar_t*>(purpose.data()))};
    Bytes result;
    BOOL ok=encrypt?CryptProtectData(&input,L"YadaMusic",&entropy,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&result.value):
        CryptUnprotectData(&input,nullptr,&entropy,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&result.value);
    if(!ok)throw std::runtime_error("Windows could not unlock protected data for this profile");
    return {reinterpret_cast<char*>(result.value.pbData),result.value.cbData};
}
}
std::string seal(std::string_view bytes,View purpose){return crypt(bytes,purpose,true);}
std::string open(std::string_view bytes,View purpose){return crypt(bytes,purpose,false);}
void save(const fs::path& path,std::string_view bytes,View purpose){
    auto blob=seal(bytes,purpose);
    fs::create_directories(path.parent_path());
    auto temp=path;temp+=std::format(L".{}.{}.part",GetCurrentProcessId(),GetCurrentThreadId());
    std::ofstream out(temp,std::ios::binary);out.write(blob.data(),std::streamsize(blob.size()));out.close();
    // A scanner can briefly hold the previous file open after a session update.
    if(out)for(int attempt=0;attempt<5;++attempt){
        if(MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return;
        auto error=GetLastError();
        if(attempt==4||(error!=ERROR_SHARING_VIOLATION&&error!=ERROR_LOCK_VIOLATION&&error!=ERROR_ACCESS_DENIED))break;
        Sleep(10u<<attempt);
    }
    std::error_code ec;fs::remove(temp,ec);throw std::runtime_error("Could not save protected data");
}
std::string load(const fs::path& path,View purpose){
    std::ifstream in(path,std::ios::binary|std::ios::ate);if(!in)return {};
    auto n=in.tellg();if(n<1||n>1024*1024)throw std::runtime_error("Invalid protected file");
    std::string blob(size_t(n),0);in.seekg(0);
    if(!in.read(blob.data(),n))throw std::runtime_error("Unreadable protected file");
    return open(blob,purpose);
}
Str protectLink(View url){
    auto encrypted=seal(utf8(url),L"YadaMusic audio link v1");
    DWORD size=0,flags=CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF;
    auto bytes=reinterpret_cast<const BYTE*>(encrypted.data());
    if(!CryptBinaryToStringW(bytes,DWORD(encrypted.size()),flags,nullptr,&size))throw std::runtime_error("Link encryption failed");
    Str encoded(size,0);
    if(!CryptBinaryToStringW(bytes,DWORD(encrypted.size()),flags,encoded.data(),&size))throw std::runtime_error("Link encryption failed");
    encoded.resize(size);return L"dpapi:"+encoded;
}
Str recoverLink(View value){
    if(!value.starts_with(L"dpapi:")||value.size()>65536)return {};
    value.remove_prefix(6);
    DWORD n=0;
    if(!CryptStringToBinaryW(value.data(),DWORD(value.size()),CRYPT_STRING_BASE64,nullptr,&n,nullptr,nullptr))return {};
    std::string bytes(n,0);
    if(!CryptStringToBinaryW(value.data(),DWORD(value.size()),CRYPT_STRING_BASE64,reinterpret_cast<BYTE*>(bytes.data()),&n,nullptr,nullptr))return {};
    // Imported direct links were protected with the previous app's label.
    // All new writes use the current purpose. Accounts are kept separate.
    try{return wide(open(bytes,L"YadaMusic audio link v1"));}
    catch(const std::runtime_error&){return wide(open(bytes,L"Pixel Music audio link v1"));}
}
}
