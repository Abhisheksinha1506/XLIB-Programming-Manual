import netscape.application.*;
import netscape.util.*;

public class ScrollViewExample extends Application{
  ScrollView scrollView;
  ScrollBar vertBar,horizBar;
  TextView textView;

  public void init(){
    textView = new TextView(0,0,800,800);

    //create the ScrollBars with proper bounds
    Rect r = mainRootView().bounds;
    // a ScrollBar is vertical by default
    vertBar = new ScrollBar(0,20,20,r.height-20);
    // specify horizBar to be a horizontal scroll bar
    horizBar = new ScrollBar(20,0,r.width-20,20,Scrollable.HORIZONTAL);

    // create the ScrollView
    scrollView = new ScrollView(20,20,r.width-20,r.height-20);

    // connect the scroll bars and the scroll view
    vertBar.setScrollableObject(scrollView);
    horizBar.setScrollableObject(scrollView);
    scrollView.addScrollBar(vertBar);
    scrollView.addScrollBar(horizBar);

    // set the scroll view's content view
    scrollView.setContentView(textView);

    // add everything to the view hierarchy
    mainRootView().addSubview(vertBar);
    mainRootView().addSubview(horizBar);
    mainRootView().addSubview(scrollView);
  }
}
