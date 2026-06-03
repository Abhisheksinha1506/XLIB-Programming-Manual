import netscape.application.*;
import netscape.util.*;

// An application with a scrolling TextView
public class ScrollGroupExample1 extends Application{
  TextView textView;
  ScrollGroup sGroup;

  public void init(){
    // create a big View
    textView = new TextView(0,0,800,800);
    
    // create a ScrollGroup
    sGroup = new ScrollGroup(mainRootView().bounds);
    // give it vertical and horizontal scroll bars
    sGroup.setHasVertScrollBar(true);
    sGroup.setHasHorizScrollBar(true);
    // add the textView as the ScrollGroup's content view.
    sGroup.setContentView(textView);

    // make the scroll bars appear only when needed
    sGroup.setVertScrollBarDisplay(ScrollGroup.AS_NEEDED_DISPLAY);
    sGroup.setHorizScrollBarDisplay(ScrollGroup.AS_NEEDED_DISPLAY);
    
    // add it to the view hierarchy
    mainRootView().addSubview(sGroup);
  }
}
