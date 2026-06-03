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

MyDrawView::MyDrawView(BRect rect, char *name)
    : BView(rect, name, B_FOLLOW_ALL, B_WILL_DRAW)
{
}


void MyDrawView::AttachedToWindow() 
{
    SetFont(be_bold_font); 
    SetFontSize(12);
}


void MyDrawView::Draw(BRect)
{
    // ** new
   BRect   aRect;
      
   aRect.Set(30.0, 30.0, 130.0, 130.0);

   StrokeRoundRect(aRect, 20.0, 20.0);

   aRect.Set(200.0, 30.0, 250.0, 130.0);
   FillRoundRect(aRect, 30.0, 30.0);
}













