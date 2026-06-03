import netscape.application.*;
import netscape.util.*;

// An application with an ExternalWindow
public class ExternalExample extends Application{
  ExternalWindow eWindow;
  CircleView cView1,cView2;

  public void init(){
    // create a CircleView and put it in the RootView
    cView1 = new CircleView(mainRootView().bounds());
    mainRootView().addSubview(cView1);
    
    // create a CircleView
    cView2 = new CircleView(new Rect(0,0,200,200));
    eWindow = new ExternalWindow();
    // size the ExternalWindow
    Size s = eWindow.windowSizeForContentSize(cView2.width(),cView2.height());
    eWindow.sizeTo(s.width,s.height);
    eWindow.addSubview(cView2);  // add the CircleView to the ExternalWindow
    eWindow.moveTo(50,50);
    eWindow.setTitle("A CircleView");
    eWindow.show();  // show the ExternalWindow
  }

  public void cleanup(){
    if(eWindow != null) eWindow.dispose();  // destroy the window
  }
}
