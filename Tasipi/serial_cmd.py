#!/usr/bin/env python3
"""通过 1500000 8N1 串口向泰山派 RK3566 发送 shell 命令并打印输出。
用法: python3 serial_cmd.py "uname -a" [--dev /dev/ttyUSB0] [--baud 1500000] [--timeout 20]
注意: 若之前用别的波特率探测过，先发送 Ctrl+C 清掉板端残留输入。
"""
import argparse, os, select, subprocess, time

def drain(fd, secs):
    out = b''
    t = time.time()
    while time.time() - t < secs:
        r, _, _ = select.select([fd], [], [], 0.05)
        if r:
            try: out += os.read(fd, 8192)
            except BlockingIOError: pass
    return out

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd')
    ap.add_argument('--dev', default='/dev/ttyUSB0')
    ap.add_argument('--baud', default='1500000')
    ap.add_argument('--timeout', type=float, default=20)
    a = ap.parse_args()
    subprocess.run(['stty', '-F', a.dev, a.baud, 'raw', '-echo', '-crtscts', '-ixon', '-ixoff', 'clocal'], check=True)
    fd = os.open(a.dev, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    os.write(fd, b'\x03'); drain(fd, 0.3)
    marker = '__DONE_%d__' % os.getpid()
    os.write(fd, (a.cmd + '; echo ' + marker + '\r').encode())
    buf = b''; t = time.time()
    while time.time() - t < a.timeout:
        r, _, _ = select.select([fd], [], [], 0.1)
        if r:
            try: buf += os.read(fd, 8192)
            except BlockingIOError: pass
        if buf.count(marker.encode()) >= 2:
            break
    buf += drain(fd, 0.2)
    os.close(fd)
    txt = buf.decode('utf-8', 'replace')
    lines = txt.splitlines()
    if lines and a.cmd[:16] in lines[0]:
        lines = lines[1:]
    print('\n'.join(lines))

if __name__ == '__main__':
    main()
