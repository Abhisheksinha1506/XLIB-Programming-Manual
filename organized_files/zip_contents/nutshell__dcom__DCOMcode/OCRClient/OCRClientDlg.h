// OCRClientDlg.h : header file
//

#if !defined(AFX_OCRCLIENTDLG_H__926AC9CB_6C4A_11D2_87D1_006008CDD9AE__INCLUDED_)
#define AFX_OCRCLIENTDLG_H__926AC9CB_6C4A_11D2_87D1_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// COCRClientDlg dialog

class COCRClientDlg : public CDialog
{
// Construction
public:
	COCRClientDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(COCRClientDlg)
	enum { IDD = IDD_OCRCLIENT_DIALOG };
	CString	m_strServerName;
	CString	m_strImageFileLocation;
	CString	m_strOCRResults;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COCRClientDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(COCRClientDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTypeLib();
	afx_msg void OnCompiler();
	afx_msg void OnManual();
	afx_msg void OnReuseManual();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OCRCLIENTDLG_H__926AC9CB_6C4A_11D2_87D1_006008CDD9AE__INCLUDED_)
