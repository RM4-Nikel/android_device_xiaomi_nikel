package org.nikel.audioprobe;
import android.content.*;
import android.media.*;
import android.util.Log;
public class Probe extends BroadcastReceiver {
 public void onReceive(final Context c,Intent i) {
  final PendingResult pending=goAsync(); final String phase=i.getStringExtra("phase");
  new Thread(new Runnable(){public void run(){try {
   if("record".equals(phase)) record(); else if("ringtone".equals(phase)) ring(c); else tone("ringstream".equals(phase)?AudioManager.STREAM_RING:AudioManager.STREAM_MUSIC);
  } catch(Exception e){Log.e("NikelAudioProbe","FAIL "+phase,e);} finally {pending.finish();}}}).start();
 }
 static void ring(Context c)throws Exception{Ringtone r=RingtoneManager.getRingtone(c,RingtoneManager.getDefaultUri(RingtoneManager.TYPE_RINGTONE));if(r==null)throw new Exception("no ringtone");try{r.setStreamType(AudioManager.STREAM_RING);r.play();Log.i("NikelAudioProbe","RINGTONE_START playing="+r.isPlaying());Thread.sleep(7000);Log.i("NikelAudioProbe","RINGTONE_END playing="+r.isPlaying());}finally{r.stop();}}
 static void play(short[] data,int stream) throws Exception {
  int size=Math.max(AudioTrack.getMinBufferSize(16000,AudioFormat.CHANNEL_OUT_MONO,AudioFormat.ENCODING_PCM_16BIT),8192);
  AudioTrack t=new AudioTrack(stream,16000,AudioFormat.CHANNEL_OUT_MONO,AudioFormat.ENCODING_PCM_16BIT,size,AudioTrack.MODE_STREAM);
  try {if(t.getState()!=AudioTrack.STATE_INITIALIZED) throw new Exception("track init");
   t.setStereoVolume(0.35f,0.35f);t.play();int n=0;
   while(n<data.length){int x=t.write(data,n,Math.min(4096,data.length-n));if(x<=0)throw new Exception("track write "+x);n+=x;}
   Thread.sleep(400);Log.i("NikelAudioProbe","PLAYBACK samples="+n+" head="+t.getPlaybackHeadPosition()+" session="+t.getAudioSessionId());t.stop();
  }finally{t.release();}
 }
 static void tone(int stream)throws Exception {short[] data=new short[16000*6];for(int k=0;k<data.length;k++)data[k]=(short)(7000*Math.sin(2*Math.PI*440*k/16000));Log.i("NikelAudioProbe","TONE_START");play(data,stream);Log.i("NikelAudioProbe","TONE_DONE");}
 static void record()throws Exception {
  int size=Math.max(AudioRecord.getMinBufferSize(16000,AudioFormat.CHANNEL_IN_MONO,AudioFormat.ENCODING_PCM_16BIT),8192);
  AudioRecord r=new AudioRecord(MediaRecorder.AudioSource.MIC,16000,AudioFormat.CHANNEL_IN_MONO,AudioFormat.ENCODING_PCM_16BIT,size);
  short[] data=new short[16000*16];int n=0;long sum=0;int peak=0;
  try {if(r.getState()!=AudioRecord.STATE_INITIALIZED)throw new Exception("record init");r.startRecording();Log.i("NikelAudioProbe","RECORD_START");
   while(n<data.length){int x=r.read(data,n,Math.min(4096,data.length-n));if(x<=0)throw new Exception("record read "+x);n+=x;}r.stop();
  }finally{r.release();}
  for(int sec=0;sec<16;sec++){long ss=0;int pk=0;for(int j=sec*16000;j<(sec+1)*16000;j++){int v=Math.abs((int)data[j]);pk=Math.max(pk,v);ss+=(long)data[j]*data[j];}Log.i("NikelAudioProbe","SECOND "+sec+" peak="+pk+" rms="+Math.sqrt((double)ss/16000));}
  for(short x:data){int v=Math.abs((int)x);peak=Math.max(peak,v);sum+=(long)x*x;}
  Log.i("NikelAudioProbe","RECORD_DONE samples="+n+" peak="+peak+" rms="+Math.sqrt((double)sum/data.length));
  Thread.sleep(500);play(data,AudioManager.STREAM_MUSIC);Log.i("NikelAudioProbe","RECORD_REPLAY_DONE");
 }
}
