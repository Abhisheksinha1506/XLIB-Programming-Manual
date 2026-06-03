#if !defined(AFX_MFCCYBERSERVERPPG_H__A9567618_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_)
#define AFX_MFCCYBERSERVERPPG_H__A9567618_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// MFCCyberServerPpg.h : Declaration of the CMFCCyberServerPropPage property page class.

////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerPropPage : See MFCCyberServerPpg.cpp.cpp for implementation.

class CMFCCyberServerPropPage : public COlePropertyPage
{
	DECLARE_DYNCREATE(CMFCCyberServerPropPage)
	DECLARE_OLECREATE_EX(CMFCCyberServerPropPage)

// Constructor
public:
	CMFCCyberServerPropPage();

// Dialog Data
	//{{AFX_DATA(CMFCCyberServerPropPage)
	enum { IDD = IDD_PROPPAGE_MFCCYBERSERVER };
	BOOL	m_bShowToolbar;
	//}}AFX_DATA

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Message maps
protected:
	//{{AFX_MSG(CMFCCyberServerPropPage)
		// NOTE - ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MFCCYBERSERVERPPG_H__A9567618_6C8F_11D2_87D1_006008CDD9AE__INCLUDED)
