// SecureOcrClientDlg.h : header file
//

#if !defined(AFX_SECUREOCRCLIENTDLG_H__E0C593C7_27E4_11D2_91B0_006008052F2D__INCLUDED_)
#define AFX_SECUREOCRCLIENTDLG_H__E0C593C7_27E4_11D2_91B0_006008052F2D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CSecureOcrClientDlg dialog

class CSecureOcrClientDlg : public CDialog
{
// Construction
public:
	CString m_strLocalComputerName;
	CSecureOcrClientDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CSecureOcrClientDlg)
	enum { IDD = IDD_SECUREOCRCLIENT_DIALOG };
	CComboBox	m_ctrlAuthLevel;
	CString	m_strUserID;
	CString	m_strPassword;
	CString	m_strServer;
	CString	m_strDomain;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSecureOcrClientDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CSecureOcrClientDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnOk();
	afx_msg void OnChangeEditServer();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECUREOCRCLIENTDLG_H__E0C593C7_27E4_11D2_91B0_006008052F2D__INCLUDED_)
