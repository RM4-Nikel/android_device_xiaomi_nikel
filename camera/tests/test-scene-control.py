#!/usr/bin/env python3
"""Compile the real Camera2 scene setter and verify control-mode transitions."""
from pathlib import Path
import subprocess,tempfile,re,sys
root=Path(__file__).resolve().parents[5]
p=Path(sys.argv[1]) if len(sys.argv)>1 else root/'frameworks/ex/camera2/portability/src/com/android/ex/camera2/portability/AndroidCamera2Settings.java'
s=p.read_text();a=s.index('    private void updateRequestSceneMode()');j=s.index('{',a);i=j+1;depth=1
while depth:
 depth+=(s[i]=='{')-(s[i]=='}');i+=1
body=s[a:i];cases=re.findall(r'case (\w+):',body)
constants=sorted(set(re.findall(r'CONTROL_SCENE_MODE_\w+',body)))
code='''import java.util.*;
public class SceneControlCheck {
static final String TAG="test",CONTROL_SCENE_MODE="scene",CONTROL_MODE="control";
static final int CONTROL_MODE_AUTO=1,CONTROL_MODE_USE_SCENE_MODE=2;
static class Log {static void w(String t,String s){}}
enum SceneMode {'''+','.join(cases+['NO_SCENE_MODE'])+'''}
SceneMode mCurrentSceneMode;
static class RequestSettings {Map<String,Integer> values=new HashMap<>();void set(String key,Integer value){values.put(key,value);}}
RequestSettings mRequestSettings=new RequestSettings();
'''
for i,n in enumerate(constants):
 code+='static final int '+n+'='+str(0 if n.endswith('_DISABLED') else 18 if n.endswith('_HDR') else 100+i)+';\n'
code+=body+'''
void check(SceneMode scene,boolean enabled){mCurrentSceneMode=scene;updateRequestSceneMode();Integer control=mRequestSettings.values.get(CONTROL_MODE);if(control==null||control!=(enabled?CONTROL_MODE_USE_SCENE_MODE:CONTROL_MODE_AUTO))throw new AssertionError("control for "+scene+": "+control);if(enabled&&mRequestSettings.values.get(CONTROL_SCENE_MODE)==null)throw new AssertionError("missing scene");}
public static void main(String[]args){SceneControlCheck t=new SceneControlCheck();t.check(SceneMode.HDR,true);if(t.mRequestSettings.values.get(CONTROL_SCENE_MODE)!=CONTROL_SCENE_MODE_HDR)throw new AssertionError("HDR");t.check(SceneMode.AUTO,false);for(SceneMode s:SceneMode.values())t.check(s,s!=SceneMode.AUTO&&s!=SceneMode.NO_SCENE_MODE);t.check(null,false);t.check(SceneMode.HDR,true);t.check(SceneMode.AUTO,false);}
}
'''
jdk=Path('/usr/lib/jvm/java-8-openjdk-amd64/bin')
with tempfile.TemporaryDirectory(prefix='nikel-scene-') as d:
 p=Path(d)/'SceneControlCheck.java';p.write_text(code);subprocess.run([str(jdk/'javac'),str(p)],check=True);subprocess.run([str(jdk/'java'),'-cp',d,'SceneControlCheck'],check=True)
print('PASS: actual Camera2 scene method; HDR-on/off, all mapped scenes, unknown/null and repeated transitions')
