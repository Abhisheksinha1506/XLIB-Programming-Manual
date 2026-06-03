import java.applet.Applet;
import java.awt.*;
import java.net.*;

public class PlaySound extends Applet {

  public void init() {
  
    try {
      URL u = new URL(getCodeBase(), getParameter("sound"));
      play(u);
    }
    catch (MalformedURLException e) {
      System.err.println(e);
    }
   
  }

}
