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

#ifndef _VIEW_H
#include <View.h>
#endif


// **** these defines are new:
#define   PICTURE_SQUARES   1
#define   PICTURE_CIRCLES   2


class MyDrawView : public BView {

	public:
              			MyDrawView(BRect frame, char *name); 
		virtual	void  	AttachedToWindow();
		virtual	void  	Draw(BRect updateRect);
// ***** this routine is new:
 		void 			SetViewPicture(int32 pictureNum);
 		
// **** this data member (and "private" keyword) is new:
	private:
		BPicture		*fPicture;
};

#endif 
