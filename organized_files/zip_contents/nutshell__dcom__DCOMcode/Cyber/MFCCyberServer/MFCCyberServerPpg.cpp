// MFCCyberServerPpg.cpp : Implementation of the CMFCCyberServerPropPage property page class.

#include "stdafx.h"
#include "MFCCyberServer.h"
#include "MFCCyberServerPpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CMFCCyberServerPropPage, COlePropertyPage)


/////////////////////////////////////////////////////////////////////////////
// Message map

BEGIN_MESSAGE_MAP(CMFCCyberServerPropPage, COlePropertyPage)
	//{{AFX_MSG_MAP(CMFCCyberServerPropPage)
	// NOTE - ClassWizard will add and remove message map entries
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Initialize class factory and guid

IMPLEMENT_OLECREATE_EX(CMFCCyberServerPropPage, "MFCCYBERSERVER.MFCCyberServerPropPage.1",
	0xa9567609, 0x6c8f, 0x11d2, 0x87, 0xd1, 0, 0x60, 0x8, 0xcd, 0xd9, 0xae)


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerPropPage::CMFCCyberServerPropPageFactory::UpdateRegistry -
// Adds or removes system registry entries for CMFCCyberServerPropPage

BOOL CMFCCyberServerPropPage::CMFCCyberServerPropPageFactory::UpdateRegistry(BOOL bRegister)
{
	if (bRegister)
		return AfxOleRegisterPropertyPageClass(AfxGetInstanceHandle(),
			m_clsid, IDS_MFCCYBERSERVER_PPG);
	else
		return AfxOleUnregisterClass(m_clsid, NULL);
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerPropPage::CMFCCyberServerPropPage - Constructor

CMFCCyberServerPropPage::CMFCCyberServerPropPage() :
	COlePropertyPage(IDD, IDS_MFCCYBERSERVER_PPG_CAPTION)
{
	//{{AFX_DATA_INIT(CMFCCyberServerPropPage)
	m_bShowToolbar = FALSE;
	//}}AFX_DATA_INIT
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerPropPage::DoDataExchange - Moves data between page and properties

void CMFCCyberServerPropPage::DoDataExchange(CDataExchange* pDX)
{
	//{{AFX_DATA_MAP(CMFCCyberServerPropPage)
	DDP_Check(pDX, IDC_CHECK_SHOWTOOLBAR, m_bShowToolbar, _T("ShowToolbar") );
	DDX_Check(pDX, IDC_CHECK_SHOWTOOLBAR, m_bShowToolbar);
	//}}AFX_DATA_MAP
	DDP_PostProcessing(pDX);
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerPropPage message handlers
