// SecureOcrClient.h : main header file for the SECUREOCRCLIENT application
//

#if !defined(AFX_SECUREOCRCLIENT_H__E0C593C5_27E4_11D2_91B0_006008052F2D__INCLUDED_)
#define AFX_SECUREOCRCLIENT_H__E0C593C5_27E4_11D2_91B0_006008052F2D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CSecureOcrClientApp:
// See SecureOcrClient.cpp for the implementation of this class
//

class CSecureOcrClientApp : public CWinApp
{
public:
	CSecureOcrClientApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSecureOcrClientApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSecureOcrClientApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECUREOCRCLIENT_H__E0C593C5_27E4_11D2_91B0_006008052F2D__INCLUDED_)
