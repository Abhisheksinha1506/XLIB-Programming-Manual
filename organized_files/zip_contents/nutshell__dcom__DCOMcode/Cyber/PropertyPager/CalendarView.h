#if !defined(AFX_CALENDARVIEW_H__34DEBD95_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
#define AFX_CALENDARVIEW_H__34DEBD95_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_

#include "calendar.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CalendarView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCalendarView view

class CCalendarView : public CView
{
protected:
	CCalendarView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CCalendarView)

// Attributes
public:

// Operations
public:
	CCalendar m_Calendar;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCalendarView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CCalendarView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CCalendarView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALENDARVIEW_H__34DEBD95_6D5D_11D2_87D3_006008CDD9AE__INCLUDED_)
