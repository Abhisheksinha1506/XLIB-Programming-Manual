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
#ifndef MY_HELLO_WINDOW_H
#include "MyHelloWindow.h"
#endif
#ifndef MY_DRAW_VIEW_H
#include "MyDrawView.h"
#endif

#define   MENU_BAR_HEIGHT   18.0


MyHelloWindow::MyHelloWindow(BRect frame)
    : BWindow(frame, "My Hello", B_TITLED_WINDOW, B_NOT_ZOOMABLE)
{
	frame.OffsetTo(B_ORIGIN);
	frame.top += MENU_BAR_HEIGHT + 1.0;

    fMyView = new MyDrawView(frame, "MyDrawView");
    AddChild(fMyView);

	BMenu		*menu;
	BMenuItem	*menuItem;
	BRect		menuBarRect;

	menuBarRect.Set(0.0, 0.0, 10000.0, MENU_BAR_HEIGHT);
	fMenuBar = new BMenuBar(menuBarRect, "MenuBar");
	AddChild(fMenuBar);
	
	menu = new BMenu("Text");
	fMenuBar->AddItem(menu);
// changed next line to include "menuItem =" in parameter
	menu->AddItem(menuItem = new BMenuItem("Alter Text", new BMessage(FONT_TEST_MSG)));
// new
	menuItem->SetTarget(NULL, this);

	Show();
}


bool MyHelloWindow::QuitRequested()
{
    be_app->PostMessage(B_QUIT_REQUESTED);

    return(true);
}


void MyHelloWindow::MessageReceived(BMessage* message)
{
	switch(message->what)
	{
//		case FONT_TEST_MSG:
//			fMyView->MessageReceived(message);
//		  	beep();
		  	break;

		default:
			BWindow::MessageReceived(message);
	}
}
