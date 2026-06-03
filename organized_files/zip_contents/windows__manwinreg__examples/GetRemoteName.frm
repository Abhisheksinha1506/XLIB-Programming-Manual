VERSION 5.00
Begin VB.Form GetRemoteName 
   Caption         =   "Connect To Remote Registry"
   ClientHeight    =   1788
   ClientLeft      =   48
   ClientTop       =   276
   ClientWidth     =   3600
   LinkTopic       =   "Form2"
   ScaleHeight     =   1788
   ScaleWidth      =   3600
   StartUpPosition =   3  'Windows Default
   Begin VB.TextBox RemoteName 
      Height          =   372
      Left            =   240
      TabIndex        =   3
      Top             =   600
      Width           =   3132
   End
   Begin VB.Frame Frame1 
      Caption         =   "Select Remote Computer"
      Height          =   972
      Left            =   120
      TabIndex        =   2
      Top             =   240
      Width           =   3372
   End
   Begin VB.CommandButton Command1 
      Cancel          =   -1  'True
      Caption         =   "Cancel"
      Height          =   372
      Left            =   1440
      TabIndex        =   1
      Top             =   1320
      Width           =   972
   End
   Begin VB.CommandButton OK 
      Caption         =   "OK"
      Default         =   -1  'True
      Height          =   372
      Left            =   2520
      TabIndex        =   0
      Top             =   1320
      Width           =   972
   End
End
Attribute VB_Name = "GetRemoteName"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub Command1_Click()
Unload Me
End Sub

Private Sub OK_Click()
    Unload Me
End Sub
