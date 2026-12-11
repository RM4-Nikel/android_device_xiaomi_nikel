#!/usr/bin/env python3
"""Test the actual CameraUtil Java method against fps and millifps inputs."""
from pathlib import Path
import subprocess, sys, tempfile
s=Path(sys.argv[1]).read_text()
start=s.index('    public static int[] getPhotoPreviewFpsRange(List<int[]> frameRates)')
a=s.index('{',start); depth=1; end=a+1
while depth:
    if s[end]=='{': depth+=1
    elif s[end]=='}': depth-=1
    end+=1
method=s[start:end]
code="""import java.util.*;
public class FpsTest {
 static final int MAX_PREVIEW_FPS_TIMES_1000=400000,PREFERRED_PREVIEW_FPS_TIMES_1000=30000;
 static final Object TAG=null; static class Log {static void e(Object t,String s){}}
"""+method+"""
 static void check(int[][] input,int[] expected) {
  int[] out=getPhotoPreviewFpsRange(Arrays.asList(input));
  if(!Arrays.equals(out,expected))throw new AssertionError(Arrays.toString(out));
 }
 public static void main(String[] args) {
  check(new int[][]{{15,15},{24,24},{5,30},{30,30}},new int[]{5,30});
  check(new int[][]{{15000,15000},{5000,30000},{30000,30000}},new int[]{5000,30000});
  check(new int[][]{{15,30},{15,60},{30,30}},new int[]{15,60});
  check(new int[][]{{30,30}},new int[]{30,30});
  if(getPhotoPreviewFpsRange(Collections.<int[]>emptyList())!=null)throw new AssertionError();
  System.out.println("Camera1 millifps and Camera2 fps range cases passed");
 }}"""
with tempfile.TemporaryDirectory() as tmp:
    p=Path(tmp); (p/'FpsTest.java').write_text(code)
    subprocess.run(['javac',str(p/'FpsTest.java')],check=True)
    subprocess.run(['java','-cp',tmp,'FpsTest'],check=True)
