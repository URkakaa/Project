# AGENTS.md — Tasipi（立创·泰山派 RK3566 串口调试）

> 每次进本目录先读本文件。仓库根 `/home/kakaa/Desktop/Project`（git，remote `git@github.com:URkakaa/Project.git`，分支 main）。

## 1. 已识别的开发板（2026-12-23）
- 型号：`lckfb tspi V10 Board`（立创·泰山派），compatible `lckfb,tspi-v10` + `rockchip,rk3566`
- SoC：Rockchip RK3566，4×Cortex-A55（aarch64）；内存 1.9Gi（2GB 版）
- 系统：Ubuntu 20.04.6 LTS (Focal)，BUILD_INFO `root@lckfb Thu 30 Nov 2023 07:52:00 PM CST`
- 内核：`4.19.232 #5 SMP Fri Sep 15 09:24:37 UTC 2023`（Linaro GCC 6.3.1），hostname `localhost.localdomain`
- 启动参数：`storagemedia=sd androidboot.storagemedia=sd androidboot.mode=normal ... earlycon=uart8250,mmio32,0xfe660000 console=ttyFIQ0 root=PARTUUID=614e0000-0000`
- 控制台：`ttyFIQ0`，`serial-getty@ttyS2` inactive；shell 自动 root 登录（提示符 `root@localhost:~#`）
- 存储：eMMC `mmcblk0` 14.6G（p6 6G 挂 `/`，p8 8.3G 挂 `/userdata`）；SD `mmcblk1` 14.6G（p7 128M 挂 `/oem`）
- 网络：`eth0` DOWN，`wlan0` DORMANT

## 2. 串口连接与操作
- 设备：`/dev/ttyUSB0` = CH340 USB-TTL（1a86:7523，ch341-uart，by-id `usb-1a86_USB_Serial-if00-port0`）
- **波特率 1500000 8N1**，raw、无流控；`/dev/ttyS0-3` 为 serial8250 type=0（未使用），无 ttyACM。
- 权限：kakaa 已加入 `uucp` 组；另建 `/etc/udev/rules.d/99-ttyusb-uaccess.rules`（`KERNEL=="ttyUSB[0-9]*", SUBSYSTEM=="tty", TAG+="uaccess"`）重插自动授权（已实测重插后生效）。
- 快捷工具：`python3 Tasipi/serial_cmd.py "命令"`（1500000，先发 Ctrl+C 清残留，命令以 `\r` 结尾并用 marker 判断结束）。
- 注意：若用错误波特率写过数据，板端命令行会混入乱码，务必先 Ctrl+C/回车清行；探测波特率时静默无回显是正常（板端只会回显提示符）。

## 3. 修改记录
- 2026-12-23：新建 AGENTS.md；记录首次串口静默排查（14 种波特率、DTR/RTS 复位、break 均无数据）及权限修复。
- 2026-12-23：重插 CH340（17:52:33 重新枚举）后加 udev uaccess 规则；1500000 收到 root 提示符，识别为立创泰山派 RK3566 V10（Ubuntu 20.04.6 / kernel 4.19.232）；新增 `serial_cmd.py` 并测试通过（id/uptime）。
