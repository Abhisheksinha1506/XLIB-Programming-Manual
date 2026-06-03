// CyberServerView.cpp : implementation file
//

#include "stdafx.h"
#include "PropertyPager.h"
#include "CyberServerView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCyberServerView

IMPLEMENT_DYNCREATE(CCyberServerView, CView)

CCyberServerView::CCyberServerView()
{
}

CCyberServerView::~CCyberServerView()
{
}


BEGIN_MESSAGE_MAP(CCyberServerView, CView)
	//{{AFX_MSG_MAP(CCyberServerView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCyberServerView drawing

void CCyberServerView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CCyberServerView diagnostics

#ifdef _DEBUG
void CCyberServerView::AssertValid() const
{
	CView::AssertValid();
}

void CCyberServerView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCyberServerView message handlers

int CCyberServerView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
   m_Cyber.Create(0, 0, WS_VISIBLE|WS_CHILD, CRect(), this, ID_CYBER);
   
	return 0;
}

void CCyberServerView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	
   m_Cyber.MoveWindow(0,0,cx,cy);	
}
