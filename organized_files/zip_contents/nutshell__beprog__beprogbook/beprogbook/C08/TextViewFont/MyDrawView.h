/*
	MyDrawView.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloView.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_DRAW_VIEW_H
#define MY_DRAW_VIEW_H

#ifndef MY_TEXT_VIEW_H
#include "MyTextView.h"
#endif

#ifndef _VIEW_H
#include <View.h>
#endif


class MyDrawView : public BView {

	public:
              			MyDrawView(BRect frame, char *name); 
		virtual	void  	AttachedToWindow();
		virtual	void  	Draw(BRect updateRect);

	private:
		// *** New: Changed from BTextView to MyTextView
		MyTextView		*fTextView;
};

#endif 
