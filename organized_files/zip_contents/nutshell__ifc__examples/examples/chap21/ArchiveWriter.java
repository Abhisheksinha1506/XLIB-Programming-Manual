import netscape.application.*;
import netscape.util.*;
import java.io.*;

// an application that archives an IFC object
public class ArchiveWriter extends Application{
  Archive archive;
  Archiver archiver;
  Label label;
  FileOutputStream archiveOutputStream;
  
  public void init(){
    archive = new Archive();
    archiver = new Archiver(archive);
    label =  new Label("An IFC Object",
               new Font("Helvetica",Font.BOLD,24));
    label.moveTo(10,10);
    mainRootView().addSubview(label);
    try{archiver.archiveRootObject(label);}
    catch(CodingException c){showExceptionInfo(c);}
    
    try{archiveOutputStream = 
      new FileOutputStream("ASCIIArchive");
      //new FileOutputStream("BinaryArchive");
    }
    catch(IOException i){showExceptionInfo(i);}
    
    try{archiver.archive().writeASCII(archiveOutputStream,true);}
    //try{archiver.archive().write(archiveOutputStream);}
    catch(java.io.IOException i){ showExceptionInfo(i);}
    catch(CodingException c){showExceptionInfo(c);}
  }

  private void showExceptionInfo(Exception e){
    System.out.println(e.getMessage());
    e.printStackTrace(System.out);
    System.exit(0);
  }
}
