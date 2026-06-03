import netscape.application.*;
import netscape.util.*;

// An application with an InternalWindow
public class InternalExample extends Application{
  InternalWindow iWindow;
  CircleView cView1,cView2;

  public void init(){
    // create a CircleView and put it in the RootView
    cView1 = new CircleView(mainRootView().bounds());
    mainRootView().addSubview(cView1);
    
    // create a CircleView
    cView2 = new CircleView(new Rect(0,0,200,200));
    iWindow = new InternalWindow();
    // size the InternalWindow
    Size s = iWindow.windowSizeForContentSize(cView2.width(),cView2.height());
    iWindow.sizeTo(s.width,s.height);
    iWindow.addSubview(cView2);  // add the CircleView to the InternalWindow
    iWindow.moveTo(50,50);
    iWindow.setTitle("A CircleView");
    iWindow.setCloseable(true);   // add a close button to the window
    iWindow.show();  // show the InternalWindow
  }
}
