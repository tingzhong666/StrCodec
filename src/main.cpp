#include <iostream>
#include <string>
#include <cassert>
#include <locale>
#include <codecvt>
#include "../include/codec.hpp"

int main() {
    // 测试1: GBK to UTF8
    std::string gbk = "\xc4\xe3\xba\xc3\xa3\xba"; // 你好
    std::string utf8 = ToUTF8(gbk, 936);
    std::cout << "GBK to UTF8: " << utf8 << std::endl;
    assert(ToUTF8(utf8, 65001) == utf8); // UTF8 to UTF8

    // 测试2: UTF8 to Wide
    std::wstring wide = ToWide(utf8);
    std::cout << "UTF8 to Wide: " << std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(wide) << std::endl;

    // 测试3: Wide to GBK
    std::string back_gbk = FromUTF8(wide, 936);
    std::cout << "Wide to GBK: " << back_gbk << std::endl;

    std::cout << "All tests passed!" << std::endl;
    return 0;
}