// PlainLookAndFeel.java
//
package plain;
import java.awt.*;
import com.sun.java.swing.*;
import com.sun.java.swing.border.*;
import com.sun.java.swing.plaf.*;
import com.sun.java.swing.plaf.basic.*;

public class PlainLookAndFeel extends BasicLookAndFeel {
  public String getDescription() { return "The Plain Look and Feel"; }
  public String getID() { return "Plain"; }
  public String getName() { return "Plain"; }
  public boolean isNativeLookAndFeel() { return false; }
  public boolean isSupportedLookAndFeel() { return true; }
  // . . .
}
