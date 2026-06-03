import java.net.URL;

public abstract class MapArea {

  URL u;

  public abstract boolean contains(int x, int y);

  public URL getURL() {
    return u;
  }

  public abstract String toString();

}
