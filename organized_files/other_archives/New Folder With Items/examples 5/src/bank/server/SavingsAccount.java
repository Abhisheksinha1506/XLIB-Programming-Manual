package bank.server;

import java.rmi.RemoteException;

public class SavingsAccount extends Account implements RemoteSavingsAccount {
    public SavingsAccount() throws RemoteException {
	super();
    }
}
