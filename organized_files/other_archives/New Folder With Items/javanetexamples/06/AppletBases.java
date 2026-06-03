import java.applet.Applet;
import java.awt.*;

public class AppletBases extends Applet {


  public void paint(Graphics g) {  
  
    g.drawString("Codebase:      " + getCodeBase().toString(), 10, 40);
    g.drawString("Document base: " + getDocumentBase().toString(), 10, 65);
    
  }

}
