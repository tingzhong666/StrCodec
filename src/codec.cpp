#include <string>
#include <vector>
#include "../include/codec.hpp"
#ifdef _WIN32
#include <windows.h>
#else
#include <iconv.h>
#include <errno.h>
#include <string.h>
#endif

std::string ToUTF8(const std::string& src, std::string::size_type codepage) {
#ifdef _WIN32
    if (src.empty()) return src;
    int len = MultiByteToWideChar(codepage, 0, src.data(), -1, nullptr, 0);
    std::wstring wstr(len, 0);
    MultiByteToWideChar(codepage, 0, src.data(), -1, &wstr[0], len);
    len = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), -1, nullptr, 0, nullptr, nullptr);
    std::string dst(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.data(), -1, &dst[0], len, nullptr, nullptr);
    return dst;
#else
    iconv_t cd = iconv_open("UTF-8", codepage == 936 ? "GBK" : "GB2312");
    if (cd == (iconv_t)-1) return src;
    std::string dst;
    char* in = const_cast<char*>(src.data());
    size_t inbytes = src.size();
    std::string tmp(src.size() * 2, '\0');
    char* out = &tmp[0];
    size_t outbytes = tmp.size();
    iconv(cd, &in, &inbytes, &out, &outbytes);
    iconv_close(cd);
    tmp.resize(tmp.size() - outbytes);
    return tmp;
#endif
}

std::string ToUTF8(const std::wstring& src) {
#ifdef _WIN32
    if (src.empty()) return {};
    int len = WideCharToMultiByte(CP_UTF8, 0, src.data(), -1, nullptr, 0, nullptr, nullptr);
    std::string dst(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, src.data(), -1, &dst[0], len, nullptr, nullptr);
    return dst;
#else
    iconv_t cd = iconv_open("UTF-8", "WCHAR_T");
    // 简化实现，返回空
    iconv_close(cd);
    return {};
#endif
}

std::wstring ToWide(const std::string& src, std::string::size_type codepage) {
#ifdef _WIN32
    if (src.empty()) return {};
    int len = MultiByteToWideChar(codepage, 0, src.data(), -1, nullptr, 0);
    std::wstring dst(len, 0);
    MultiByteToWideChar(codepage, 0, src.data(), -1, &dst[0], len);
    return dst;
#else
    // 简化
    return {};
#endif
}

std::string FromUTF8(const std::wstring& src, std::string::size_type codepage) {
#ifdef _WIN32
    if (src.empty()) return {};
    int len = WideCharToMultiByte(codepage, 0, src.data(), -1, nullptr, 0, nullptr, nullptr);
    std::string dst(len, 0);
    WideCharToMultiByte(codepage, 0, src.data(), -1, &dst[0], len, nullptr, nullptr);
    return dst;
#else
    // 简化
    return {};
#endif
}