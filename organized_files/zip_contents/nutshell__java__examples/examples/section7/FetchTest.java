import java.awt.*;

public class FetchTest extends Frame {
    private Image i;
    public void paint(Graphics g) {
      g.drawImage(i, 0, 0, this);
    }
    public static void main(String[] args) throws Exception {
       FetchTest f = new FetchTest();
       f.i = Fetch.fetchimage(args[0], f);
       f.resize(300, 300);
       f.show();
    }
}
