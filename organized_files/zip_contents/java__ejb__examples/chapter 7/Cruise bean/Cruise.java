package com.titan.cruise;

import com.titan.ship.Ship;

import java.rmi.RemoteException;

public interface Cruise extends javax.ejb.EJBObject {

    public String getName( )throws RemoteException;
    public void setName(String name)throws RemoteException;
    public int getShipID()throws RemoteException;
    public void setShipID(int shipID)throws RemoteException;
    
}