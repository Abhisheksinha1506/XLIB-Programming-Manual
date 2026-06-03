// PropertyPager.h : main header file for the PROPERTYPAGER application
//

#if !defined(AFX_PROPERTYPAGER_H__34DEBD84_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
#define AFX_PROPERTYPAGER_H__34DEBD84_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerApp:
// See PropertyPager.cpp for the implementation of this class
//

class CPropertyPagerApp : public CWinApp
{
public:
	CPropertyPagerApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPagerApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CPropertyPagerApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGER_H__34DEBD84_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
