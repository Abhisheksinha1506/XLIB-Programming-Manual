package bank.server;

import imaginary.persist.PersistenceException;
import imaginary.persist.RemoteLockHolder;
import java.rmi.Remote;
import java.rmi.RemoteException;

public interface RemoteAppServer extends Remote {
    public abstract RemoteCustomer getCustomer(RemoteLockHolder h, int id)
    throws PersistenceException, RemoteException;
}
