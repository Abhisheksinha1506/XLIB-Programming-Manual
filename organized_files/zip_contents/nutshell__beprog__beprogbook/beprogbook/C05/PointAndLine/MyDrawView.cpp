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
   BPoint   point1;
   BPoint   point2;
      
   point1.Set(100.0, 80.0);
   point2.Set(300.0, 80.0);

   StrokeLine(point1, point2);

   MovePenTo(point1);
   MovePenBy(0.0, 130.0);
   StrokeLine(point2);
   
}













