// ChatClientDlg.h : header file
//

#if !defined(AFX_CHATCLIENTDLG_H__3284B623_6893_11D2_87CE_006008CDD9AE__INCLUDED_)
#define AFX_CHATCLIENTDLG_H__3284B623_6893_11D2_87CE_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CChatClientDlg dialog

#include "ChatServerBroker.h"

class CChatClientDlg : public CDialog
{
// Construction
public:
	CChatClientDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CChatClientDlg)
	enum { IDD = IDD_CHATCLIENT_DIALOG };
	CButton	m_Send;
	CButton	m_Exit;
	CButton	m_Join;
	CButton	m_Connect;
	CEdit	m_Message;
	CListBox	m_Conversation;
	CComboBox	m_Discussion;
	CEdit	m_Alias;
	CEdit	m_Broker;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChatClientDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

   virtual void OnCancel();

	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CChatClientDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnButtonConnect();
	afx_msg void OnButtonExit();
	afx_msg void OnButtonJoin();
	afx_msg void OnButtonSend();
	afx_msg void OnChangeEditBroker();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	DWORD m_dwCookie;
	ISendMessage * m_pSendMessage;
	IDiscussions * m_pBroker;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHATCLIENTDLG_H__3284B623_6893_11D2_87CE_006008CDD9AE__INCLUDED_)
