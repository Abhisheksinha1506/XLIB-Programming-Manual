// PropertyPagerDoc.cpp : implementation of the CPropertyPagerDoc class
//

#include "stdafx.h"
#include "PropertyPager.h"

#include "PropertyPagerDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerDoc

IMPLEMENT_DYNCREATE(CPropertyPagerDoc, CDocument)

BEGIN_MESSAGE_MAP(CPropertyPagerDoc, CDocument)
	//{{AFX_MSG_MAP(CPropertyPagerDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerDoc construction/destruction

CPropertyPagerDoc::CPropertyPagerDoc()
{
	// TODO: add one-time construction code here

}

CPropertyPagerDoc::~CPropertyPagerDoc()
{
}

BOOL CPropertyPagerDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerDoc serialization

void CPropertyPagerDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerDoc diagnostics

#ifdef _DEBUG
void CPropertyPagerDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CPropertyPagerDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPropertyPagerDoc commands
