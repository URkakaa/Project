# AGENTS.md — `stm32f07` (STM32F407VGT6 / `demo` 工程)

> 本文件描述 `stm32f07/demo` CubeMX 工程；文中相对路径如 `Core/Src/`、`BUILD_FLASH.md` 等均相对 `stm32f07/demo/`。

> 本文件由 Antigravity 在每次进入工程时自动加载。保持精简（建议 `< 4 KB`），仅记录关键事实、约定与精炼工作进度以节省 tokens。

## 1. 工程速览
- **MCU**：`STM32F407VGT6`（LQFP100, Cortex-M4F, `fpv4-sp-d16`, hard-float）；注意目录名 `stm32f07/demo`，实际芯片为 **F407**。
- **存储**（`STM32F407xx_FLASH.ld`）：FLASH `1024K @ 0x08000000` | RAM `128K @ 0x20000000` | CCMRAM `64K @ 0x10000000` | Heap `0x200` | Stack `0x400`。
- **时钟**（`demo.ioc` / `Core/Src/main.c`）：HSE `8 MHz` -> `PLLM=4, PLLN=168, PLLP=2, PLLQ=4` -> SYSCLK/HCLK `168 MHz`，APB1 `42 MHz`（Tim `84 MHz`），APB2 `84 MHz`（Tim `168 MHz`），`FLASH_LATENCY_5`，`VOS1`。
  - 注意：当前 `PLLQ=4`（`84 MHz`），后续若启用 USB/SDIO/RNG 需改 `PLLQ=7` 得 `48 MHz`。
- **框架与标准**：STM32CubeMX `6.19.0` | `STM32Cube FW_F4 V1.28.3` | C11（`CMAKE_EXPORT_COMPILE_COMMANDS TRUE`） | CMake + Ninja。
- **版本控制**：Git 仓库，已关联 `github.com:URkakaa/Project.git`。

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
| `PB2` | `GPIO_Output` | `LED_Board_Pin` / `LED_Board_GPIO_Port` (`GPIOB`) | 默认 `RESET`，推挽低速 |
| `PA13`/`PA14` | SWD | `SWDIO` / `SWCLK` | 调试下载 |
| `PH0`/`PH1` | HSE | `OSC_IN` / `OSC_OUT` | 8 MHz 外部晶振 |
| **TFT 2.4" (8080 并口)** | | | 在 `Bsp/tft/tft.c` 中手动初始化 |
| `PC6` | GPIO_Output | TFT_CS | CS 片选 (低有效) |
| `PC7` | GPIO_Output | TFT_BL | 屏幕 NC/背光脚，强制输出高（模块无此脚则无害） |
| `PA8` | GPIO_Output | RS | 寄存器选择 (0=命令/1=数据) |
| `PA15` | GPIO_Output | WR | 写使能 (低有效) |
| `PD0` | GPIO_Output | RD | 读使能 (低有效，未用) |
| `PD1` | GPIO_Output | RST | 复位 (低有效) |
| `PD4-PD7` | GPIO_Output | D0-D3 | 数据总线低4位 |
| `PB5-PB8` | GPIO_Output | D4-D7 | 数据总线高4位 |
| `PC7` | (NC) | — | 屏幕 NC 脚，不配置 |

- **中断分组**：`NVIC_PRIORITYGROUP_4`；SysTick 优先级 `15`。
- **已链接 HAL 模块**：`hal`, `cortex`, `rcc`, `pwr`, `flash`, `gpio`, `dma`, `tim`, `exti`（未在 `.ioc` 启用额外外设）。

## 4. 构建与环境
```bash
cmake --preset Debug && cmake --build --preset Debug      # -O0 -g3 -> build/Debug/demo.elf
cmake --preset Release && cmake --build --preset Release  # -Os -g0 -> build/Release/demo.elf
```
- 工具链已装：`arm-none-eabi-gcc 16.2.0`、`openocd 0.12.0`、`cmake 4.5.2`、`ninja 1.13.2`。
- 烧录器：板载 **CMSIS-DAP**（USB `0483:572a`，可执行 `lsusb -d 0483:` 确认），另带 CDC `/dev/ttyACM0` 串口。
- **CubeMX CLI 重新生成**：`stm32cubemx -q <script>`（脚本内 `config load <abs>.ioc` / `generate code <demo 绝对路径>` / `exit_mx`）；CLI 会把代码写到 `<目录>/Src`、`<目录>/Inc` 而非 `Core/`，需比对后拷回 `Core/Src`、`Core/Inc` 并删除临时 `Src/Inc/MXTmpFiles`。
- **编译+烧录完整说明见 [demo/BUILD_FLASH.md](demo/BUILD_FLASH.md)**。速记：
  ```bash
  cmake --build --preset Debug
  openocd -f interface/cmsis-dap.cfg -f target/stm32f4x.cfg -c "program build/Debug/demo.elf verify reset exit"
  ```

