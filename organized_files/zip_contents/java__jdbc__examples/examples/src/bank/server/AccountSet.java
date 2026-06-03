package bank.server;

import imaginary.persist.PersistentSet;
import imaginary.persist.PersistentSetPeer;
import java.rmi.RemoteException;

public class AccountSet extends PersistentSet implements RemoteAccountSet {
    static final AccountSetPeer peer = new AccountSetPeer();

    public AccountSet() throws RemoteException {
	super();
    }
    
    protected PersistentSetPeer getPersistentSetPeer() {
	return AccountSet.peer;
    }
}
