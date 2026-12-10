package org.nikel.cameramodes;

import android.app.Activity;
import android.hardware.Camera;
import android.os.Bundle;
import android.os.Handler;
import android.os.SystemClock;
import android.util.Log;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.WindowManager;
import java.io.File;
import java.io.FileOutputStream;
import java.util.Arrays;
import org.json.JSONObject;

/** Explicit capture parameters; success means a JPEG callback, not algorithm proof. */
@SuppressWarnings("deprecation")
public class ModeProbe extends Activity implements SurfaceHolder.Callback {
    private final Handler handler = new Handler();
    private final JSONObject result = new JSONObject();
    private Camera camera;
    private String mode, run;
    private int id;
    private boolean done, captureStarted;
    private long start;

    public void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        mode = getIntent().getStringExtra("mode");
        if (mode == null) mode = "hdr";
        id = getIntent().getIntExtra("camera", 0);
        run = mode + "-" + id + "-" + System.currentTimeMillis();
        start = SystemClock.elapsedRealtime();
        put("mode", mode); put("camera", id); put("run", run);
        SurfaceView view = new SurfaceView(this);
        setContentView(view);
        view.getHolder().addCallback(this);
        handler.postDelayed(new Runnable() {
            public void run() { if (!done) fail("capture_timeout", null); }
        }, 90000);
    }
    private void put(String key, Object value) {
        try { result.put(key, value); } catch (Exception ignored) {}
    }
    private boolean supports(Camera.Parameters p, String key, String value) {
        String values = p.get(key + "-values");
        return values != null && Arrays.asList(values.split(",")).contains(value);
    }
    public void surfaceCreated(SurfaceHolder holder) {
        try {
            camera = Camera.open(id);
            camera.setErrorCallback(new Camera.ErrorCallback() {
                public void onError(int error, Camera c) { fail("camera_error_" + error, null); }
            });
            Camera.Parameters p = camera.getParameters();
            put("before_parameters", p.flatten());
            if (p.getSupportedSceneModes() == null) throw new Exception("No scene list");
            p.setSceneMode(Camera.Parameters.SCENE_MODE_AUTO);
            p.set("mi-hdr", "false");
            p.set("night-shot", "off");
            p.set("night-anti-motion", "off");
            p.set("mfb", "off");
            p.set("zsd-mode", "off");
            if (mode.equals("hdr") || mode.equals("hdr-zsd")) {
                if (!p.getSupportedSceneModes().contains(Camera.Parameters.SCENE_MODE_HDR))
                    throw new Exception("HDR scene not advertised");
                p.setSceneMode(Camera.Parameters.SCENE_MODE_HDR);
                if (mode.equals("hdr-zsd")) {
                    if (!supports(p, "zsd-mode", "on")) throw new Exception("ZSD not advertised");
                    p.set("zsd-mode", "on");
                }
            } else if (mode.equals("hht")) {
                if (!supports(p, "zsd-mode", "on")) throw new Exception("ZSD not advertised");
                p.set("zsd-mode", "on");
                p.set("night-shot", "on");
            } else if (mode.equals("mfll")) {
                if (!supports(p, "mfb", "mfll")) throw new Exception("MFLL not advertised");
                p.set("mfb", "mfll");
            } else throw new Exception("Unknown test mode");
            for (Camera.Size size : p.getSupportedPictureSizes())
                if (size.width == 2560 && size.height == 1920) p.setPictureSize(2560, 1920);
            for (Camera.Size size : p.getSupportedPreviewSizes())
                if (size.width == 1280 && size.height == 720) p.setPreviewSize(1280, 720);
            p.setJpegQuality(90);
            if (p.getSupportedFocusModes() != null && p.getSupportedFocusModes().contains(Camera.Parameters.FOCUS_MODE_CONTINUOUS_PICTURE))
                p.setFocusMode(Camera.Parameters.FOCUS_MODE_CONTINUOUS_PICTURE);
            camera.setParameters(p);
            Camera.Parameters applied = camera.getParameters();
            put("applied_parameters", applied.flatten());
            if ((mode.equals("hdr") || mode.equals("hdr-zsd")) && !Camera.Parameters.SCENE_MODE_HDR.equals(applied.getSceneMode()))
                throw new Exception("HDR rejected in parameter readback");
            if (mode.equals("hdr-zsd") && !"on".equals(applied.get("zsd-mode")))
                throw new Exception("HDR ZSD rejected in parameter readback");
            if (mode.equals("hht") && (!"on".equals(applied.get("zsd-mode")) || !"on".equals(applied.get("night-shot"))))
                throw new Exception("HHT parameters rejected in readback");
            if (mode.equals("mfll") && !"mfll".equals(applied.get("mfb")))
                throw new Exception("MFLL parameter rejected in readback");
            Log.i("NikelModeProbe", "START " + run + " scene=" + applied.getSceneMode()
                + " zsd=" + applied.get("zsd-mode") + " night=" + applied.get("night-shot")
                + " mfb=" + applied.get("mfb"));
            Camera.CameraInfo info = new Camera.CameraInfo();
            Camera.getCameraInfo(id, info);
            camera.setDisplayOrientation(info.facing == Camera.CameraInfo.CAMERA_FACING_FRONT
                ? (360 - info.orientation) % 360 : info.orientation);
            camera.setPreviewDisplay(holder);
            camera.startPreview();
            handler.postDelayed(new Runnable() { public void run() { capture(); } }, 5000);
        } catch (Throwable t) { fail("open_or_parameters", t); }
    }
    private void capture() {
        if (done || captureStarted) return;
        captureStarted = true;
        try {
            Log.i("NikelModeProbe", "SHUTTER " + run);
            camera.takePicture(null, null, new Camera.PictureCallback() {
                public void onPictureTaken(byte[] bytes, Camera c) {
                    if (done) return;
                    try {
                        if (bytes == null || bytes.length == 0) throw new Exception("Empty JPEG");
                        File file = new File(getExternalFilesDir(null), run + ".jpg");
                        FileOutputStream stream = new FileOutputStream(file);
                        try { stream.write(bytes); } finally { stream.close(); }
                        put("jpeg", file.getAbsolutePath()); put("bytes", bytes.length);
                        put("jpeg_callback", true); put("ok", true);
                        finishResult();
                    } catch (Throwable t) { fail("save_jpeg", t); }
                }
            });
        } catch (Throwable t) { fail("take_picture", t); }
    }
    private void fail(String stage, Throwable t) {
        if (done) return;
        put("ok", false); put("stage", stage);
        if (t != null) { put("exception", t.toString()); Log.e("NikelModeProbe", stage, t); }
        finishResult();
    }
    private void finishResult() {
        if (done) return;
        done = true;
        handler.removeCallbacksAndMessages(null);
        put("elapsed_ms", SystemClock.elapsedRealtime() - start);
        try {
            File file = new File(getExternalFilesDir(null), run + ".json");
            FileOutputStream stream = new FileOutputStream(file);
            try { stream.write(result.toString(2).getBytes("UTF-8")); } finally { stream.close(); }
            Log.i("NikelModeProbe", "RESULT " + result.toString());
        } catch (Throwable t) { Log.e("NikelModeProbe", "result_write", t); }
        release(); finish();
    }
    private void release() {
        if (camera != null) {
            try { camera.release(); } catch (Throwable t) { Log.e("NikelModeProbe", "release", t); }
            camera = null;
        }
    }
    public void surfaceChanged(SurfaceHolder h, int format, int width, int height) {}
    public void surfaceDestroyed(SurfaceHolder h) { if (!done) fail("surface_destroyed", null); else release(); }
    protected void onPause() { super.onPause(); if (!done) fail("activity_paused", null); else release(); }
}
