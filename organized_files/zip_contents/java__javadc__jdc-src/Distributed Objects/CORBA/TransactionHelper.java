/*
 * File: ./Examples/TransactionHelper.java
 * From: BankServer.idl
 * Date: Sun Jun 15 14:12:50 1997
 *   By: idltojava JavaIDL Wed Mar 5 17:02:26 1997
 */

package Examples;
public final class TransactionHelper {
     // It is useless to have instances of this class
     private TransactionHelper() { }

    public static void __write(org.omg.CORBA.portable.OutputStream out, Examples.Transaction that) {
        out.write_Object(that);
    }
    public static Examples.Transaction __read(org.omg.CORBA.portable.InputStream in) {
        return Examples.TransactionHelper.narrow(in.read_Object());
    }
   public static Examples.Transaction extract(org.omg.CORBA.Any a) {
     org.omg.CORBA.portable.InputStream in = a.get_input_stream();
     return __read(in);
   }
   public static void insert(org.omg.CORBA.Any a, Examples.Transaction that) {
     org.omg.CORBA.portable.OutputStream out = a.create_output_stream();
     a.type(type());
     __write(out, that);
     a.read_value(out.get_input_stream(), type());
   }
   private static org.omg.CORBA.TypeCode _tc;
   synchronized public static org.omg.CORBA.TypeCode type() {
          if (_tc == null)
             _tc = org.omg.CORBA.ORB.init().create_interface_tc(id(), "Transaction");
      return _tc;
   }
   public static String id() {
       return "IDL:Examples/Transaction:1.0";
   }
   public static boolean _is_a(org.omg.CORBA.Object that)
 {
        if (that == null)
           return true;
	else 
           return that._is_a(id());
   }
   public static Examples.Transaction narrow(org.omg.CORBA.Object that)
	    throws org.omg.CORBA.BAD_PARAM {
        if (that == null)
            return null;
        if (that instanceof Examples.Transaction)
            return (Examples.Transaction) that;
	if (!_is_a(that)) {
	    throw new org.omg.CORBA.BAD_PARAM();
	}
        org.omg.CORBA.portable.Delegate dup = ((org.omg.CORBA.portable.ObjectImpl)that)._get_delegate();
        Examples.Transaction result = new Examples._TransactionStub(dup);
        return result;
   }
}
