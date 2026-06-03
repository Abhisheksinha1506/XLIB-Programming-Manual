// CalendarView.cpp : implementation file
//

#include "stdafx.h"
#include "PropertyPager.h"
#include "CalendarView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCalendarView

IMPLEMENT_DYNCREATE(CCalendarView, CView)

CCalendarView::CCalendarView()
{
}

CCalendarView::~CCalendarView()
{
}


BEGIN_MESSAGE_MAP(CCalendarView, CView)
	//{{AFX_MSG_MAP(CCalendarView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCalendarView drawing

void CCalendarView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CCalendarView diagnostics

#ifdef _DEBUG
void CCalendarView::AssertValid() const
{
	CView::AssertValid();
}

void CCalendarView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCalendarView message handlers

int CCalendarView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
   m_Calendar.Create(0, 0, WS_VISIBLE|WS_CHILD, CRect(), this, ID_CALENDAR);
   
	return 0;
}

void CCalendarView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	
   m_Calendar.MoveWindow(0,0,cx,cy);	
}
