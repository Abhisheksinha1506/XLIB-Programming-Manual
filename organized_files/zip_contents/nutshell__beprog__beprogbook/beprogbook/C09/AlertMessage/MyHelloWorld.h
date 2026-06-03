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

#define   WINDOW_MAX_MSG  'wdmx'

class MyHelloApplication : public BApplication {

	public:
				MyHelloApplication();
		virtual void	MessageReceived(BMessage* message);
		// ******** NEW
        virtual void ArgvReceived(int32 argc, char **argv);
		// ******** NEW
};

#endif
