#!/usr/bin/env python3
"""Run on an unlocked test Nikel with Jelly in a fresh process. Requires Pillow and adb.
Usage: python3 check-jelly.py SERIAL. Opens a private local page and sends Home/trim.
No screenshots are saved. Does not change WebView flags or clear application data.
"""
import sys
import subprocess as sp
import threading
import time
from io import BytesIO
from PIL import Image
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

import re


page = '''<!doctype html><meta name=viewport content="width=device-width"><title>Nikel GPU test</title>
<style>body{margin:0;background:#092f4c;color:#fff;font:22px sans-serif}h2{padding:14px}canvas{width:100%;display:block}section{height:60vh;background:linear-gradient(#092f4c,#119389);padding:20px}</style><h2>Nikel / Jelly</h2><canvas width=1024 height=960></canvas><script>
let c=document.querySelector('canvas').getContext('2d');function draw(t){c.fillStyle='#092f4c';c.fillRect(0,0,1024,960);for(let i=0;i<20;i++){c.fillStyle='hsl('+(160+3*i)+',75%,60%)';c.fillRect(320+260*Math.sin(t/600+i/4),48*i,340,32)}requestAnimationFrame(draw)}draw(0)</script><section>01</section><section>02</section>'''
js = """;let start=performance.now(),last=start,n=0,drops=0;
function meter(t){
 if(t-start>=1000){n++;if(t-last>25)drops++}
 last=t
 if(t-start<7000)requestAnimationFrame(meter);
 else fetch('/result/'+n+'/'+drops+'/'+Math.round(t-start))
}
requestAnimationFrame(meter)
"""


class Handler(BaseHTTPRequestHandler):

    def do_GET(self):
        if re.fullmatch('/result/[0-9]+/[0-9]+/[0-9]+', self.path):
            results.append(self.path)
            self.send_response(204)
            self.end_headers()
            return
        if self.path != '/test':
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header('Content-Type', 'text/html')
        self.send_header('Cache-Control', 'no-store')
        self.end_headers()
        self.wfile.write(page.replace('</script>', js + '</script>').encode())

    def log_message(self, *a):
        pass

def frame():
    focus = sp.check_output(adb + ['shell', 'dumpsys window windows|grep mCurrentFocus'])
    if b'org.lineageos.jelly' not in focus:
        raise RuntimeError('Jelly lost focus')
    im = Image.open(BytesIO(sp.check_output(adb + ['exec-out', 'screencap', '-p']))).convert('RGB')
    w, h = im.size
    pix = im.crop((0, h // 4, w, h * 3 // 4)).resize((96, 72))
    return {i for i, (r, g, b) in enumerate(pix.getdata()) if g > 150 and b > 135 and (r < 120)}


def shell(cmd):
    return sp.check_output(adb + ['shell', cmd], text=True, timeout=35).strip()


def stats(label):
    dump = shell('dumpsys gfxinfo ' + pkg)
    print(label, *[line for line in dump.splitlines() if line.startswith(
        ('Total frames rendered:', 'Janky frames:', '50th percentile:', '90th percentile:'))][:4])


def run():
    since = shell('date "+%m-%d %H:%M:%S.000"')
    shell('am start -W -a android.intent.action.VIEW -n ' + pkg +
          '/.MainActivity --ez extra_incognito true -d http://127.0.0.1:18461/test')
    pid = shell('pidof ' + pkg)
    time.sleep(10)
    a, b = frame(), frame()
    print('Canvas pixels', len(a), len(b), 'changed', len(a ^ b), results)
    stats('Animation')
    shell('dumpsys gfxinfo ' + pkg + ' reset >/dev/null; for i in 1 2 3; do '
          'dumpsys window windows|grep mCurrentFocus|grep -q org.lineageos.jelly || exit 1; '
          'input swipe 500 1430 500 430 430; input swipe 500 430 500 1430 430; done')
    stats('Scroll')
    shell('input keyevent HOME; sleep 1; am send-trim-memory ' + pkg + ' HIDDEN; sleep 2')
    faults = shell("logcat -d -b all -T '" + since + "' | grep -Eic "
                   "'JOB_READ_FAULT|Unhandled Page fault|GL_OUT_OF_MEMORY|GPU fault|"
                   "gles_state_set_error_internal|SharedContextState context lost|Fatal signal' || true")
    if faults != '0' or not pid or shell('pidof ' + pkg) != pid:
        raise RuntimeError('GPU fault or process change, discard timing')
    if not results or min(len(a), len(b)) < 900 or len(a ^ b) < 90:
        raise RuntimeError('Incomplete or static canvas, discard timing')


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit('Pass the Nikel ADB serial')
    adb = ['adb', '-s', sys.argv[1]]
    pkg = 'org.lineageos.jelly'
    results = []
    if (shell('getprop ro.product.device') != 'nikel' or
            'screen_locked=false' not in shell('dumpsys usb | grep screen_locked')):
        sys.exit('An unlocked Nikel is required')
    port = 'tcp:18461'
    with ThreadingHTTPServer(('127.0.0.1', 18461), Handler) as server:
        sp.check_call(adb + ['reverse', '--no-rebind', port, port])
        try:
            threading.Thread(target=server.serve_forever, daemon=True).start()
            run()
        finally:
            server.shutdown()
            sp.run(adb + ['reverse', '--remove', port], check=True)
