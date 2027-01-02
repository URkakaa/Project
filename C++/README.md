# C++ 基础语法练习

个人 C++ 入门练习目录，用 CMake 管理编译。

## 目录

| 文件 | 说明 |
| :--- | :--- |
| `Hollo_World.cpp` | 主程序（`main` 在这里），语法练习写在里面 |
| `myfunc.h` | 常用函数的**声明**（自己边学边写） |
| `myfunc.cpp` | 常用函数的**实现**（自己边学边写） |
| `CMakeLists.txt` | 构建配置（C++17，产物名 `Hello_World`） |

## 环境

- Arch Linux，编译器 `g++`（GCC 16），`cmake` 4.x，`ninja`
- `.gitignore` 忽略 `build/`、`Hello_World`、`a.out`、`*.o`

## 构建与运行

在 `C++/` 目录下执行：

```fish
# 1. 配置（首次，或改过 CMakeLists.txt 之后跑一次）
cmake -B build -G Ninja

# 2. 编译
ninja -C build

# 3. 运行
./build/Hello_World
```

> 新写一个 `.cpp` 文件时，记得把它加到 `CMakeLists.txt` 的 `add_executable(Hello_World ...)` 列表里，再重新编译。

## 自己写函数并调用

1. 在 `myfunc.h` 里写**声明**：
   ```cpp
   int add(int a, int b);
   ```
2. 在 `myfunc.cpp` 里写**实现**：
   ```cpp
   int add(int a, int b) {
       return a + b;
   }
   ```
3. 在 `Hollo_World.cpp` 顶部加 `#include "myfunc.h"`，然后在 `main` 里调用 `add(1, 2)`。
4. `ninja -C build` 重新编译。

## 注意

- 本机是 Linux shell，没有 `system("pause")`；程序结尾想停住用 `cin.get()`。
- 函数声明写 `.h`、实现写 `.cpp`，避免把头文件里的函数定义被多个 `.cpp` 包含导致重复定义错误。
- `build/` 是构建产物，可随时删掉重新配置。
