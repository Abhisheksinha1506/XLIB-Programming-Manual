#if !defined(AFX_MFCCYBERSERVER_H__A956760E_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_)
#define AFX_MFCCYBERSERVER_H__A956760E_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// MFCCyberServer.h : main header file for MFCCYBERSERVER.DLL

#if !defined( __AFXCTL_H__ )
	#error include 'afxctl.h' before including this file
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerApp : See MFCCyberServer.cpp for implementation.

class CMFCCyberServerApp : public COleControlModule
{
public:
	BOOL InitInstance();
	int ExitInstance();
};

extern const GUID CDECL _tlid;
extern const WORD _wVerMajor;
extern const WORD _wVerMinor;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MFCCYBERSERVER_H__A956760E_6C8F_11D2_87D1_006008CDD9AE__INCLUDED)
