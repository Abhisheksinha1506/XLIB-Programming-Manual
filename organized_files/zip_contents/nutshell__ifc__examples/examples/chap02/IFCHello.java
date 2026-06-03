// Import the IFC
import netscape.application.*;
import netscape.util.*;

// An IFC application that says "Hello, World!"
// IFCHello extends netscape.application.Application, not Applet
public class IFCHello extends Application{
  Label hello;

  // Note:  no constructor.
  // All the setup code goes into init(), the entry
  // point into every Application.
  public void init(){
    super.init();

    // create a label to display our message
    hello = new Label("Hello, World!",
                  Font.fontNamed("Helvetica",Font.BOLD,48));

    // make it the size of the applet
    hello.setBounds(mainRootView().bounds());
    // center the message
    hello.setJustification(Graphics.CENTERED);
    // add it to the view hierarchy
    mainRootView().addSubview(hello);
  }

  // Use cleanup() to take care of any system resources
  // (windows, streams, etc.) that the application may have used.
  // IFCHello doesn't use any, so we don't bother to implement it.
  // public void cleanup(){}
}
