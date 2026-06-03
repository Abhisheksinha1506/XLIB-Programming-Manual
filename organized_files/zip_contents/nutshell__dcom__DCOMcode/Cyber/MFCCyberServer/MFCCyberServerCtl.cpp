// MFCCyberServerCtl.cpp : Implementation of the CMFCCyberServerCtrl ActiveX Control class.

#include "stdafx.h"
#include "MFCCyberServer.h"
#include "MFCCyberServerCtl.h"
#include "MFCCyberServerPpg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CMFCCyberServerCtrl, COleControl)


/////////////////////////////////////////////////////////////////////////////
// Message map

BEGIN_MESSAGE_MAP(CMFCCyberServerCtrl, COleControl)
	//{{AFX_MSG_MAP(CMFCCyberServerCtrl)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_OLEVERB(AFX_IDS_VERB_PROPERTIES, OnProperties)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Dispatch map

BEGIN_DISPATCH_MAP(CMFCCyberServerCtrl, COleControl)
	//{{AFX_DISPATCH_MAP(CMFCCyberServerCtrl)
	DISP_PROPERTY_NOTIFY(CMFCCyberServerCtrl, "ShowToolbar", m_showToolbar, OnShowToolbarChanged, VT_BOOL)
	//}}AFX_DISPATCH_MAP
	DISP_FUNCTION_ID(CMFCCyberServerCtrl, "AboutBox", DISPID_ABOUTBOX, AboutBox, VT_EMPTY, VTS_NONE)
END_DISPATCH_MAP()


/////////////////////////////////////////////////////////////////////////////
// Event map

BEGIN_EVENT_MAP(CMFCCyberServerCtrl, COleControl)
	//{{AFX_EVENT_MAP(CMFCCyberServerCtrl)
	// NOTE - ClassWizard will add and remove event map entries
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_EVENT_MAP
END_EVENT_MAP()


/////////////////////////////////////////////////////////////////////////////
// Property pages

// TODO: Add more property pages as needed.  Remember to increase the count!
BEGIN_PROPPAGEIDS(CMFCCyberServerCtrl, 1)
	PROPPAGEID(CMFCCyberServerPropPage::guid)
END_PROPPAGEIDS(CMFCCyberServerCtrl)


/////////////////////////////////////////////////////////////////////////////
// Initialize class factory and guid

IMPLEMENT_OLECREATE_EX(CMFCCyberServerCtrl, "MFCCYBERSERVER.MFCCyberServerCtrl.1",
	0xa9567608, 0x6c8f, 0x11d2, 0x87, 0xd1, 0, 0x60, 0x8, 0xcd, 0xd9, 0xae)


/////////////////////////////////////////////////////////////////////////////
// Type library ID and version

IMPLEMENT_OLETYPELIB(CMFCCyberServerCtrl, _tlid, _wVerMajor, _wVerMinor)


/////////////////////////////////////////////////////////////////////////////
// Interface IDs

const IID BASED_CODE IID_DMFCCyberServer =
		{ 0xa9567606, 0x6c8f, 0x11d2, { 0x87, 0xd1, 0, 0x60, 0x8, 0xcd, 0xd9, 0xae } };
const IID BASED_CODE IID_DMFCCyberServerEvents =
		{ 0xa9567607, 0x6c8f, 0x11d2, { 0x87, 0xd1, 0, 0x60, 0x8, 0xcd, 0xd9, 0xae } };


/////////////////////////////////////////////////////////////////////////////
// Control type information

static const DWORD BASED_CODE _dwMFCCyberServerOleMisc =
	OLEMISC_ACTIVATEWHENVISIBLE |
	OLEMISC_SETCLIENTSITEFIRST |
	OLEMISC_INSIDEOUT |
	OLEMISC_CANTLINKINSIDE |
	OLEMISC_RECOMPOSEONRESIZE;

IMPLEMENT_OLECTLTYPE(CMFCCyberServerCtrl, IDS_MFCCYBERSERVER, _dwMFCCyberServerOleMisc)


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::CMFCCyberServerCtrlFactory::UpdateRegistry -
// Adds or removes system registry entries for CMFCCyberServerCtrl

BOOL CMFCCyberServerCtrl::CMFCCyberServerCtrlFactory::UpdateRegistry(BOOL bRegister)
{
	// TODO: Verify that your control follows apartment-model threading rules.
	// Refer to MFC TechNote 64 for more information.
	// If your control does not conform to the apartment-model rules, then
	// you must modify the code below, changing the 6th parameter from
	// afxRegApartmentThreading to 0.

	if (bRegister)
		return AfxOleRegisterControlClass(
			AfxGetInstanceHandle(),
			m_clsid,
			m_lpszProgID,
			IDS_MFCCYBERSERVER,
			IDB_MFCCYBERSERVER,
			afxRegApartmentThreading,
			_dwMFCCyberServerOleMisc,
			_tlid,
			_wVerMajor,
			_wVerMinor);
	else
		return AfxOleUnregisterClass(m_clsid, m_lpszProgID);
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::CMFCCyberServerCtrl - Constructor

CMFCCyberServerCtrl::CMFCCyberServerCtrl()
{
	InitializeIIDs(&IID_DMFCCyberServer, &IID_DMFCCyberServerEvents);

	// TODO: Initialize your control's instance data here.
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::~CMFCCyberServerCtrl - Destructor

CMFCCyberServerCtrl::~CMFCCyberServerCtrl()
{
	// TODO: Cleanup your control's instance data here.
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::OnDraw - Drawing function

void CMFCCyberServerCtrl::OnDraw(
			CDC* pdc, const CRect& rcBounds, const CRect& rcInvalid)
{
   if (IsWindow(m_hWnd))
      m_ImagingWindow.MoveWindow(rcBounds);
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::DoPropExchange - Persistence support

void CMFCCyberServerCtrl::DoPropExchange(CPropExchange* pPX)
{
	ExchangeVersion(pPX, MAKELONG(_wVerMinor, _wVerMajor));
	COleControl::DoPropExchange(pPX);

	// TODO: Call PX_ functions for each persistent custom property.

}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::OnResetState - Reset control to default state

void CMFCCyberServerCtrl::OnResetState()
{
	COleControl::OnResetState();  // Resets defaults found in DoPropExchange

	// TODO: Reset any other control state here.
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl::AboutBox - Display an "About" box to the user

void CMFCCyberServerCtrl::AboutBox()
{
	CDialog dlgAbout(IDD_ABOUTBOX_MFCCYBERSERVER);
	dlgAbout.DoModal();
}


/////////////////////////////////////////////////////////////////////////////
// CMFCCyberServerCtrl message handlers

int CMFCCyberServerCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (COleControl::OnCreate(lpCreateStruct) == -1)
		return -1;
	
   m_ImagingWindow.Create(IDD_DIALOG_IMAGING, this);	
   
	return 0;
}

void CMFCCyberServerCtrl::OnShowToolbarChanged() 
{
   m_ImagingWindow.m_Toolbar.ShowWindow(m_showToolbar);

	SetModifiedFlag();
}
