import sun.net.*;
import java.net.*;

public class MulticastPortConstructor {

  public static void main(String[] args) {
  
    try {
      MulticastSocket ms = new MulticastSocket(2048);
      System.out.println(ms);
    }
    catch (SocketException se) {
      System.err.println(se);
    }
  
  }

}
