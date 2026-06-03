// This example is from the book Developing Java Beans by Robert Englander. 
// Copyright (c) 1997 O'Reilly & Associates.
// You may study, use, modify, and distribute this example for any purpose.
// This example is provided WITHOUT WARRANTY either expressed or implied.

// Chapter 8 -- The TemperaturePulseListener interface

package BeansBook.Simulator;

// interface for temperature pulse listener
public interface TemperaturePulseListener
         extends java.util.EventListener
{
   // event handler method for temperature pulse
   public void temperaturePulse(TemperaturePulseEvent evt);
}
