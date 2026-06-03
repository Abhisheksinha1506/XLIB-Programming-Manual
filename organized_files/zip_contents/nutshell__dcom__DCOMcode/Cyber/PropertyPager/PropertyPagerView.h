// PropertyPagerView.h : interface of the CPropertyPagerView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROPERTYPAGERVIEW_H__34DEBD8C_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
#define AFX_PROPERTYPAGERVIEW_H__34DEBD8C_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CPropertyPagerView : public CView
{
protected: // create from serialization only
	CPropertyPagerView();
	DECLARE_DYNCREATE(CPropertyPagerView)

// Attributes
public:
	CPropertyPagerDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPropertyPagerView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPropertyPagerView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CPropertyPagerView)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in PropertyPagerView.cpp
inline CPropertyPagerDoc* CPropertyPagerView::GetDocument()
   { return (CPropertyPagerDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYPAGERVIEW_H__34DEBD8C_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
