#!/usr/bin/env python3
"""Host-only GPS contract tests. Uses no ADB and sends no daemon commands."""
from pathlib import Path
import ctypes as C
import json
import struct
import subprocess
import tempfile

hal=Path(__file__).resolve().parents[1]
root=hal.parents[5]
with tempfile.TemporaryDirectory(prefix='nikel-gps-test-') as tmp:
    tmp=Path(tmp);(tmp/'cutils').mkdir()
    (tmp/'cutils/log.h').write_text('#define ALOGE(...) ((void)0)\n#define ALOGD(...) ((void)0)\n#define ALOGW(...) ((void)0)\n')
    (tmp/'cutils/sockets.h').write_text('')
    common=['gcc','-std=gnu11','-Wall','-Wextra','-Werror','-Wno-unused-parameter','-Wno-unused-function','-D__unused=__attribute__((unused))',
            '-I'+str(tmp),'-I'+str(hal/'inc'),'-I'+str(root/'hardware/libhardware/include'),'-I'+str(root/'system/core/include')]
    sources=[str(hal/'src'/name) for name in ['data_coder.c','hal2mnl_interface.c','nikel_mnl_decode.c','nikel_gps_adapter.c']]+[str(hal/'tests/test-contract.c')]
    subprocess.run(common+['-fsanitize=address,undefined','-fno-omit-frame-pointer','-g']+sources+['-o',str(tmp/'test')],check=True)
    subprocess.run([str(tmp/'test')],check=True)
    subprocess.run(common+['-shared','-fPIC']+sources+['-o',str(tmp/'test.so')],check=True)
    lib=C.CDLL(str(tmp/'test.so'));lib.test_packet.restype=C.POINTER(C.c_ubyte)
    # Independent little-endian golden frames, not built through the C codec.
    i=lambda v:struct.pack('<i',v)
    string=lambda s:b'\0' if s is None else b'\1'+i(len(s)+1)+s+b'\0'
    cases=[
      ('hal2mnl_hal_reboot',[],b''),('hal2mnl_gps_init',[],b''),('hal2mnl_gps_start',[],b''),
      ('hal2mnl_gps_stop',[],b''),('hal2mnl_gps_cleanup',[],b''),
      ('hal2mnl_gps_inject_time',[C.c_longlong(1234567890123),C.c_longlong(12345),C.c_int(50)],struct.pack('<qqi',1234567890123,12345,50)),
      ('hal2mnl_gps_inject_location',[C.c_double(12.5),C.c_double(-45.25),C.c_float(3.5)],struct.pack('<ddf',12.5,-45.25,3.5)),
      ('hal2mnl_gps_delete_aiding_data',[0x2000],i(0x2000)),
      ('hal2mnl_gps_set_position_mode',[1,0,2000,5,10],struct.pack('<5i',1,0,2000,5,10)),
      ('hal2mnl_data_conn_open',[b'test'],string(b'test')),
      ('hal2mnl_data_conn_open_with_apn_ip_type',[b'test',3],string(b'test')+i(3)),
      ('hal2mnl_data_conn_closed',[],b''),('hal2mnl_data_conn_failed',[],b''),
      ('hal2mnl_set_server',[1,b'example.invalid',7275],i(1)+string(b'example.invalid')+i(7275)),
      ('hal2mnl_set_ref_location',[1,123,45,678,901],struct.pack('<5i',1,123,45,678,901)),
      ('hal2mnl_set_id',[1,b'synthetic-id'],i(1)+string(b'synthetic-id')),
      ('hal2mnl_ni_message',[b'\x00\xff\x01',3],i(3)+b'\x00\xff\x01'),
      ('hal2mnl_ni_respond',[42,2],i(42)+i(2)),
      ('hal2mnl_update_network_state',[1,0,0,b'test'],i(1)+i(0)+i(0)+string(b'test')),
      ('hal2mnl_update_network_availability',[1,b'test'],i(1)+string(b'test')),
      ('hal2mnl_set_gps_measurement',[1],i(1)),('hal2mnl_set_gps_navigation',[0],i(0))]
    proof=json.loads((hal/'stock-protocol.json').read_text())['outgoing']
    for name,args,payload in cases:
        expected=i(proof[name]['version'])+i(proof[name]['command'])+payload
        ret=getattr(lib,name)(*args)
        assert ret==len(expected),(name,ret,len(expected))
        assert bytes(lib.test_packet()[:lib.test_length()])==expected,name
    before=lib.test_calls()
    assert lib.hal2mnl_ni_message(b'x',-1)<0
    assert lib.hal2mnl_data_conn_open(b'x'*16384)<0
    assert lib.test_calls()==before
    print('PASS all 22 stock command headers/golden payloads; oversize requests not sent')

    lifecycle_sources=sources[:-1]+[str(hal/'src'/name) for name in ['gpshal.c','gpsinf.c','agpsinf.c']]+[str(hal/'tests/test-lifecycle.c')]
    subprocess.run(common+['-pthread','-fsanitize=address,undefined','-fno-omit-frame-pointer','-g']+lifecycle_sources+['-o',str(tmp/'lifecycle')],check=True)
    subprocess.run([str(tmp/'lifecycle')],check=True)

    subprocess.run(common+['-pthread','-fsanitize=address,undefined','-fno-omit-frame-pointer','-g',str(hal/'src/mtk_lbs_utility.c'),str(hal/'tests/test-transport.c'),'-o',str(tmp/'transport')],check=True)
    subprocess.run([str(tmp/'transport')],check=True)
