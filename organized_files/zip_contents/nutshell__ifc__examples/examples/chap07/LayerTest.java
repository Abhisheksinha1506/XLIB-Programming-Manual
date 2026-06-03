import netscape.application.*;
import netscape.util.*;

// an application that has InternalWindows in 5 different layers
public class LayerTest extends Application{
  int x = 150;

  public void init(){
    // create the windows and set their titles and layers
    InternalWindow def = new InternalWindow(0,0,x,x); 
    def.setLayer(InternalWindow.DEFAULT_LAYER);
    def.setTitle("default");
    InternalWindow pal = new InternalWindow(20,20,x,x);
    pal.setLayer(InternalWindow.PALETTE_LAYER);
    pal.setTitle("palette");
    InternalWindow modal = new InternalWindow(40,40,x,x);
    modal.setLayer(InternalWindow.MODAL_LAYER);
    modal.setTitle("modal");
    InternalWindow popup = new InternalWindow(60,60,x,x);
    popup.setLayer(InternalWindow.POPUP_LAYER);
    popup.setTitle("popup");
    InternalWindow drag = new InternalWindow(80,80,x,x);
    drag.setLayer(InternalWindow.DRAG_LAYER);
    drag.setTitle("drag");

    // show them all
    def.show();    
    pal.show();
    modal.show();
    popup.show();
    drag.show();
  }
}
