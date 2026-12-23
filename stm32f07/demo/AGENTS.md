# AGENTS.md — `demo` (STM32F407VGT6)

> 本文件由 Antigravity 在每次进入工程时自动加载。保持精简（建议 `< 4 KB`），仅记录关键事实、约定与精炼工作进度以节省 tokens。

## 1. 工程速览
- **MCU**：`STM32F407VGT6`（LQFP100, Cortex-M4F, `fpv4-sp-d16`, hard-float）；注意目录名 `stm32f07/demo`，实际芯片为 **F407**。
- **存储**（`STM32F407xx_FLASH.ld`）：FLASH `1024K @ 0x08000000` | RAM `128K @ 0x20000000` | CCMRAM `64K @ 0x10000000` | Heap `0x200` | Stack `0x400`。
- **时钟**（`demo.ioc` / `Core/Src/main.c`）：HSE `8 MHz` -> `PLLM=4, PLLN=168, PLLP=2, PLLQ=4` -> SYSCLK/HCLK `168 MHz`，APB1 `42 MHz`（Tim `84 MHz`），APB2 `84 MHz`（Tim `168 MHz`），`FLASH_LATENCY_5`，`VOS1`。
  - 注意：当前 `PLLQ=4`（`84 MHz`），后续若启用 USB/SDIO/RNG 需改 `PLLQ=7` 得 `48 MHz`。
- **框架与标准**：STM32CubeMX `6.19.0` | `STM32Cube FW_F4 V1.28.3` | C11（`CMAKE_EXPORT_COMPILE_COMMANDS TRUE`） | CMake + Ninja。
- **版本控制**：当前非 Git 仓库。

## 2. 目录与阅读规则（省 Tokens）
- `Core/Inc/`, `Core/Src/`：应用代码与 CubeMX 外设初始化（优先读这里）。
- `CMakeLists.txt`, `CMakePresets.json`：用户构建配置。
- `cmake/gcc-arm-none-eabi.cmake`：工具链与编译/链接参数（`nano.specs`, `--gc-sections`, `-fstack-usage`, `--print-memory-usage`）。
- `cmake/stm32cubemx/CMakeLists.txt`：**CubeMX 自动生成，禁止手改**。
- `demo.ioc`：硬件与引脚唯一真相源。
- **避免全量扫描/读取**：`Drivers/`（HAL/CMSIS）、`build/`、`*.map`、`startup_stm32f407xx.s`——仅按符号或报错精准查阅。

## 3. 当前引脚与外设（同步自 `demo.ioc`）
| 引脚 | 模式/信号 | 宏/标签 | 备注 |
| :--- | :--- | :--- | :--- |
| `PB2` | `GPIO_Output` | `LED_BZ_Pin` / `LED_BZ_GPIO_Port` (`GPIOB`) | 默认 `RESET`，推挽低速 |
| `PA13`/`PA14` | SWD | `SWDIO` / `SWCLK` | 调试下载 |
| `PH0`/`PH1` | HSE | `OSC_IN` / `OSC_OUT` | 8 MHz 外部晶振 |

- **中断分组**：`NVIC_PRIORITYGROUP_4`；SysTick 优先级 `15`。
- **已链接 HAL 模块**：`hal`, `cortex`, `rcc`, `pwr`, `flash`, `gpio`, `dma`, `tim`, `exti`（未在 `.ioc` 启用额外外设）。

## 4. 构建与环境
```bash
cmake --preset Debug && cmake --build --preset Debug      # -O0 -g3 -> build/Debug/demo.elf
cmake --preset Release && cmake --build --preset Release  # -Os -g0 -> build/Release/demo.elf
```
- 已探测工具：`cmake 4.5.2`、`ninja 1.13.2`。
- 当前 PATH 未检测到：`arm-none-eabi-gcc`、`openocd`、`st-flash`、`JLinkExe`、`pyocd`（构建/烧录前需确认安装路径或环境变量）。

## 5. 开发约束
1. **CubeMX 保护**：修改 `Core/` 内生成文件时，代码必须写在 `/* USER CODE BEGIN ... */` 与 `/* USER CODE END ... */` 之间；不要手改 `cmake/stm32cubemx/CMakeLists.txt`。
2. **新增用户源码**：放到独立目录（如 `App/`、`Bsp/`），并在根目录 `CMakeLists.txt` 的 `target_sources` / `target_include_directories` 注册。
3. **修改前读上下文**：先读本文件，按需读目标源文件；不要为了常规修改重复遍历 `Drivers/` 或整库。
4. **验证原则**：改完代码若工具链可用，至少跑一次 `Debug` 构建并报告 Flash/RAM 占用。

## 6. 工作状态与交接记录
- **当前状态**：`main.c` 已在 `USER CODE BEGIN 2` 将 `PB2` (`LED_BZ`) 拉高，主循环为空；尚未安装 `arm-none-eabi-gcc` 编译验证。
- **待办/下一步**：
  - [ ] 确认 `arm-none-eabi-gcc` 及烧录器安装位置
  - [ ] 按需求开始功能开发（如 `LED_BZ` 驱动测试、补充外设配置）
- **维护规则**：每次完成阶段性工作后，更新“当前状态/待办”，并在下方追加 1 行精简记录（格式：`YYYY-MM-DD | 做了什么 | 关键文件/验证结果`）。超过 15 条时合并旧条目或迁出到 `WORKLOG.md`。

### 工作记录
- `2026-12-22` | 初始化 `AGENTS.md`，记录 MCU/时钟/引脚/构建配置与当前环境状态 | [AGENTS.md](AGENTS.md)（未执行构建：PATH 中缺少 `arm-none-eabi-gcc`）
- `2026-12-22` | 新增 `compile_flags.txt` 与 `.clangd` 修复 `clangd` 报错 | `main.c`/`gpio.c`/`stm32f4xx_it.c`/`stm32f4xx_hal_msp.c`/`system_stm32f4xx.c` 均为 0 errors（`syscalls.c`/`sysmem.c` 仍缺 newlib 头文件，装好工具链后改用 `build/Debug/compile_commands.json`）
- `2026-12-22` | 在 `main.c` 启动后将 `LED_BZ` (`PB2`) 置高 | [main.c](Core/Src/main.c)（`clangd` 0 errors；缺 `arm-none-eabi-gcc` 未编译）
