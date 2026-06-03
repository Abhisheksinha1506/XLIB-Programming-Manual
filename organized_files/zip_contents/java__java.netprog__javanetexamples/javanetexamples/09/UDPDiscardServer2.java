import java.net.*;

public class UDPDiscardServer2 extends UDPServer {

  protected static int defaultPort = 9;

  public static void respond(DatagramSocket ds, DatagramPacket dp) {

    String s = new String(dp.getData(), 0, 0, dp.getLength());
    System.out.println(dp.getAddress() + " at port " + dp.getPort() + " says " + s);
    
  }

}
