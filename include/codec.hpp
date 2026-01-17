#pragma once
#include <string>

std::string ToUTF8(const std::string& src, std::string::size_type codepage);
std::string ToUTF8(const std::wstring& src);
std::wstring ToWide(const std::string& src, std::string::size_type codepage = 65001);
std::string FromUTF8(const std::wstring& src, std::string::size_type codepage);