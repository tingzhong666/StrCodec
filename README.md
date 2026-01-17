# StrCodec - 字符串编码转换库

## 简介
跨平台字符串编码转换工具，主要支持Windows下GBK/UTF8/wchar_t互转。使用Windows API实现高效转换，Unix下部分功能简化。

## 项目结构
```
StrCodec/
├── CMakeLists.txt       # CMake构建配置
├── include/
│   └── codec.hpp        # 头文件，声明转换函数
├── src/
│   ├── codec.cpp        # 核心实现（WinAPI + iconv）
│   └── main.cpp         # 示例/测试程序
├── docs/                # 文档目录
├── tests/               # 测试目录（空）
└── build/               # 构建输出
```

## API参考
```cpp
std::string ToUTF8(const std::string&amp; src, std::string::size_type codepage);  // GBK等→UTF8
std::string ToUTF8(const std::wstring&amp; src);  // wchar_t→UTF8
std::wstring ToWide(const std::string&amp; src, std::string::size_type codepage = 65001);  // UTF8/GBK→wchar_t
std::string FromUTF8(const std::wstring&amp; src, std::string::size_type codepage);  // wchar_t→GBK等
```
- codepage: 936=GBK, 65001=UTF8

## 快速开始
### 构建
```bash
mkdir build &amp;&amp; cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### 使用示例
见`src/main.cpp`：
```cpp
std::string gbk = \"\\xc4\\xe3\\xba\\xc3\\xa3\\xba\";  // 你好
std::string utf8 = ToUTF8(gbk, 936);
std::wstring wide = ToWide(utf8);
```

## 平台支持
- **Windows**: 完整支持（MultiByteToWideChar / WideCharToMultiByte）
- **Unix**: 部分支持（iconv GBK→UTF8），wchar_t转换待完善

## 开发指南
详见`docs/开发指南.md`

## 已知问题
- Unix wchar_t转换未实现
- 无单元测试