# AGENTS-history.md — Project/C++

## 2027-01-02
- 新增 `myfunc.h`（函数声明骨架 + 头文件保护宏）与 `myfunc.cpp`（函数定义骨架，`#include "myfunc.h"`），供后续练习"声明与定义分离 / 多文件编译"使用，文件内不写具体函数。
- 更新 `AGENTS.md`：新增"自定义函数库"一节，记录两文件职责与多文件编译命令 `g++ Hollo_World.cpp myfunc.cpp -o Hello_World`。
- 验证：占位文件创建成功（内容仅注释骨架），未触碰 `Hollo_World.cpp` 的未提交改动。

## 2027-01-02 (2)
- 新增 `C++/CMakeLists.txt`：project HelloWorld、C++17、`add_executable(Hello_World Hollo_World.cpp myfunc.cpp)`、`target_include_directories` 指向当前目录（供 `#include "myfunc.h"`）。
- `.gitignore` 追加 `build/`。
- 验证：`cmake -S . -B build -G Ninja` + `cmake --build build` 成功，运行 `./build/Hello_World` 正常输出。
- 更新 AGENTS.md 编译章节为 CMake 流程（g++ 手动编译命令被替换）。

## 2027-01-02 (3)
- 新增 `C++/README.md`：目录说明、CMake+Ninja 构建运行三步、如何新增函数并调用、Linux 无 `system("pause")` 等注意点。
- 更新仓库根 `README.md` 的 C++ 段落：编译命令改为 CMake 流程并链接到 `C++/README.md`。
- 更新 `AGENTS.md`：注明 README.md 定位。
