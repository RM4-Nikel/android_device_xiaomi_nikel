package org.nikel.cameraprobe;
import android.app.Activity;
import android.os.*;
import android.hardware.Camera;
import android.media.*;
import android.view.*;
import android.widget.*;
import android.util.Log;
import java.io.*;
import java.util.*;
import org.json.*;
@SuppressWarnings("deprecation")
public class Probe extends Activity implements SurfaceHolder.Callback {
 private Camera camera; private MediaRecorder recorder; private SurfaceView surface;
 private Handler handler=new Handler(); private JSONObject result=new JSONObject();
 private boolean photoStarted=false; private int cameraId,frames=0; private String mode; private long started; private boolean done=false;
 private double mean=0,variance=0; private File output; private int videoW,videoH;
 public void onCreate(Bundle b){super.onCreate(b);getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);cameraId=getIntent().getIntExtra("camera",0);mode=getIntent().getStringExtra("mode");if(mode==null)mode="photo";
  FrameLayout layout=new FrameLayout(this);surface=new SurfaceView(this);layout.addView(surface);TextView label=new TextView(this);label.setText("Nikel camera "+cameraId+" / "+mode);label.setTextColor(0xffffffff);label.setBackgroundColor(0x99000000);layout.addView(label);setContentView(layout);surface.getHolder().addCallback(this);started=SystemClock.elapsedRealtime();put("camera",cameraId);put("mode",mode);handler.postDelayed(new Runnable(){public void run(){if(!done)fail("timeout",null);}},25000);
 }
 private void put(String k,Object v){try{result.put(k,v);}catch(Exception ignored){}}
 public void surfaceCreated(SurfaceHolder h){open();} public void surfaceChanged(SurfaceHolder h,int f,int w,int t){} public void surfaceDestroyed(SurfaceHolder h){release();}
 private Camera.Size choose(List<Camera.Size> sizes,int maxW,int maxH){Camera.Size best=null;if(sizes!=null)for(Camera.Size s:sizes)if(s.width<=maxW&&s.height<=maxH&&(best==null||s.width*s.height>best.width*best.height))best=s;return best;}
 private void open(){try{
  put("camera_count",Camera.getNumberOfCameras());Camera.CameraInfo info=new Camera.CameraInfo();Camera.getCameraInfo(cameraId,info);put("facing",info.facing);put("sensor_orientation",info.orientation);
  camera=Camera.open(cameraId);camera.setErrorCallback(new Camera.ErrorCallback(){public void onError(int e,Camera c){fail("camera_error_"+e,null);}});Camera.Parameters p=camera.getParameters();put("parameters",p.flatten());
  Camera.Size preview=choose(p.getSupportedPreviewSizes(),1280,720);if(preview==null)preview=p.getPreviewSize();p.setPreviewSize(preview.width,preview.height);
  if(mode.equals("photo")){Camera.Size photo=choose(p.getSupportedPictureSizes(),10000,10000);if(photo!=null)p.setPictureSize(photo.width,photo.height);p.setJpegQuality(90);if(p.getSupportedFocusModes()!=null&&p.getSupportedFocusModes().contains(Camera.Parameters.FOCUS_MODE_AUTO))p.setFocusMode(Camera.Parameters.FOCUS_MODE_AUTO);}
  else {List<Camera.Size> vs=p.getSupportedVideoSizes();if(vs==null)vs=p.getSupportedPreviewSizes();Camera.Size v=choose(vs,1920,1080);if(v==null)throw new IOException("No supported video size");videoW=v.width;videoH=v.height;p.setRecordingHint(true);Camera.Size preferred=p.getPreferredPreviewSizeForVideo();if(preferred!=null){boolean supported=false;for(Camera.Size ps:p.getSupportedPreviewSizes())if(ps.width==preferred.width&&ps.height==preferred.height)supported=true;if(supported){p.setPreviewSize(preferred.width,preferred.height);put("used_preferred_video_preview",true);}}if(p.getSupportedFocusModes()!=null&&p.getSupportedFocusModes().contains(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO))p.setFocusMode(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO);}
  camera.setParameters(p);Camera.Size applied=camera.getParameters().getPreviewSize();put("preview_width",applied.width);put("preview_height",applied.height);camera.setDisplayOrientation(info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT?(360-info.orientation)%360:info.orientation);
  camera.setPreviewDisplay(surface.getHolder());final int ys=applied.width*applied.height;camera.setPreviewCallback(new Camera.PreviewCallback(){public void onPreviewFrame(byte[] data,Camera c){frames++;if(data!=null&&data.length>=ys){double a=0,b=0;int n=0;for(int i=0;i<ys;i+=128){int v=data[i]&255;a+=v;b+=v*v;n++;}if(n>0){mean=a/n;variance=b/n-mean*mean;}}}});camera.startPreview();
  handler.postDelayed(new Runnable(){public void run(){if(done)return;if(mode.equals("photo"))focusThenPhoto();else video();}},4000);
 }catch(Throwable e){fail("open",e);}}
 private void focusThenPhoto(){try{String f=camera.getParameters().getFocusMode();put("focus_mode",f);if(!Camera.Parameters.FOCUS_MODE_AUTO.equals(f)){put("autofocus_skipped",f);photo();return;}put("autofocus_requested",true);camera.autoFocus(new Camera.AutoFocusCallback(){public void onAutoFocus(boolean success,Camera c){if(done||photoStarted)return;put("autofocus_success",success);put("focus_distances_after",c.getParameters().get("focus-distances"));photo();}});handler.postDelayed(new Runnable(){public void run(){if(!done&&!photoStarted){put("autofocus_timeout",true);photo();}}},6000);}catch(Throwable e){fail("autofocus",e);}}
 private void photo(){if(done||photoStarted)return;photoStarted=true;try{put("preview_frames_before_capture",frames);camera.setPreviewCallback(null);camera.takePicture(null,null,new Camera.PictureCallback(){public void onPictureTaken(byte[] bytes,Camera c){try{output=new File(getExternalFilesDir(null),"camera"+cameraId+"-photo.jpg");FileOutputStream f=new FileOutputStream(output);f.write(bytes);f.close();put("file",output.getAbsolutePath());put("bytes",bytes.length);complete();}catch(Throwable e){fail("save_photo",e);}}});}catch(Throwable e){fail("capture_photo",e);}}
 private void video(){try{put("preview_frames_before_capture",frames);camera.setPreviewCallback(null);camera.unlock();recorder=new MediaRecorder();recorder.setCamera(camera);recorder.setAudioSource(MediaRecorder.AudioSource.MIC);recorder.setVideoSource(MediaRecorder.VideoSource.CAMERA);recorder.setOutputFormat(MediaRecorder.OutputFormat.MPEG_4);recorder.setVideoSize(videoW,videoH);recorder.setVideoFrameRate(30);recorder.setVideoEncoder(MediaRecorder.VideoEncoder.H264);recorder.setVideoEncodingBitRate(8000000);recorder.setAudioEncoder(MediaRecorder.AudioEncoder.AAC);recorder.setAudioSamplingRate(48000);recorder.setAudioChannels(1);recorder.setAudioEncodingBitRate(96000);output=new File(getExternalFilesDir(null),"camera"+cameraId+"-video.mp4");recorder.setOutputFile(output.getAbsolutePath());recorder.setPreviewDisplay(surface.getHolder().getSurface());recorder.setOrientationHint(cameraId==0?90:270);recorder.setOnErrorListener(new MediaRecorder.OnErrorListener(){public void onError(MediaRecorder m,int what,int extra){fail("recorder_"+what+"_"+extra,null);}});recorder.prepare();recorder.start();put("video_width",videoW);put("video_height",videoH);handler.postDelayed(new Runnable(){public void run(){if(done)return;try{recorder.stop();recorder.reset();recorder.release();recorder=null;put("file",output.getAbsolutePath());put("bytes",output.length());complete();}catch(Throwable e){fail("stop_video",e);}}},7000);}catch(Throwable e){fail("record_video",e);}}
 private void fail(String stage,Throwable t){put("ok",false);put("stage",stage);if(t!=null){put("exception",t.toString());Log.e("NikelCamProbe",stage,t);}finishResult();}
 private void complete(){put("ok",true);finishResult();}
 private void finishResult(){if(done)return;done=true;put("preview_frames",frames);put("last_y_mean",mean);put("last_y_variance",variance);put("elapsed_ms",SystemClock.elapsedRealtime()-started);try{File f=new File(getExternalFilesDir(null),"camera"+cameraId+"-"+mode+".json");FileOutputStream os=new FileOutputStream(f);os.write(result.toString(2).getBytes("UTF-8"));os.close();Log.i("NikelCamProbe",result.toString());}catch(Throwable t){Log.e("NikelCamProbe","save_result",t);}release();finish();}
 private void release(){if(recorder!=null){try{recorder.reset();recorder.release();}catch(Throwable ignored){}recorder=null;}if(camera!=null){try{camera.setPreviewCallback(null);camera.release();}catch(Throwable ignored){}camera=null;}}
 protected void onPause(){super.onPause();if(!done)fail("activity_paused",null);else release();}
}
