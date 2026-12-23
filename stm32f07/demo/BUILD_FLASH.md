# 编译与烧录（STM32F407VGT6 / demo）

工作目录：`stm32f07/demo`

## 环境
- 编译器：`arm-none-eabi-gcc` 16.2.0（Arch `arm-none-eabi-gcc` 包，`/usr/sbin/arm-none-eabi-gcc`）
- 构建：`cmake` + `ninja`
- 烧录：`openocd` 0.12.0，调试器为板载 CMSIS-DAP（USB `0483:572a`，同时提供 `/dev/ttyACM0` CDC 串口）

## 编译
```bash
cd stm32f07/demo
cmake --preset Debug && cmake --build --preset Debug     # 产物 build/Debug/demo.elf
# 或
cmake --preset Release && cmake --build --preset Release # 产物 build/Release/demo.elf
```
清理重建：`rm -rf build/Debug && cmake --preset Debug && cmake --build --preset Debug`

## 烧录（SWD + CMSIS-DAP + OpenOCD）
```bash
cd stm32f07/demo
openocd -f interface/cmsis-dap.cfg -f target/stm32f4x.cfg \
  -c "program build/Debug/demo.elf verify reset exit"
```
- `verify` 校验，`reset` 烧完复位运行，`exit` 退出。
- 只检查连接/芯片：`openocd -f interface/cmsis-dap.cfg -f target/stm32f4x.cfg -c "init; reset halt; flash probe 0; shutdown"`
- 若用 ELF 之外的 `.bin`：`-c "program build/Debug/demo.bin 0x08000000 verify reset exit"`

## 一键编译+烧录
```bash
cd stm32f07/demo && cmake --build --preset Debug && \
openocd -f interface/cmsis-dap.cfg -f target/stm32f4x.cfg \
  -c "program build/Debug/demo.elf verify reset exit"
```

## 实测结果（2026-12-23）
- Debug 构建：FLASH 5944 B (0.57%)，RAM 1584 B (1.21%)，CCMRAM 0 B。
- 烧录：`** Verified OK **`，`device id = 0x101f6413`（STM32F405/407），flash 1024 KiB。
- 本机无 `st-flash`/`JLinkExe`/`pyocd`/`dfu-util`；用户不在 `uucp` 组，但设备带 uaccess ACL，普通用户可直接访问 `/dev/ttyACM0` 与 CMSIS-DAP。
