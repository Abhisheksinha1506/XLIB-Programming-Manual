/*
	MyHelloWorld.cpp
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloWorld.cpp
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_HELLO_WINDOW_H
#include "MyHelloWindow.h"
#endif
#ifndef MY_HELLO_WORLD_H
#include "MyHelloWorld.h"
#endif


main()
{	
    MyHelloApplication *myApplication;

    myApplication = new MyHelloApplication();
    myApplication->Run();
	
    delete(myApplication);
    return(0);
}

MyHelloApplication::MyHelloApplication()
		  		  : BApplication("application/x-dps-twoapps")
{
    BRect	   		aRect;
 	MyHelloWindow  *theWindow;
	
    aRect.Set(20, 30, 220, 130);
    theWindow = new MyHelloWindow(aRect);	
}



void MyHelloApplication::MessageReceived(BMessage* message)
{
	switch (message->what) {
	
		case MOVE_WINDOWS_MSG:
			BWindow        *theWindow;
			
		    message->FindPointer("oldWindow", &theWindow);
		    theWindow->MoveBy(30.0, 30.0);
			break;
	}
}