/*
	MyHelloView.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloView.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_HELLO_VIEW_H
#define MY_HELLO_VIEW_H

#ifndef _VIEW_H
#include <View.h>
#endif

class MyHelloView : public BView {

public:
              MyHelloView(BRect frame, char *name); 
virtual	void  AttachedToWindow();
virtual	void  Draw(BRect updateRect);
virtual	void	MouseDown(BPoint point);
// ** NEW
virtual void  KeyDown(const char *bytes, int32 numBytes);
// ** NEW
};

#endif 
