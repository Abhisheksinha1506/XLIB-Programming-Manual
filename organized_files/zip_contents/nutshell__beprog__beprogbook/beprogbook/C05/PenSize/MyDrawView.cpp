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
   BRect  rect1(20.0, 20.0, 60.0, 100.0);
   BRect  rect2(80.0, 20.0, 120.0, 100.0);
   BRect  rect3(140.0, 20.0, 180.0, 100.0);
   BRect  rect5(200.0, 20.0, 240.0, 100.0);
   BRect  rect8(260.0, 20.0,  2d.e2r40.0e*r40.0e*r40.0e}terect8   PenFont(bct  rect8Stroke260.ct re1  rect8rect8   PenFont(2ct  rect8Stroke260.ct re2  rect8rect8   PenFont(3ct  rect8Stroke260.ct re3  rect8rect8   PenFont(5ct  rect8Stroke260.ct re5  rect8rect8   PenFont(8ct  rect8Stroke260.ct re8  rect8rect8   PenFont(12ct  rect8Stroke260.ct rebe_bold_font)t)t)t)t)t)t)t)t)t)t)t)