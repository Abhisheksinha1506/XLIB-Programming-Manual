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
#ifndef MY_HELLO_VIEW_H
#include "MyHelloView.h"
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
		  		  : BApplication("application/x-vnd.dps-alert")
{
    MyHelloWindow  *aWindow;
    BRect           aRect;
// ********* NEW **********	
    BAlert         *alert;
    long            result;
// ********* NEW **********	

    aRect.Set(20, 20, 250, 100);
    aWindow = new MyHelloWindow(aRect);	

// ********* NEW **********	
    alert = new BAlert("", "Close the My Hello window to quit", "OK");
    result = alert->Go();
// ********* NEW **********	
}
