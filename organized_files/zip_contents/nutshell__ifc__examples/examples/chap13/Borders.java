import netscape.application.*;
import netscape.util.*;

public class Borders extends Application{
  ContainerView cview1,cview2,cview3;
  
  public void init(){
      Rect rect = mainRootView().localBounds();
      int cviewHeight = (rect.height-30)/3;
      
      cview1 = new ContainerView(0,0,rect.width,cviewHeight);
      cview1.setBorder(new BezelBorder(BezelBorder.GROOVED,Color.cyan));
      mainRootView().addSubview(cview1);

      cview2 = new ContainerView(0,cviewHeight+10,rect.width,cviewHeight);
      cview2.setBorder(new LineBorder(Color.green));
      mainRootView().addSubview(cview2);

      cview3 = new ContainerView(0,2*cviewHeight+20,rect.width,cviewHeight);
      cview3.setBorder(new WideLineBorder(4,Color.blue));
      mainRootView().addSubview(cview3);
    }
}
