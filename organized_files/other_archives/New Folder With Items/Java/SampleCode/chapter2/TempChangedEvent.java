// This example is from the book Developing Java Beans by Robert Englander. 
// Copyright (c) 1997 O'Reilly & Associates.
// You may study, use, modify, and distribute this example for any purpose.
// This example is provided WITHOUT WARRANTY either expressed or implied.

// Chapter 2 -- The TempChangedEvent class

package BeansBook.Simulator;

public class TempChangedEvent extends java.util.EventObject
{
   // the new temperature value in Celsius
   protected double theTemperature;

   // constructor
   public TempChangedEvent(Object source, double temperature)
   {
      // pass the source object to the superclass
      super(source);

      // save the new temperature
      theTemperature = temperature;
   }

   // get the temperature value
   public double getTemperature()
   {
      return theTemperature;
   }
}
