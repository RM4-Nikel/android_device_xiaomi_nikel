import android.media.MediaMetadataRetriever;
import android.graphics.Bitmap;
public class ThumbProbe {
 public static void main(String[] args) {
  try { run(args); }
  catch (Exception e) {
   System.err.println("FAIL " + e.getClass().getSimpleName());
   System.exit(1);
  }
 }
 private static void run(String[] args) {
  for(int n=0;n<3;n++) for(int i=0;i<args.length;i++) {
   long t=System.nanoTime();
   MediaMetadataRetriever r=new MediaMetadataRetriever();
   try {
    r.setDataSource(args[i]);
    Bitmap b=r.getFrameAtTime(-1);
    if(b==null) throw new RuntimeException("null thumbnail");
    System.out.println("PASS round="+n+" clip="+i+" size="+b.getWidth()+"x"+b.getHeight()+" ms="+(System.nanoTime()-t)/1000000);
    b.recycle();
   } finally {r.release();}
  }
 }
}
