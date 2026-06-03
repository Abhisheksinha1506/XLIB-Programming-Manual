/*
	MyDrawView.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloView.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_TEXT_VIEW_H
#define MY_TEXT_VIEW_H

#ifndef _VIEW_H
#include <View.h>
#endif


// *********** NEW ************		
#define   FONT_TEST_MSG      	'fntt'


class MyTextView : public BTextView {

	public:
              			MyTextView(BRect viewFrame, char *name, BRect textBounds); 
//		virtual	void  	AttachedToWindow();
//		virtual	void  	Draw(BRect updateRect);
		// *********** NEW ************		
		virtual void	MessageReceived(BMessage* message);
};

#endif 
