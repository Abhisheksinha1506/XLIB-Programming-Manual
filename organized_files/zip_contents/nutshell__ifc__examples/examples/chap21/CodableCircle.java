import netscape.application.*;
import netscape.util.*;

public class CodableCircle implements Codable{
  private final static String X = "x";
  private final static String Y = "y";
  public int x,y;
  public int r=10;
 
  public CodableCircle(){}
 
  public CodableCircle(int x, int y){
    this.x = x;
    this.y = y;
  }

  public boolean isInside(int a,int b) {
    if(((x-a)*(x-a) + (y-b)*(y-b)) <= r*r)
      return true;
    else return false;
  }

  public void decode(Decoder decoder) throws CodingException{
    x = decoder.decodeInt(CodableCircle.X);
    y = decoder.decodeInt(CodableCircle.Y);
  }

  public void describeClassInfo(ClassInfo classInfo){
    classInfo.addClass("CodableCircle",1);
    classInfo.addField(CodableCircle.X,INT_TYPE);
    classInfo.addField(CodableCircle.Y,INT_TYPE);
  }

  public void encode(Encoder encoder) throws CodingException{
    encoder.encodeInt(CodableCircle.X,x);
    encoder.encodeInt(CodableCircle.Y,y);
  }

  public void finishDecoding(){}
}