## 5. 开发约束
1. **CubeMX 保护**：修改 `Core/` 内生成文件时，代码必须写在 `/* USER CODE BEGIN ... */` 与 `/* USER CODE END ... */` 之间；不要手改 `cmake/stm32cubemx/CMakeLists.txt`。
2. **新增用户源码**：放到独立目录（如 `App/`、`Bsp/`），并在根目录 `CMakeLists.txt` 的 `target_sources` / `target_include_directories` 注册。
3. **修改前读上下文**：先读本文件，按需读目标源文件；不要为了常规修改重复遍历 `Drivers/` 或整库。
4. **验证原则**：改完代码若工具链可用，至少跑一次 `Debug` 构建并报告 Flash/RAM 占用。

## 6. 工作状态与交接记录
- **当前状态**：
  - LED 循环：亮 1s + 灭 0.5s（`USER CODE BEGIN 3`）。
  - 排查屏幕不亮：已将 "NC"(PC7) 配置为高电平输出（疑为背光脚）；供电问题已解决，但屏幕只白无画面 → 已在写时序加建立/脉宽/保持延迟再试。
  - TFT 2.4" ILI9341：**引脚已写入 `demo.ioc`，由 CubeMX 生成 `gpio.c`/`main.h` 初始化**（`MX_GPIO_Init` 完成 GPIO 配置）；`tft.c` 不再手动初始化 GPIO，仅用寄存器级操作宏（基于 `main.h` 生成的 `TFT_xx_GPIO_Port`/`TFT_xx_Pin`）。
  - 编译：Debug FLASH 8152 B / RAM 1584 B；已 openocd 烧录 Verified OK（待肉眼确认屏幕显示）。
- **待办/下一步**：
  - [x] 确认工具链与烧录器：`/usr/sbin/arm-none-eabi-gcc`、`openocd` + 板载 CMSIS-DAP
  - [x] TFT 2.4寸 ILI9341 驱动（GPIO模拟8080并行接口）
  - [x] 烧录验证程序运行（Verified OK）
  - [ ] 肉眼确认屏幕点亮并显示 "Hello"（若仍不亮，检查背光供电/接线/CubeMX 引脚一致性）
- **维护规则**：每次完成阶段性工作后，更新“当前状态/待办”，并在下方追加 1 行精简记录（格式：`YYYY-MM-DD | 做了什么 | 关键文件/验证结果`）。超过 15 条时合并旧条目或迁出到 `WORKLOG.md`。

