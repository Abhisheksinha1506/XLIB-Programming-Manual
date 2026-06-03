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
    MyHelloWindow  *aWindow;
    BRect           aRect;
	MyHelloWindow 	*frontWindow;
	
    aRect.Set(20, 30, 250, 100);
    aWindow = new MyHelloWindow(aRect);	
    aWindow = new MyHelloWindow(aRect);	
    aWindow = new MyHelloWindow(aRect);	

	frontWindow = (MyHelloWindow *)GetFrontWindow();
	if (frontWindow)
		frontWindow->MoveBy(100, 100);
}


BWindow * MyHelloApplication::GetFrontWindow()
{
	BWindow		*theWindow;
	BWindow		*frontWindow = NULL;
	int32		i = 0;

	while (theWindow = be_app->WindowAt(i++)) {
		if (theWindow->IsFront())
		   frontWindow = theWindow;
	}
	return frontWindow;
}
