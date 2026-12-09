package org.nikel.irprobe;
import android.content.*;
import android.hardware.ConsumerIrManager;
import android.util.Log;
import java.util.Arrays;
public class Probe extends BroadcastReceiver {
 public void onReceive(Context c,Intent i){
  ConsumerIrManager ir=(ConsumerIrManager)c.getSystemService(Context.CONSUMER_IR_SERVICE);
  try {
   boolean has=ir!=null&&ir.hasIrEmitter();String result="hasEmitter="+has;
   if(has){ConsumerIrManager.CarrierFrequencyRange[] f=ir.getCarrierFrequencies();result+=" ranges=";
    if(f!=null)for(ConsumerIrManager.CarrierFrequencyRange x:f)result+=x.getMinFrequency()+"-"+x.getMaxFrequency()+";";
   }
   if("TX".equals(i.getStringExtra("mode"))){
    int[] pattern=i.getIntArrayExtra("pattern");int freq=i.getIntExtra("frequency",38000);
    if(!has||pattern==null)throw new IllegalArgumentException("No emitter/pattern");
    long total=0;for(int x:pattern){if(x<=0)throw new IllegalArgumentException("Nonpositive slice");total+=x;}
    if(total>2000000)throw new IllegalArgumentException("Pattern too long");
    ir.transmit(freq,pattern);result+=" transmitApiReturned=true frequency="+freq+" slices="+pattern.length+" totalUs="+total;
   }
   Log.i("NikelIrProbe",result);setResultCode(0);setResultData(result);
  }catch(Exception e){Log.e("NikelIrProbe","IR error",e);setResultCode(1);setResultData(e.toString());}
 }
}
