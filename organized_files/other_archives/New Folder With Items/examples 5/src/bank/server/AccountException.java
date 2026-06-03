package bank.server;

public class AccountException extends Exception {
    public AccountException() {
        this("An exception for no reason whatsoever.");
    }

    public AccountException(String reason) {
        super(reason);
    }
}
