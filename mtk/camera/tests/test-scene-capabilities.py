#!/usr/bin/env python3
"""Exercise the actual Camera2 scene-capability builder with API2 metadata."""
from pathlib import Path
import subprocess,tempfile,sys
root=Path(__file__).resolve().parents[6]
p=Path(sys.argv[1]) if len(sys.argv)>1 else root/'frameworks/ex/camera2/portability/src/com/android/ex/camera2/portability/AndroidCamera2Capabilities.java'
s=p.read_text();a=s.index('    private void buildSceneModes(CameraCharacteristics p)');j=s.index('{',a);i=j+1;depth=1
while depth:
 depth+=(s[i]=='{')-(s[i]=='}');i+=1
body=s[a:i]
code='''import java.util.*;
public class SceneCapabilitiesCheck {
static final String CONTROL_AVAILABLE_MODES="controls",CONTROL_AVAILABLE_SCENE_MODES="scenes";
static final int CONTROL_MODE_AUTO=1;
enum SceneMode {AUTO,HDR}
Set<SceneMode> mSupportedSceneModes=new HashSet<>();
static SceneMode sceneModeFromInt(int mode){return mode==18?SceneMode.HDR:mode==0?SceneMode.AUTO:null;}
static class CameraCharacteristics {int[] controls,scenes;CameraCharacteristics(int[]c,int[]s){controls=c;scenes=s;}int[]get(String key){return key.equals("controls")?controls:scenes;}}
'''+body+'''
static void check(int[]controls,int[]scenes,boolean auto,boolean hdr){SceneCapabilitiesCheck c=new SceneCapabilitiesCheck();c.buildSceneModes(new CameraCharacteristics(controls,scenes));if(c.mSupportedSceneModes.contains(SceneMode.AUTO)!=auto||c.mSupportedSceneModes.contains(SceneMode.HDR)!=hdr)throw new AssertionError(c.mSupportedSceneModes.toString());}
public static void main(String[]args){check(new int[]{1,2},new int[]{18},true,true);check(new int[]{1},new int[]{0},true,false);check(new int[]{1},null,true,false);check(new int[]{2},new int[]{18},false,true);check(null,new int[]{18},false,true);check(null,null,false,false);check(new int[]{1,2,1},new int[]{18,18},true,true);}
}
'''
jdk=Path('/usr/lib/jvm/java-8-openjdk-amd64/bin')
with tempfile.TemporaryDirectory(prefix='nikel-scene-caps-') as d:
 p=Path(d)/'SceneCapabilitiesCheck.java';p.write_text(code);subprocess.run([str(jdk/'javac'),str(p)],check=True);subprocess.run([str(jdk/'java'),'-cp',d,'SceneCapabilitiesCheck'],check=True)
print('PASS: actual Camera2 capability builder; AUTO control separate from scene list, HDR, absent metadata and no invented AUTO')
