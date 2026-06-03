import java.rmi.RemoteException;
import javax.ejb.SessionContext;


public class SessionAdapter implements javax.ejb.SessionBean {
    public SessionContext ejbContext;

    public void ejbActivate() throws RemoteException {}
    public void ejbPassivate() throws RemoteException {}
    public void ejbRemove() throws RemoteException {}

    public void setSessionContext(SessionContext ctx) {
            ejbContext = ctx;
    }
    public SessionContext getEJBContext(){
            return ejbContext;
    }
}
