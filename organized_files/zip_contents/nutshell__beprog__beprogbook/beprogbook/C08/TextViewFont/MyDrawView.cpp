/*
	MyDrawView.cpp
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloView.cpp
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_DRAW_VIEW_H
#include "MyDrawView.h"
#endif

#ifndef MY_TEXT_VIEW_H
#include "MyTextView.h"
#endif


#define   TEXT_INSET   3.0

BRect  viewFrame(20.0, 20.0, 220.0, 80.0);


MyDrawView::MyDrawView(BRect rect, char *name)
    : BView(rect, name, B_FOLLOW_ALL, B_WILL_DRAW)
{
	BRect  textBounds;
	
	textBounds.left = TEXT_INSET;
	textBounds.right = viewFrame.right - viewFrame.left - TEXT_INSET;
	textBounds.top = TEXT_INSET;
	textBounds.bottom = viewFrame.bottom - viewFrame.top - TEXT_INSET;

	fTextView = new MyTextView(viewFrame, "MyTextView", textBounds);
//	fTextView = new BTextView(viewFrame, "MyTextView", textBounds,
//           B_FOLLOW_NONE, B_WILL_DRAW);
	AddChild(fTextView);

	viewFrame.InsetBy(-2.0, -2.0);

	//	comment this out to force all text to change when menu item is selected:
    fTextView->SetStylable(true);
}


void MyDrawView::AttachedToWindow() 
{
    SetFont(be_bold_font); 
    SetFontSize(12);

	fTextView->MakeFocus();
}


void MyDrawView::Draw(BRect)
{
	StrokeRect(viewFrame);
}

