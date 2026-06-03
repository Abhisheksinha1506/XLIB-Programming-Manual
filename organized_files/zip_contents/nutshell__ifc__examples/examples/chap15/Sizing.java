import netscape.application.*;
import netscape.util.*;

// An example to demonstrate resizing instructions.
// Create 9 Labels with 9 possible combinations of instructions.
// This example omits the CENTER_HORIZ and CENTER_VERT rules
public class Sizing extends Application {
  int[] hrules = { View.RIGHT_MARGIN_CAN_CHANGE, View.WIDTH_CAN_CHANGE,
		   View.LEFT_MARGIN_CAN_CHANGE };
  int[] vrules = { View.BOTTOM_MARGIN_CAN_CHANGE, View.HEIGHT_CAN_CHANGE,
		   View.TOP_MARGIN_CAN_CHANGE };
  String[] htitles = { "Right", "Width", "Left" };
  String[] vtitles = { "Bottom", "Height", "Top" };
  
  public void init(){
    for(int x = 0; x < hrules.length; x++) {
      for(int y = 0; y < vrules.length; y++) {
 	TextField t = new TextField(x*100, y*50, 100, 50);
	t.setStringValue(htitles[x] + "," + vtitles[y]);
	t.setJustification(Graphics.CENTERED);
	t.setHorizResizeInstruction(hrules[x]);
	t.setVertResizeInstruction(vrules[y]);
	mainRootView().addSubview(t);
      }
    }
  }
}