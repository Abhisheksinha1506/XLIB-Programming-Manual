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

#ifndef MY_DRAW_VIEW_H
#include "MyDrawView.h"
#endif

#ifndef _WINDOW_H
#include <Window.h>
#endif

// *** NEW
#define BUTTON_DRAW_MSG         'draw'
#define RADIO_RED_MSG           'rred'
#define RADIO_GREEN_MSG         'rgrn'
#define RADIO_BLACK_MSG         'rblk'
#define TEXT_NUM_CIRCLES_MSG    'crcl'   
#define CHECKBOX_SET_COLOR_MSG  'setc'
// *** NEW

class MyHelloWindow : public BWindow {

	public:
						MyHelloWindow(BRect frame); 
		virtual	bool	QuitRequested();
		virtual void	MessageReceived(BMessage* message);
	
	private:
		MyDrawView		*fMyView;
// *** NEW
		BButton			*fButtonDraw;
		BRadioButton	*fRadioRed;
		BRadioButton	*fRadioGreen;
		BRadioButton	*fRadioBlack;
		BTextControl   	*fTextNumCircles;
		BCheckBox      	*fCheckBoxSetColor;
		int32			fNumCircles;
// *** NEW
};

#endif
