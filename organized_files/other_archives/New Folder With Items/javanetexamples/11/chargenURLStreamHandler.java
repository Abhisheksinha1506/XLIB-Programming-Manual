import java.net.*;
import java.io.*;

public class chargenURLStreamHandler extends URLStreamHandler {

  protected URLConnection openConnection(URL u) throws IOException {
    return new chargenURLConnection(u);
  }

}
