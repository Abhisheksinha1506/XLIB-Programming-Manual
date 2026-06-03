/*
	MyHelloWindow.cpp
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloWindow.cpp
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef _APPLICATION_H
#include <Application.h>
#endif
#ifndef MY_HELLO_VIEW_H
#include "MyHelloView.h"
#endif
#ifndef MY_HELLO_WINDOW_H
#include "MyHelloWindow.h"
#endif


MyHelloWindow::MyHelloWindow(BRect frame)
    : BWindow(frame, "My Hello", B_TITLED_WINDOW, B_NOT_RESIZABLE)
{
    MyHelloView  *aView;
	
    frame.OffsetTo(B_ORIGIN);
    aView = new MyHelloView(frame, "MyHelloView");

    AddChild(aView);
    Show();
}


bool MyHelloWindow::QuitRequested()
{
    // ** NEW
    MyHelloView		*aView; 
	bigtime_t  		microseconds = 1000000;  // one second
   
   	aView = (MyHelloView *)FindView("MyHelloView");
   	if (aView) {
    	aView->MovePenTo(BPoint(20, 60));
		aView->DrawString("Quitting...");
		aView->Invalidate();
	}
    snooze(microseconds);
	// ** NEW

    be_app->PostMessage(B_QUIT_REQUESTED);
    return(TRUE);
}
