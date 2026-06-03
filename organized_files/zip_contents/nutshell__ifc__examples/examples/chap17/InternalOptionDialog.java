import netscape.application.*;
import netscape.util.*;

public class InternalOptionDialog extends InternalWindow{
  OptionView optionView;
  public InternalOptionDialog(){
    super();
    optionView = new OptionView();
    setTitle("Drawing Options");
    addSubview(optionView);
    Size size = windowSizeForContentSize(optionView.width(),
                                         optionView.height());
    sizeTo(size.width,size.height);
    setResizable(false);
    setCloseable(true);
    setCanBecomeMain(false);
  }
}
