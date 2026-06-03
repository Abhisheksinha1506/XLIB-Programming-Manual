import netscape.application.*;
import netscape.util.*;

// An application with showing a view hierarchy
public class Colors1 extends Application{
  ColorView blue,green,yellow;
  
  public void init(){
    // set the background color
    mainRootView().setColor(Color.black);

    Rect rect = mainRootView().bounds();
    int w = 4*rect.width/5;
    int h = 4*rect.height/5;

    // create a blue view and add it to the view hierachy
    blue = new ColorView(0,0,w,h,Color.blue);
    mainRootView().addSubview(blue);

    w = 4*w/5;
    h = 4*h/5;      
    // create a green view and add it to the view hierarchy
    green = new ColorView(0,0,w,h,Color.green);
    blue.addSubview(green);

    w = 4*w/5;
    h = 4*h/5;      
    // create a yellow view and add it to the view hierarchy
    yellow = new ColorView(0,0,w,h,Color.yellow);
    green.addSubview(yellow);
  }
}

// a view subclass that draws itself with a solid color
class ColorView extends View{
  Color color;
  
  // The arguments to the constructor are:
  // x position, y position, width, height, color
  public ColorView(int x,int y,int w,int h,Color c){
    super(x,y,w,h);
    color = c;
  }
  
  public void drawView(Graphics g){
    g.setColor(color);
    g.fillRect(0,0,bounds.width,bounds.height);
  }
}
