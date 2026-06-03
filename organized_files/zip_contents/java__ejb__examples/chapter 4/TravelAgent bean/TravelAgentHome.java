package com.titan.travelagent;

import java.rmi.RemoteException;
import javax.ejb.CreateException;

public interface TravelAgentHome extends javax.ejb.EJBHome {

    public TravelAgent create()
        throws RemoteException, CreateException;

}
