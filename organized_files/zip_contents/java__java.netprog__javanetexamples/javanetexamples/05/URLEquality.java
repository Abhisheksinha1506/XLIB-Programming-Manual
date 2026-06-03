import java.net.*;

class URLEquality {

  public static void main (String args[]) {

    try {
      URL sunsite = new URL ("http://sunsite.unc.edu/javafaq/oldnews.html");
      URL helios = new URL("http://helios.oit.unc.edu/javafaq/oldnews.html");
      if (sunsite.equals(helios)) {
        System.out.println
          (sunsite + " is the same as " + helios);
      }
      else {
        System.out.println
          (sunsite + " is not the same as " + helios);
      }
    }
    catch (MalformedURLException e) {
      System.err.println(e);
    }

  }

}
