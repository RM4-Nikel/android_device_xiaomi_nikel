#!/usr/bin/env python3
"""Build a separate diagnostic APK with the prepared CM13 tools; never install."""
from pathlib import Path
import sys,subprocess,os,zipfile
root=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve();out.mkdir(parents=True,exist_ok=True)
src=Path(__file__).resolve().parent;host=root/'out-nikel-alps/host/linux-x86';java=Path('/usr/lib/jvm/java-8-openjdk-amd64');sdk=root/'prebuilts/sdk/23/android.jar';env=dict(os.environ,JAVA_HOME=str(java),PATH=str(java/'bin')+':'+os.environ['PATH'])
classes=out/'classes';classes.mkdir(exist_ok=True)
def run(args):subprocess.run([str(x) for x in args],check=True,env=env)
run([java/'bin/javac','-source','1.7','-target','1.7','-bootclasspath',sdk,'-d',classes,src/'ModeProbe.java'])
run([host/'bin/dx','--dex','--output='+str(out/'classes.dex'),classes])
run([host/'bin/aapt','package','-f','-M',src/'AndroidManifest.xml','-I',sdk,'-F',out/'unsigned.apk'])
with zipfile.ZipFile(out/'unsigned.apk','a') as z:z.write(out/'classes.dex','classes.dex')
run([java/'bin/java','-Djava.library.path='+str(host/'lib64'),'-jar',host/'framework/signapk.jar',root/'build/target/product/security/testkey.x509.pem',root/'build/target/product/security/testkey.pk8',out/'unsigned.apk',out/'modes.apk'])
print(out/'modes.apk')
