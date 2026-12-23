# AGENTS.md — Tasipi（Linux 开发板串口调试）

> 每次进本目录先读本文件。仓库根 `/home/kakaa/Desktop/Project`（git，remote origin `git@github.com:URkakaa/Project.git`，分支 main）。

## 1. 环境与现状
- 本机 Arch Linux（KDE Wayland）；cwd `/home/kakaa/Desktop/Project/Tasipi`。
- 当前唯一串口：`/dev/ttyUSB0` = CH340 USB-TTL（1a86:7523，驱动 ch341-uart，by-id `usb-1a86_USB_Serial-if00-port0`，USB 路径 3-3.1，17:40:17 接入）。
- `/dev/ttyS0-3` 均为 serial8250 type=0（未使用）；无 `/dev/ttyACM*`。
- 串口访问权限：默认 `root:uucp`，kakaa 原先不在 uucp 组。已用 `pkexec` 执行 `usermod -aG uucp kakaa` 并 `setfacl -m u:kakaa:rw /dev/ttyUSB0`；重新登录后组权限生效，ACL 重插设备后失效需重设。

## 2. 串口探测记录（2026-12-23）
- 已试波特率 115200/1500000/921600/460800/230400/1000000/3000000/57600/38400/19200/9600/4800/2400/1200，raw 8N1、`-crtscts -ixon -ixoff clocal`，发 `\r\n`、break、DTR/RTS 复位组合，均无任何回显。
- TIOCMGET 仅 DTR/RTS 置位（CTS/DSR/CD/RI 为 0）。端口无进程占用。
- 结论：CH340 正常注册但线路完全静默；待开发板上电/复位后抓启动日志确认板型（115200 优先，其次 1500000）。

## 3. 修改记录
- 2026-12-23：新建本 AGENTS.md，记录串口设备/权限处理/探测结果与后续监听计划。
