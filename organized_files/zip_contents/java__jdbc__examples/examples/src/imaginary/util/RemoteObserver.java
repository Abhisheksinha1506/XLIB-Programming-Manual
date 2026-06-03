/**
 * Remote interface for observer objects.
 */
package imaginary.util;

import java.rmi.Remote;
import java.rmi.RemoteException;

public interface RemoteObserver extends Remote {
    public abstract void update(RemoteObservable obs, Object arg)
    throws RemoteException;
}
