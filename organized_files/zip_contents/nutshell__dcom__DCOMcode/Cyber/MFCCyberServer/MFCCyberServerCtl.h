#if !defined(AFX_MFCCYBERSERVERCTL_H__A9567616_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_)
#define AFX_MFCCYBERSERVERCTL_H__A9567616_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_

#include "ImagingWindow.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// MFCCyberServerCtl.h : Declaration of the CMFCCyberServerCtrl ActiveX Control class.

/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl : See MFCCyberServerCtl.cpp for implementation.

class CMFCCyberServerCtrl : public COleControl
{
	DECLARE_DYNCREATE(CMFCCyberServerCtrl)

// Constructor
public:
	CMFCCyberServerCtrl();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMFCCyberServerCtrl)
	public:
	virtual void OnDraw(CDC* pdc, const CRect& rcBounds, const CRect& rcInvalid);
	virtual void DoPropExchange(CPropExchange* pPX);
	virtual void OnResetState();
	//}}AFX_VIRTUAL

// Implementation
protected:
	~CMFCCyberServerCtrl();

	DECLARE_OLECREATE_EX(CMFCCyberServerCtrl)    // Class factory and guid
	DECLARE_OLETYPELIB(CMFCCyberServerCtrl)      // GetTypeInfo
	DECLARE_PROPPAGEIDS(CMFCCyberServerCtrl)     // Property page IDs
	DECLARE_OLECTLTYPE(CMFCCyberServerCtrl)		// Type name and misc status

// Message maps
	//{{AFX_MSG(CMFCCyberServerCtrl)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

// Dispatch maps
	//{{AFX_DISPATCH(CMFCCyberServerCtrl)
	BOOL m_showToolbar;
	afx_msg void OnShowToolbarChanged();
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()

	afx_msg void AboutBox();

// Event maps
	//{{AFX_EVENT(CMFCCyberServerCtrl)
	//}}AFX_EVENT
	DECLARE_EVENT_MAP()

// Dispatch and event IDs
public:
	CImagingWindow m_ImagingWindow;
	enum {
	//{{AFX_DISP_ID(CMFCCyberServerCtrl)
	dispidShowToolbar = 1L,
	//}}AFX_DISP_ID
	};
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MFCCYBERSERVERCTL_H__A9567616_6C8F_11D2_87D1_006008CDD9AE__INCLUDED)
