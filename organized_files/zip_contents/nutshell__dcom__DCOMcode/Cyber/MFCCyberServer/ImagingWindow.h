#if !defined(AFX_IMAGINGWINDOW_H__A956761A_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_)
#define AFX_IMAGINGWINDOW_H__A956761A_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_

#include "imgedit.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ImagingWindow.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CImagingWindow dialog

class CImagingWindow : public CDialog
{
// Construction
public:
	CImagingWindow(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CImagingWindow)
	enum { IDD = IDD_DIALOG_IMAGING };
	CEdit	m_EditOcrText;
	//}}AFX_DATA
	CImgEdit m_Image;
   CToolBar m_Toolbar;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImagingWindow)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CImagingWindow)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnButtonBrowse();
	afx_msg void OnButtonFitBest();
	afx_msg void OnButtonFitWidth();
	afx_msg void OnButtonOcr();
	afx_msg void OnButtonRotate();
	afx_msg void OnButtonZoom();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMAGINGWINDOW_H__A956761A_6C8F_11D2_87D1_006008CDD9AE__INCLUDED_)
