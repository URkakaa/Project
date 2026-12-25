# AGENTS.md — Project (STM32 学习/实验工程)

> 精简记录，进工程先读本文件 + `stm32f07/demo/AGENTS.md`（含芯片/外设/构建细节）。

## 1. 工程速览
- 仓库根：`/home/kakaa/Desktop/Project`，远端 `origin = https://github.com/URkakaa/Project.git`，默认分支 `main`。
- `README.md`：仅标题 `# Project`。
- `stm32f07/`：STM32 相关资料 + 一个 CubeMX 工程
  - `天空星-STM32-引脚分配图.pdf`（1.5M，开发板引脚图）
  - `demo/`：STM32F407VGT6 CubeMX+CMake 工程（细节见 `stm32f07/demo/AGENTS.md`）
- `stm32f07/demo/Drivers/` 约 57M（HAL/CMSIS 源码，构建必需，随仓库提交）。

## 2. 忽略规则（.gitignore）
`stm32f07/demo/build/`、`.cache/`、`compile_commands.json`、`nvim.log`，及 `*.o *.d *.elf *.bin *.hex *.map *.lst`。
- `Drivers/`、`cmake/stm32cubemx/` 等生成代码可提交；`build/` 绝不提交。

## 3. 开发约束
1. 本机**无全局 git 身份**（无 `~/.gitconfig`），仓库内已设 local `user.name/user.email`。
2. 本机无 `gh` CLI、无 `~/.ssh`、无 credential helper；HTTPS 推送需用户提供 PAT 或配置凭据。
3. `stm32f07/demo` 中 CubeMX 生成文件只在 `USER CODE BEGIN/END` 间改；勿手改 `cmake/stm32cubemx/CMakeLists.txt`。

## 4. 变更记录
- 2026-12-25：推送 `C++/Hollo_World.cpp`（Day/month 练习）与 `stm32f07/demo/Core/Src/main.c`（闪灯追加复位+200ms）；`Tasipi/AGENTS.md` 先前被误写成一份旧的家目录环境说明（以「# AGENTS.md — /home/kakaa 工作环境」开头），已用 git 恢复到 HEAD 版本，未随本次提交。
- 2026-12-23：新增根 `.gitignore`、根 `AGENTS.md`；首推 `origin/main` 成功。认证改用 SSH（`~/.ssh/id_ed25519`，remote `git@github.com:URkakaa/Project.git`）。
- 2026-12-23：`demo` 已可编译烧录（arm-none-eabi-gcc + openocd + 板载 CMSIS-DAP），命令见 `stm32f07/demo/BUILD_FLASH.md`。
