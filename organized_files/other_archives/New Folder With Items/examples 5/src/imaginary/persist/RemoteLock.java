/**
 * This is the remote interface for Lock instances.
 * @see imaginary.persist.Lock
 */
package imaginary.persist;

import java.rmi.Remote;
import java.rmi.RemoteException;

public interface RemoteLock extends Remote {
    public abstract void save() throws PersistenceException, RemoteException;
}
