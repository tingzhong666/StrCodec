# StrCodec 项目计划文档

## 1. 需求确认
- C++14标准，无第三方库依赖
- 输入：`std::string`（多字节，如GBK/UTF-8）或`std::wstring`（宽字符，UTF-16/UTF-32）
- 支持编码：UTF-8 ↔ UTF-16 ↔ GBK/GB18030（Windows）↔ GB2312（简化）
- 跨平台：Windows（MultiByteToWideChar）、Linux/Mac（iconv）
- CMake工程，输出可执行程序`strcodec_test`
- 入口函数：`main()`运行测试用例验证转换正确性

## 2. 文件结构
```
StrCodec/
├── CMakeLists.txt          # C++14, 跨平台编译配置
├── include/
│   └── codec.hpp          # 公共API：ToUTF8/FromUTF8/ToWide/FromWide等模板函数
├── src/
│   ├── codec.cpp          # 实现：平台条件编译
│   └── main.cpp           # 测试用例：各种编码互转+验证
└── tests/                 # 测试数据文件（可选）
    └── test_gb2312.txt
```

## 3. 核心API设计 (codec.hpp)
```cpp
// 模板函数统一接口
std::string ToUTF8(const std::string&amp; src, std::string::size_type codepage);
std::string ToUTF8(const std::wstring&amp; src);
std::wstring ToWide(const std::string&amp; src, std::string::size_type codepage);
std::wstring ToWide(const std::string&amp; src);  // 默认UTF-8
std::string FromUTF8(const std::wstring&amp; src, std::string::size_type codepage);
```

## 4. 实现方案
| 平台 | UTF-8↔UTF-16 | UTF-8↔GBK |
|------|--------------|-----------|
| **Windows** | `MultiByteToWideChar(CP_UTF8,...)` | `WideCharToMultiByte(936,...)` |
| **Linux/Mac** | `iconv(&quot;UTF-8&quot;, &quot;UTF-16LE&quot;,...)` | `iconv(&quot;UTF-8&quot;, &quot;GBK&quot;,...)` |

## 5. 测试用例 (main.cpp)
1. UTF-8 ↔ UTF-16 双向（中文&quot;你好世界&quot;）
2. GBK ↔ UTF-8（Windows常见文件编码）
3. 混合：GB2312→UTF-8→UTF-16→GBK
4. 错误场景：非法UTF-8、超长字符串
5. 性能：1MB大文本批量转换

## 6. CMake配置
```cmake
cmake_minimum_required(VERSION 3.20)
project(StrCodec CXX)
set(CMAKE_CXX_STANDARD 14)
if(WIN32)
  # Windows默认
else()
  find_package(Threads REQUIRED)
  set(CMAKE_CXX_FLAGS &quot;${CMAKE_CXX_FLAGS} -liconv&quot;)
endif()
```