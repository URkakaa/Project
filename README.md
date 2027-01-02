# Project

个人嵌入式与编程学习仓库：收集 STM32 单片机实验、立创·泰山派 RK3566 串口调试、以及 C++ 入门练习。

## 目录结构

| 目录 | 内容 |
| :--- | :--- |
| [`stm32f07/`](stm32f07/) | 天空星 STM32F407VGT6 资料（引脚分配图）+ `demo/` CubeMX/CMake 工程 |
| [`Tasipi/`](Tasipi/) | 立创·泰山派 RK3566 开发板串口调试资料与脚本 |
| [`C++/`](C++/) | C++ 基础语法练习 |

各子目录内的 `AGENTS.md` 记录了该项目的详细参数、约定和改动历史；根目录 `AGENTS.md` 记录整体方向与里程碑。

## 子项目简介

### STM32F407VGT6（`stm32f07/demo`）
- 芯片：STM32F407VGT6（Cortex-M4F，168 MHz，1 MB Flash / 128 KB RAM）
- 工具链：STM32CubeMX 6.19 + CMake + Ninja + `arm-none-eabi-gcc`
- 烧录：板载 CMSIS-DAP + OpenOCD（SWD）
- 当前示例：PB2 板载 LED（`LED_Board`）闪烁（亮 3s / 灭 0.5s / 灭 0.2s）
- 编译与烧录步骤见 [`stm32f07/demo/BUILD_FLASH.md`](stm32f07/demo/BUILD_FLASH.md)

### 泰山派 RK3566（`Tasipi`）
- 板卡：立创·泰山派 V10（Rockchip RK3566，4×Cortex-A55，2 GB）
- 串口：`/dev/ttyUSB0` CH340，1500000 8N1
- 工具：`python3 Tasipi/serial_cmd.py "命令"` 一键发送命令并取回输出

### C++ 练习（`C++`）
- `Hollo_World.cpp`：Hello World + 宏/`const` 基础练习
- 用 CMake + Ninja 编译（`cmake -B build -G Ninja` → `ninja -C build` → `./build/Hello_World`），详见 [`C++/README.md`](C++/README.md)

## 说明
- 本仓库为公开学习记录，不包含完整开发板固件之外的敏感信息。
- 忽略规则见各目录 `.gitignore`（构建产物、`build/`、`compile_commands.json` 等不入库）。
