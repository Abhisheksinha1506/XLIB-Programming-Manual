/*
	MyHelloWorld.h
	Dan Parks Sydow
	1997
	
	Based on source code from:
	HelloWorld.h
	Copyright 1995 Be Incorporated, All Rights Reserved.
*/

#ifndef MY_HELLO_WORLD_H
#define MY_HELLO_WORLD_H

#ifndef _APPLICATION_H
#include <Application.h>
#endif

class MyHelloApplication : public BApplication {

	public:
				MyHelloApplication();

// *** NEW	
		void	DoWindowStuff();
// *** NEW	
		
	private:
		MyHelloWindow	*fMyWindow;
};

#endif
