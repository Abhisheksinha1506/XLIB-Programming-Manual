// PropertyPagerDoc.h : interface of the CPropertyPagerDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROPERTYPAGERDOC_H__34DEBD8A_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
#define AFX_PROPERTYPAGERDOC_H__34DEBD8A_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CPropertyPagerDoc : public CDocument
{
protected: // create from serialization only
	CPropertyPagerDoc();
	DECLARE_DYNCREATE(CPropertyPagerDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPagerDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPropertyPagerDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CPropertyPagerDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGERDOC_H__34DEBD8A_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
