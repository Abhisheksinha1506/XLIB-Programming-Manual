// ChatServerObj.cpp : Implementation of CChatServerObj
#include "stdafx.h"
#include "ChatServer.h"
#include "ChatServerObj.h"


/////////////////////////////////////////////////////////////////////////////
// CChatServerObj

#include <time.h>
STDMETHODIMP CChatServerObj::Talk(wchar_t *pMessage)
{
   // Format the message
   Lock();
   TCHAR tbuffer [9]; _strtime( tbuffer );
   TCHAR szBuf[1024] ; sprintf(szBuf, "[%s] ", tbuffer) ;
   CComBSTR msg(szBuf) ;
   msg.Append(pMessage) ;
   Unlock();

   // Send the message back to all sinks
   Fire_OnReply(msg);

	return S_OK;
}