### 工作记录
- `2026-12-22` | 初始化 `AGENTS.md`，记录 MCU/时钟/引脚/构建配置与当前环境状态 | [AGENTS.md](AGENTS.md)（未执行构建：PATH 中缺少 `arm-none-eabi-gcc`）
- `2026-12-22` | 新增 `compile_flags.txt` 与 `.clangd` 修复 `clangd` 报错 | `main.c`/`gpio.c`/`stm32f4xx_it.c`/`stm32f4xx_hal_msp.c`/`system_stm32f4xx.c` 均为 0 errors（`syscalls.c`/`sysmem.c` 仍缺 newlib 头文件，装好工具链后改用 `build/Debug/compile_commands.json`）
- `2026-12-22` | 在 `main.c` 启动后将 `LED_BZ` (`PB2`) 置高 | [main.c](demo/Core/Src/main.c)（`clangd` 0 errors；缺 `arm-none-eabi-gcc` 未编译）
- `2026-12-23` | 确认工具链/烧录器，完成 Debug 编译与 CMSIS-DAP 烧录校验；新增 `BUILD_FLASH.md` 汇总编译/烧录命令 | [BUILD_FLASH.md](demo/BUILD_FLASH.md)（FLASH 5944 B，RAM 1584 B，Verified OK）
- `2026-12-23` | 修复 LED 不闪烁：低电平后缺 `HAL_Delay`（原为拉高1s、拉低即循环→常亮）；改为 Toggle+500ms 并移入 `USER CODE BEGIN 3` | [main.c](demo/Core/Src/main.c)（FLASH 5992 B，烧录 Verified OK）
- `2026-12-23` | LED 改为亮2s/灭1s（WritePin SET+2000 / RESET+1000）| [main.c](demo/Core/Src/main.c)（FLASH 5960 B / RAM 1584 B，烧录 Verified OK）
- `2026-12-23` | LED 改为亮5s/灭2s（SET+5000 / RESET+2000）| [main.c](demo/Core/Src/main.c)（FLASH 5960 B，烧录 Verified OK）
- `2026-12-23` | LED 改为亮3s/灭0.5s（SET+3000 / RESET+500）| [main.c](demo/Core/Src/main.c)（FLASH 5960 B / RAM 1584 B，烧录 Verified OK）
- `2026-12-23` | 新增 PB1 输出（推挽/低速/初始高电平）：改 `demo.ioc` 并 CubeMX CLI 重新生成 `gpio.c`；CLI 输出到 `Src/Inc`，已同步回 `Core/` 并清理临时目录 | [demo.ioc](demo/demo.ioc) [gpio.c](demo/Core/Src/gpio.c)（FLASH 5972 B / RAM 1584 B，烧录 Verified OK）
- `2026-12-23` | 移除 PB1；PB0 配置为输出并命名 `LED_Board`（`LED_Board_Pin`/`LED_Board_GPIO_Port`）；同步 `main.h`、`gpio.c`（用户 `main.c` 无 PB1 引用无需改动）| [demo.ioc](demo/demo.ioc) [main.h](demo/Core/Inc/main.h) [gpio.c](demo/Core/Src/gpio.c)（FLASH 5960 B / RAM 1584 B，烧录 Verified OK）
- `2026-12-23` | 移除 PB0；PB2 标签由 `LED_BZ` 改为 `LED_Board`；同步 `main.c` 用户代码（`LED_Board_Pin`/`LED_Board_GPIO_Port`）、`main.h`、`gpio.c` | [demo.ioc](demo/demo.ioc) [main.c](demo/Core/Src/main.c)（FLASH 5960 B / RAM 1584 B，烧录 Verified OK）
- `2026-12-25` | LED 循环追加一次复位+200ms 延时（亮3s/灭0.5s/灭0.2s）；AGENTS.md 从 `stm32f07/demo/` 上移到 `stm32f07/` | [main.c](demo/Core/Src/main.c)（未重新编译烧录）
- `2026-12-27` | 修复 nvim 打开 main.c 报 `E518 modeline`：CubeMX 注释里的 `ex:` 被 Vim 误判为 modeline，改为 `e.g.`；另在 `~/.config/nvim/lua/plugins/clangd.lua` 覆盖 `cmd` 将 `--function-arg-placeholders` 改为 `=true`（clangd 23 要求带布尔值） | [main.c](demo/Core/Src/main.c)（Debug 构建通过 FLASH 5860 B / RAM 1584 B；`nvim --headless main.c` 无报错）

- `2026-12-27` | 新增 TFT 2.4寸 ILI9341 驱动：`Bsp/tft/tft.c` 含 GPIO 初始化、8080 时序、ILI9341 寄存器配置、5×7 ASCII 字体 + 基本绘图 API；`main.c` 启动后黑底白字显示 "Hello"；`CMakeLists.txt` 注册源文件和头文件 | [tft.c](demo/Bsp/tft/tft.c) [tft.h](demo/Bsp/tft/tft.h)（Debug FLASH 8300 B / RAM 1584 B，编译通过，已 Git push）

- `2026-12-27` | TFT 引脚写入 `demo.ioc`（PA8/PA15/PC6/PD0/PD1/PD4-PD7/PB5-PB8，SWD模式启用使 PA15 可用），CubeMX CLI 重新生成 `gpio.c`/`main.h` 并拷回 `Core/`；`tft.c` 改用生成宏、删除手动 `TFT_GPIO_Init` | [demo.ioc](demo/demo.ioc) [tft.c](demo/Bsp/tft/tft.c)（FLASH 8152 B / RAM 1584 B，openocd 烧录 Verified OK）

- `2026-12-27` | 排查屏幕全黑：PC7(NC) 疑为背光脚，demo.ioc 将其配置为 TFT_BL 高电平输出并重新生成/烧录（固件 Verified OK，待用户肉眼确认；若仍不亮需检查 VCC/GND 供电 3.3V 或 5V）| [demo.ioc](demo/demo.ioc)（FLASH 8152 B）

- `2026-12-27` | 屏幕供电问题解决后只剩白光（面板空闲=控制器未收到数据）；给 tft.c 8080 写时序加 `TFT_DelayCycles`（数据建立/ WR 低≥~24ns /保持）并烧录 | [tft.c](demo/Bsp/tft/tft.c)（FLASH 8220 B，Verified OK，待用户确认是否出画面；若仍白屏需用万用表逐线核对 CS/RS/WR/D0-D7 通断）
