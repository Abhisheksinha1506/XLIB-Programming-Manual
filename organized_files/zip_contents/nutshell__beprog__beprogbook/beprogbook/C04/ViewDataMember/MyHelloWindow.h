/*
	MyHelloWindow.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloWindow.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_HELLO_WINDOW_H
#define MY_HELLO_WINDOW_H

#ifndef MY_HELLO_VIEW_H
#include "MyHelloView.h"
#endif

#ifndef _WINDOW_H
#include <Window.h>
#endif

class MyHelloWindow : public BWindow {

	public:
						MyHelloWindow(BRect frame); 
		virtual	bool	QuitRequested();
		
// ** NEW
		void SetHelloViewFont(BFont newFont, int32 newSize);
// ** NEW
	
	private:
		MyHelloView		*fMyView;
};

#endif
