#if !defined(AFX_CYBERSERVERVIEW_H__34DEBD94_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
#define AFX_CYBERSERVERVIEW_H__34DEBD94_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_

#include "mfccyberserver.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CyberServerView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCyberServerView view

class CCyberServerView : public CView
{
protected:
	CCyberServerView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CCyberServerView)

// Attributes
public:

// Operations
public:
	CMFCCyberServer m_Cyber;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCyberServerView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CCyberServerView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CCyberServerView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CYBERSERVERVIEW_H__34DEBD94_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
