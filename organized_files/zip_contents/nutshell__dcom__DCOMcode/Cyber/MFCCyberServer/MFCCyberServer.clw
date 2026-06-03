; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CMFCCyberServerPropPage
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "MFCCyberServer.h"
CDK=Y

ClassCount=3
Class1=CMFCCyberServerCtrl
Class2=CMFCCyberServerPropPage

ResourceCount=4
Resource1=IDD_PROPPAGE_MFCCYBERSERVER
LastPage=0
Resource2=IDD_ABOUTBOX_MFCCYBERSERVER
Class3=CImagingWindow
Resource3=IDD_DIALOG_IMAGING
Resource4=IDR_TOOLBAR_IMAGING

[CLS:CMFCCyberServerCtrl]
Type=0
HeaderFile=MFCCyberServerCtl.h
ImplementationFile=MFCCyberServerCtl.cpp
Filter=W
LastObject=CMFCCyberServerCtrl
BaseClass=COleControl
VirtualFilter=wWC

[CLS:CMFCCyberServerPropPage]
Type=0
HeaderFile=MFCCyberServerPpg.h
ImplementationFile=MFCCyberServerPpg.cpp
Filter=D
BaseClass=COlePropertyPage
VirtualFilter=idWC
LastObject=IDC_CHECK_SHOWTOOLBAR

[DLG:IDD_ABOUTBOX_MFCCYBERSERVER]
Type=1
Class=?
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_PROPPAGE_MFCCYBERSERVER]
Type=1
Class=CMFCCyberServerPropPage
ControlCount=1
Control1=IDC_CHECK_SHOWTOOLBAR,button,1342242819

[DLG:IDD_DIALOG_IMAGING]
Type=1
Class=CImagingWindow
ControlCount=1
Control1=IDC_EDIT_TEXT,edit,1353779332

[CLS:CImagingWindow]
Type=0
HeaderFile=ImagingWindow.h
ImplementationFile=ImagingWindow.cpp
BaseClass=CDialog
Filter=D
LastObject=ID_BUTTON_ZOOM
VirtualFilter=dWC

[TB:IDR_TOOLBAR_IMAGING]
Type=1
Class=CImagingWindow
Command1=ID_BUTTON_BROWSE
Command2=ID_BUTTON_FIT_BEST
Command3=ID_BUTTON_FIT_WIDTH
Command4=ID_BUTTON_ZOOM
Command5=ID_BUTTON_ROTATE
Command6=ID_BUTTON_OCR
CommandCount=6

