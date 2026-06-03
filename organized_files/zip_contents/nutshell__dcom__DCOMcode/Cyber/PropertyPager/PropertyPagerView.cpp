// PropertyPagerView.cpp : implementation of the CPropertyPagerView class
//

#include "stdafx.h"
#include "PropertyPager.h"

#include "PropertyPagerDoc.h"
#include "PropertyPagerView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView

IMPLEMENT_DYNCREATE(CPropertyPagerView, CView)

BEGIN_MESSAGE_MAP(CPropertyPagerView, CView)
	//{{AFX_MSG_MAP(CPropertyPagerView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView construction/destruction

CPropertyPagerView::CPropertyPagerView()
{
	// TODO: add construction code here

}

CPropertyPagerView::~CPropertyPagerView()
{
}

BOOL CPropertyPagerView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView drawing

void CPropertyPagerView::OnDraw(CDC* pDC)
{
	CPropertyPagerDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView printing

BOOL CPropertyPagerView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CPropertyPagerView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CPropertyPagerView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView diagnostics

#ifdef _DEBUG
void CPropertyPagerView::AssertValid() const
{
	CView::AssertValid();
}

void CPropertyPagerView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CPropertyPagerDoc* CPropertyPagerView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CPropertyPagerDoc)));
	return (CPropertyPagerDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerView message handlers
