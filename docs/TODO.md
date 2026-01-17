# StrCodec 任务清单

根据 PLAN.md 拆解的任务：

1. 创建项目根目录结构，包括 include/src/tests 文件夹 (high)
2. 编写 CMakeLists.txt，配置 C++14 跨平台编译，支持 Windows/Linux/Mac (high)
3. 实现 include/codec.hpp，定义 ToUTF8/ToWide/FromUTF8 等模板 API (high)
4. 实现 src/codec.cpp，平台条件编译：Windows 用 MultiByteToWideChar，Linux/Mac 用 iconv (high)
5. 编写 src/main.cpp，包含 UTF-8↔UTF-16、GBK↔UTF-8 等测试用例及验证 (high)
6. 创建 tests/ 目录及测试数据文件如 test_gb2312.txt (medium)
7. 运行 CMake 构建，生成 strcodec_test 可执行程序 (high)
8. 执行所有测试用例，验证转换正确性和性能 (high)","filePath">D:\work\workspace.other\openCode.workspace\StrCodec\docs\TODO.md