package com.titan.customer;
import java.rmi.RemoteException;

public interface Customer extends javax.ejb.EJBObject {

    public String getLastName() throws RemoteException;
    public void setLastName(String name) throws RemoteException;
    public String getFirstName() throws RemoteException;
    public void setFirstName(String name) throws RemoteException;
    public String getMiddleName() throws RemoteException;
    public void setMiddleName(String name) throws RemoteException;

}