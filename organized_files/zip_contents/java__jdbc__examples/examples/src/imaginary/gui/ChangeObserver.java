/**
 * This class is implemented by panels that wish to have
 * asynchronous notification of observable changes.
 */
package imaginary.gui;

public interface ChangeObserver {
    /**
     * This method gets called to signify that a change has occurred
     * in an observed object.
     */
    public abstract void observeChange();
}
