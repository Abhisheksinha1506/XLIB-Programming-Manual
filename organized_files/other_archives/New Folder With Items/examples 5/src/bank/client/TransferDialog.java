package bank.client;

import bank.server.RemoteAccount;
import bank.server.RemoteCustomer;
import java.awt.Button;
import java.awt.Choice;
import java.awt.Color;
import java.awt.Dialog;
import java.awt.Event;
import java.awt.Frame;
import java.awt.Label;
import java.awt.Rectangle;
import java.awt.TextField;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.TextEvent;
import java.awt.event.TextListener;
import java.rmi.RemoteException;

public class TransferDialog extends Dialog
implements ActionListener, TextListener {
    private RemoteAccount  account        = null;
    private Choice         account_choice = null;
    private Label          account_label  = null;
    private TextField      amount_field   = null;
    private Label          amount_label   = null;
    private RemoteCustomer customer       = null;
    private Button         ok_button      = null;
    private Button         cancel_button  = null;

    public TransferDialog(Frame parent, boolean modal, RemoteAccount acct) {
        super(parent, modal);
        setTitle("Transfer Funds");
        setLayout(null);
        addNotify();
        resize(insets().left + insets().right + 284,insets().top +
               insets().bottom + 149);
        setBackground(new Color(12632256));
        try {
            account = acct;
            customer = account.getCustomer();
            { // amount
                amount_label = new Label("Amount:",Label.RIGHT);
                amount_label.reshape(insets().left + 48,insets().top + 12,
                                     60, 24);
                add(amount_label);
                amount_field = new TextField();
                amount_field.addTextListener(this);
                amount_field.reshape(insets().left + 120,insets().top + 12,
                                     120, 24);
                add(amount_field);
            }
            { // account ID
                RemoteAccount[] accts = customer.getAccounts();
                
                account_label = new Label("To account:");
                account_label.reshape(insets().left + 24,insets().top + 48,
                                      84, 24);
                add(account_label);
                account_choice = new Choice();
                for(int i=0; i<accts.length; i++) {
                    if( accts[i].hashCode() == account.hashCode() ) {
                        continue;
                    }
                    account_choice.addItem("" + accts[i].getId());
                }
                if( accts.length < 2 ) {
                    ok_button.enable(false);
                }
                add(account_choice);
                account_choice.reshape(insets().left + 120,insets().top + 48,
                                       120, 21);
            }
            { // buttons
                ok_button = new Button("OK");
                ok_button.addActionListener(this);
                ok_button.reshape(insets().left + 60,insets().top + 108,60,24);
                add(ok_button);
                cancel_button = new Button("Cancel");
                cancel_button.addActionListener(this);
                cancel_button.reshape(insets().left + 168,insets().top + 108,
                                      60, 24);
                add(cancel_button);
            }
        }
        catch( RemoteException e ) {
            e.printStackTrace();
        }
    }

    public synchronized void actionPerformed(ActionEvent event) {
        hide();
        if( event.getSource() == ok_button ) {
            BankClient frame = (BankClient)getParent();
            RemoteAccount[] accts;
            float amount;
            int id;

            try {
                id = Integer.parseInt(account_choice.getSelectedItem());
                amount = (Float.valueOf(amount_field.getText())).floatValue();
            }
            catch( NumberFormatException e ) {
                e.printStackTrace();
                return;
            }
            try {
                accts = customer.getAccounts();
                for(int i=0; i<accts.length; i++) {
                    if( accts[i].getId() == id ) {
                        frame.transfer(amount, account, accts[i]);
                        return;
                    }
                }
            }
            catch( RemoteException e ) {
                e.printStackTrace();
                return;
            }
            
        }
    }

    public synchronized void textValueChanged(TextEvent event) {
        String txt = amount_field.getText();
        float amount;

        if( txt.length() < 1 ) {
            ok_button.enable(false);
            return;
        }
        try {
            String sel = account_choice.getSelectedItem();

            amount = (Float.valueOf(txt)).floatValue();
            if( sel != null && sel.length() > 0 ) {
                ok_button.enable(true);
            }
            else {
                ok_button.enable(false);
            }
        }
        catch( NumberFormatException e ) {
            ok_button.enable(false);
        }
    }
}
