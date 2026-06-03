import netscape.application.*;
import netscape.util.*;

// Displays a jpg file in the background
public class Background extends Application{
  Bitmap bitmap;
  java.net.URL url;
 
  public void init(){
    // create the URL
    try{url = new java.net.URL(codeBase(),"test.jpg");}
    catch(java.net.MalformedURLException e){
      System.out.println("bad URL");
      System.exit(0);
    }
    // create the Bitmap
    bitmap = Bitmap.bitmapFromURL(url);
    
    // show the bitmap in the RootView
    mainRootView().setColor(Color.green);
    mainRootView().setImage(bitmap);
    mainRootView().setImageDisplayStyle(Image.CENTERED);
  }
}
