import java.rmi.RemoteException;

public interface Employee extends javax.ejb.EJBObject {
    public Address []  getAddresses() throws RemoteException;
    public void removeAddress(Address adrs) throws RemoteException;
    public void addAddress(Address adrs) throws RemoteException;
}