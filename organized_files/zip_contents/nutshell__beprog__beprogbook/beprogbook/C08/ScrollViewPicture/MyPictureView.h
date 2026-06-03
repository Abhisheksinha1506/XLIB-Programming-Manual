/*
	MyDrawView.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloView.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_PICTURE_VIEW_H
#define MY_PICTURE_VIEW_H

#ifndef _VIEW_H
#include <View.h>
#endif


class MyPictureView : public BView {

	public:
              			MyPictureView(BRect frame, char *name); 
		virtual	void  	AttachedToWindow();
		virtual	void  	Draw(BRect updateRect);

	private:
   		BPicture  *fPicture;
};

#endif 
