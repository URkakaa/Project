# AGENTS.md — Project/C++（基础语法练习）

## 1. 环境要点
- 本机 Arch Linux + bash（`/bin/sh -> bash`），**不是 Windows**：`system("pause")` 无效会报 `sh: 行 1: pause: 未找到命令`，需用 `cin.get()` / `getchar()`。
- 构建：见下方「自定义函数库」的 CMake 流程（旧的手动 `g++ Hollo_World.cpp -o Hello_World` 已废弃；`.gitignore` 忽略 `a.out`、`Hello_World`、`*.o`、`build/`）。
- 仓库根 `/home/kakaa/Desktop/Project`，父级 `AGENTS.md` 记录了 git/SSH 凭据信息。

- 文档：`README.md` 是面向使用者的构建/写法说明（AGENTS.md 面向协作者）。

## 2. 变更记录
- 2026-12-24：`Hollo_World.cpp` 把 `system("pause")` 改为 `cin.get()`；新增 `.gitignore` 与本文件。
- 2026-12-25：`Hollo_World.cpp` 新增 `#define Day 7` 与 `const int month = 12` 示例（宏/const 练习）。
- 2026-12-27：`month` 改为 `const short`；新增 `sizeof` 输出（短整型占 2 字节）与 `<limits>` 的 `numeric_limits<short>` 范围输出（short: -32768~32767，unsigned short: 0~65535）。
- 2027-01-01：`Hollo_World.cpp` 数组练习：新增最大值查找（循环边界改为 6 个元素）、逆置练习（`int arr2[] = arr1[]` 非法 → 用花括号初始化，提取 `len` 变量，打印循环改用 `i < len`，原 `i <= end` 因 end 在 while 中被减到 0 导致逆置后不输出）。编译验证通过。

## 3. 自定义函数库（边学边写）
- `myfunc.h`：函数**声明**放这里（已加 `#ifndef MYFUNC_H` 头文件保护）。
- `myfunc.cpp`：函数**定义**（实现）放这里，已 `#include "myfunc.h"`。
- 调用方式：在 `Hollo_World.cpp` 顶部加 `#include "myfunc.h"`。
- 构建方式（CMake + Ninja，CMakeLists.txt 在 `C++/` 下，C++17，产物名 `Hello_World`）：
  - 配置（首次/改 CMakeLists 后）：`cmake -S . -B build -G Ninja`
  - 编译：`cmake --build build`，产物 `build/Hello_World`
  - 新增 .cpp 时要加进 `CMakeLists.txt` 的 `add_executable(Hello_World ...)` 列表。
  - `build/` 已在 `.gitignore` 忽略；`compile_commands.json` 生成在 `build/` 下。
