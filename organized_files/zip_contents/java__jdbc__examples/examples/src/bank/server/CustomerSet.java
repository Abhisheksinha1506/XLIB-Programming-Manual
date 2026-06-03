package bank.server;

import imaginary.persist.PersistentSet;
import imaginary.persist.PersistentSetPeer;
import java.rmi.RemoteException;

public class CustomerSet extends PersistentSet implements RemoteCustomerSet {
    static final CustomerSetPeer peer = new CustomerSetPeer();

    public CustomerSet() throws RemoteException {
        super();
    }
    
    protected PersistentSetPeer getPersistentSetPeer() {
        return CustomerSet.peer;
    }
}
