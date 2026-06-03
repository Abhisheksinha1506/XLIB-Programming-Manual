import java.rmi.*;
import java.rmi.server.*;

public interface SQL extends Remote {

  public String[] SQLQuery(String query) throws java.rmi.RemoteException;

}
