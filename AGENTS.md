# AGENTS.md — Project（总览：大方向 / 里程碑）

> 进仓库先读本文件；具体项目的细节与详细变更记录见各子目录的 AGENTS.md：
> - `stm32f07/AGENTS.md` — STM32F407VGT6（`stm32f07/demo` CubeMX 工程）芯片/外设/构建与详细记录
> - `Tasipi/AGENTS.md` — 立创泰山派 RK3566 串口调试板卡信息与工具
> - `C++/AGENTS.md` — C++ 基础语法练习环境与记录

## 1. 仓库速览
- 仓库根：`/home/kakaa/Desktop/Project`，远端 `origin = git@github.com:URkakaa/Project.git`，默认分支 `main`。
- 目录：
  - `stm32f07/`：STM32 资料（引脚分配图 PDF）+ `demo/` CubeMX+CMake 工程
  - `Tasipi/`：泰山派 RK3566 串口调试资料与 `serial_cmd.py`
  - `C++/`：C++ 基础练习（`Hollo_World.cpp`）
- 子目录 AGENTS.md 负责「具体项目细节 + 详细改动」；本文件只记「大方向决策、目录/规则变化、跨项目里程碑」。

## 2. 忽略规则（.gitignore）
`stm32f07/demo/build/`、`.cache/`、`compile_commands.json`、`nvim.log`，及 `*.o *.d *.elf *.bin *.hex *.map *.lst`。
- `Drivers/`、`cmake/stm32cubemx/` 等生成代码可提交；`build/` 绝不提交。

## 3. 开发约束
1. 仓库内已设 local git 身份（`URkakaa <URkakaa@users.noreply.github.com>`）；本机无全局 `~/.gitconfig`。
2. 推送用 SSH（`~/.ssh/config` 已把 github.com 指向 `ssh.github.com:443`，22 端口被墙）。
3. 各子项目守住自己的约束（见子目录 AGENTS.md，如 CubeMX 只在 `USER CODE BEGIN/END` 间改代码）。

## 4. 大方向改动记录（细节见各子目录 AGENTS.md）
- 2026-12-25：补充面向人的 `README.md`（仓库导航、三个子项目简介、构建入口）。
- 2026-12-23：初始化仓库结构、`.gitignore`、根 AGENTS.md；启用 SSH 推送；STM32 demo 打通编译烧录。
- 2026-12-24：新增 `C++/` 基础练习与 `Tasipi/` 泰山派串口工具，各自维护 AGENTS.md。
- 2026-12-25：确立 AGENTS.md 分层规范——根文件记录大方向/里程碑，子目录文件记录对应项目细节与详细改动；STM32 的 AGENTS.md 由 `stm32f07/demo/` 上移到 `stm32f07/`。
