/*
	HelloView.cpp
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef HELLO_VIEW_H
#include "HelloView.h"
#endif

HelloView::HelloView(BRect rect, char *name)
	   	   : BView(rect, name, B_FOLLOW_ALL, B_WILL_DRAW)
{
}


void HelloView::AttachedToWindow()
{
	SetFont(be_bold_font);
	SetFontSize(24);
}


void HelloView::Draw(BRect)
{
	MovePenTo(BPoint(10, 30));
	DrawString("Hello, World!");
}
