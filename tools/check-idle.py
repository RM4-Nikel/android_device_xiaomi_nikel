#!/usr/bin/env python3
"""Read Nikel Pie idle and discharge counters without changing battery state."""
import argparse
import hashlib
import re
import subprocess
from datetime import datetime, timedelta


def shell(command):
    return subprocess.check_output(
        ['adb', '-s', args.serial, 'shell', command], timeout=60,
        encoding='utf-8', errors='replace')


def timeline(history):
    anchor = None
    awake = screen = False
    charge = voltage = None
    for line in history.splitlines():
        match = re.match(r'\s*(\+\S+|0) \(\d+\) (.*)', line)
        if not match:
            continue
        elapsed = timedelta(milliseconds=sum(
            int(v) * {'ms': 1, 's': 1000, 'm': 60000, 'h': 3600000, 'd': 86400000}[unit]
            for v, unit in re.findall(r'(\d+)(ms|s|m|h|d)', match[1])))
        text = match[2]
        if 'TIME:' in text:
            anchor = datetime.strptime(text.split('TIME: ')[1][:19],
                                       '%Y-%m-%d-%H-%M-%S') - elapsed
        if not anchor or not text[:3].isdigit():
            continue
        for sign, flag in re.findall(r'([+-])(screen|running)\b', text):
            if flag == 'screen':
                screen = sign == '+'
            else:
                awake = sign == '+'
        for key, value in re.findall(r'\b(volt|charge)=(\d+)', text):
            if key == 'charge':
                charge = int(value)
            else:
                voltage = int(value)
        yield anchor + elapsed, int(text[:3]), charge, voltage, awake, screen


def report_window(history, start, end):
    rows = list(timeline(history))
    if not rows or not rows[0][0] <= start < end <= rows[-1][0]:
        raise SystemExit('Requested window outside recorded history')
    first = last = None
    active = lit = resumes = 0
    for row, after in zip(rows, rows[1:]):
        left, right = max(row[0], start), min(after[0], end)
        if right <= left:
            continue
        if first is None:
            first = row
        last = row
        seconds = (right - left).total_seconds()
        active += seconds * row[4]
        lit += seconds * row[5]
        resumes += int(not row[4] and after[4] and after[0] < end)
    print('Last observation at each boundary (device time, %, estimated mAh, mV)')
    for sample in (first, last):
        print(*sample[:4])
    print('CPU awake seconds %.1f, screen-on seconds %.1f, resumes %d' %
          (active, lit, resumes))


def main():
    if shell('getprop ro.product.device').strip() != 'nikel':
        raise SystemExit('Expected nikel')
    if args.window:
        report_window(shell('dumpsys batterystats --history'), *args.window)
    for cmd, pattern in [
        ('dumpsys battery', r'^  (level|voltage|Charge counter|USB powered):'),
        ('dumpsys deviceidle', r'^  m(MotionSensor|UseSampledMotion|State|DeepEnabled|Charging)='),
        ('dumpsys batterystats', r'^\s*(Time on battery|Idle mode (light|full)|Cellular (kernel active|Sleep|Idle|Rx|Tx) time|Start clock time)'),
        ('cat /proc/mt_pmic/dump_ldo_status', r'RG_INT_STATUS_.* times: [1-9]'),
        ('dumpsys wifi', r'PnoScanListener onFailure: reason: -3 description: not supported'),
    ]:
        lines = [s.strip() for s in shell(cmd).splitlines() if re.search(pattern, s)]
        if cmd == 'dumpsys wifi':
            print('Unsupported PNO entries in retained log', len(lines))
        else:
            print(*lines, sep='\n')
    alarm = shell('dumpsys alarm').splitlines()
    for i, line in enumerate(alarm):
        if i and '*walarm*:WifiConnectivityManager Restart Scan' in line:
            print('Wi-Fi restart alarm', alarm[i-1].strip())
            break
    profile = bytes.fromhex(shell('cat /sys/bus/i2c/drivers/CW2015/1-0062/boot_profile'))
    if len(profile) != 64:
        raise SystemExit('Incomplete CW2015 boot snapshot')
    print('CW2015 profile SHA256', hashlib.sha256(profile).hexdigest())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('serial')
    parser.add_argument('--window', nargs=2, type=datetime.fromisoformat,
                        metavar=('START', 'END'), help='Device times YYYY-MM-DDTHH:MM')
    args = parser.parse_args()
    main()
