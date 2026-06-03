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
		  		  : BApplication("application/x-dps-mywd")
{
    BRect	aRect;

    aRect.Set(20, 30, 250, 100);
    fMyWindow = new MyHelloWindow(aRect);	
// *** NEW
    DoWindowStuff();
// *** NEW
}

// *** NEW	-- a test routine for trying out different stuff on a window
// Here we slide the window diagonally down and right, 200 pixels in each 
// direction. Actually looks kind of cool, because it really does "glide".
void  MyHelloApplication::DoWindowStuff()
{
	int16	i;
    
	for (i=0; i<200; i++) {
		fMyWindow->MoveBy(1.0, 1.0);
	}
}
// *** NEW	
