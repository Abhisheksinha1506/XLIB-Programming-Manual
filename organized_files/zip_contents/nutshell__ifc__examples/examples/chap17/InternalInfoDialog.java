import netscape.application.*;
import netscape.util.*;

public class InternalInfoDialog extends InternalWindow implements Target{
  DialogView dialogView;
 
  public InternalInfoDialog(Image image,String title,String message,
		      String buttonTitle){
    super();
    // create the DialogView
    dialogView = new DialogView(image,title,message,buttonTitle);
    // size the window
    Size size = windowSizeForContentSize(dialogView.width(),
            dialogView.height());
    sizeTo(size.width,size.height);
    // add the dialog view
    addSubview(dialogView);
    setCanBecomeMain(false);
    dialogView.setTarget(this);
    dialogView.setCommand("dialogViewDismissed");
  }

  public void performCommand(String command,Object arg){
    // hide the window when the button is pressed
    if(command.equals("dialogViewDismissed")){
      hide();    
      return;
    }
    // pass other commands through to the superclass
    super.performCommand(command,arg);
  }
}
