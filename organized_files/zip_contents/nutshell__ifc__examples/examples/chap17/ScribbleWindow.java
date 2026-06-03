// A window subclass that contains a ScribbleView
import netscape.application.*;
import netscape.util.*;

public class ScribbleWindow extends InternalWindow{

  ScribbleView scribbleView;
  public ScribbleWindow(){
    scribbleView = new ScribbleView(new Rect(0,0,300,300));
    Size s = windowSizeForContentSize(scribbleView.width(),
                                      scribbleView.height());
    sizeTo(s.width,s.height);
    setTitle("Scribbles");
    addSubview(scribbleView);
    setResizable(true);
    // allow the window to become the document window
    setContainsDocument(true);
  }

  // make the ScribbleView the selected view when
  // the window becomes the document window
  public void didBecomeCurrentDocument(){
    super.didBecomeCurrentDocument();
    scribbleView.setFocusedView();
  }
}
