# AGENTS-history.md — Project/C++

## 2027-01-02
- 新增 `myfunc.h`（函数声明骨架 + 头文件保护宏）与 `myfunc.cpp`（函数定义骨架，`#include "myfunc.h"`），供后续练习"声明与定义分离 / 多文件编译"使用，文件内不写具体函数。
- 更新 `AGENTS.md`：新增"自定义函数库"一节，记录两文件职责与多文件编译命令 `g++ Hollo_World.cpp myfunc.cpp -o Hello_World`。
- 验证：占位文件创建成功（内容仅注释骨架），未触碰 `Hollo_World.cpp` 的未提交改动。
