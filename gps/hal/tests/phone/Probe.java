package org.nikel.gpsruntime;
import android.content.Context;
import android.location.*;
import android.os.*;

public class Probe implements LocationListener,GpsStatus.Listener {
    private LocationManager lm; private Handler h;
    private int fixes,events,maxSv,maxUsed;private float maxSnr;
    private boolean started,firstFix;private long begin,lastPrint;
    private void line(String s){System.out.println(s);System.out.flush();}
    public static void main(String[] args)throws Exception {
        Looper.prepareMainLooper();final Probe p=new Probe();p.h=new Handler();
        Class<?> t=Class.forName("android.app.ActivityThread");
        Object at=t.getMethod("systemMain").invoke(null);
        java.lang.reflect.Method m=t.getDeclaredMethod("getSystemContext");m.setAccessible(true);
        Context context=((Context)m.invoke(at)).createPackageContext("com.android.shell",0);
        p.lm=(LocationManager)context.getSystemService(Context.LOCATION_SERVICE);
        long duration=args.length>0?Long.parseLong(args[0]):120000;
        p.begin=SystemClock.elapsedRealtime();p.line("GPS_ENABLED="+p.lm.isProviderEnabled(LocationManager.GPS_PROVIDER));
        p.lm.addGpsStatusListener(p);
        p.lm.requestLocationUpdates(LocationManager.GPS_PROVIDER,1000,0,p,Looper.myLooper());
        p.line("REQUEST_STARTED durationMs="+duration+" uid="+android.os.Process.myUid());
        p.h.postDelayed(new Runnable(){public void run(){p.finish();}},duration);
        Looper.loop();
    }
    public void onLocationChanged(Location l){
        fixes++;boolean valid=!Double.isNaN(l.getLatitude())&&!Double.isNaN(l.getLongitude())&&Math.abs(l.getLatitude())<=90&&Math.abs(l.getLongitude())<=180;
        long age=(SystemClock.elapsedRealtimeNanos()-l.getElapsedRealtimeNanos())/1000000;
        line("FIX count="+fixes+" validCoordinates="+valid+" accuracyMeters="+(l.hasAccuracy()?l.getAccuracy():-1)+" ageMs="+age);
    }
    public void onGpsStatusChanged(int event){
        events++;if(event==GpsStatus.GPS_EVENT_STARTED)started=true;if(event==GpsStatus.GPS_EVENT_FIRST_FIX)firstFix=true;
        GpsStatus s=lm.getGpsStatus(null);int total=0,used=0;float snr=0;
        for(GpsSatellite sat:s.getSatellites()){total++;if(sat.usedInFix())used++;snr=Math.max(snr,sat.getSnr());}
        maxSv=Math.max(maxSv,total);maxUsed=Math.max(maxUsed,used);maxSnr=Math.max(maxSnr,snr);
        long now=SystemClock.elapsedRealtime();
        if(event!=GpsStatus.GPS_EVENT_SATELLITE_STATUS||now-lastPrint>=10000){line("STATUS event="+event+" satellites="+total+" used="+used+" maxSnr="+snr);lastPrint=now;}
    }
    private void finish(){
        lm.removeUpdates(this);lm.removeGpsStatusListener(this);
        line("RESULT elapsedMs="+(SystemClock.elapsedRealtime()-begin)+" started="+started+" firstFix="+firstFix+" fixes="+fixes+" statusEvents="+events+" maxSatellites="+maxSv+" maxUsed="+maxUsed+" maxSnr="+maxSnr);
        System.exit(0);
    }
    public void onStatusChanged(String p,int s,Bundle b){}
    public void onProviderEnabled(String p){line("PROVIDER_ENABLED");}
    public void onProviderDisabled(String p){line("PROVIDER_DISABLED");}
}
