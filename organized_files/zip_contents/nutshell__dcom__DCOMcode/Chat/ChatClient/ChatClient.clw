; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CChatClientDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "ChatClient.h"

ClassCount=3
Class1=CChatClientApp
Class2=CChatClientDlg
Class3=CAboutDlg

ResourceCount=3
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME
Resource3=IDD_CHATCLIENT_DIALOG

[CLS:CChatClientApp]
Type=0
HeaderFile=ChatClient.h
ImplementationFile=ChatClient.cpp
Filter=N

[CLS:CChatClientDlg]
Type=0
HeaderFile=ChatClientDlg.h
ImplementationFile=ChatClientDlg.cpp
Filter=D
BaseClass=CDialog
VirtualFilter=dWC
LastObject=CChatClientDlg

[CLS:CAboutDlg]
Type=0
HeaderFile=ChatClientDlg.h
ImplementationFile=ChatClientDlg.cpp
Filter=D

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_CHATCLIENT_DIALOG]
Type=1
Class=CChatClientDlg
ControlCount=11
Control1=IDC_EDIT_BROKER,edit,1350631560
Control2=IDC_BUTTON_CONNECT,button,1342242816
Control3=IDC_EDIT_ALIAS,edit,1350631552
Control4=IDC_COMBO_DISCUSSION,combobox,1344340226
Control5=IDC_BUTTON_JOIN,button,1342242816
Control6=IDC_BUTTON_EXIT,button,1342242816
Control7=IDC_LIST_CONVERSATION,listbox,1353711873
Control8=IDC_EDIT_MESSAGE,edit,1350631552
Control9=IDC_BUTTON_SEND,button,1342242817
Control10=IDC_STATIC,static,1342308866
Control11=IDC_STATIC,static,1342308866

