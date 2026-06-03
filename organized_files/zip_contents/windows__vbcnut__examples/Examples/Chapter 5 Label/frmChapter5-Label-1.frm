VERSION 5.00
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   3195
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   StartUpPosition =   3  'Windows Default
   Begin VB.Label lblHotSpot 
      Caption         =   "Label1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   0
      Top             =   1380
      Width           =   1215
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'For this example, create the following controls: _
    a Label named lblHotSpot with the Index Property set to 0 _
    There should also be a bitmap called "backgrnd.bmp" in the _
    current directory

Private Enum WhichButton
    hsNone = -1
    hsTop = 0
    hsMiddle = 1
    hsOne = 2
    hsTwo = 3
    hsThree = 4
End Enum

Private bmLoaded As Boolean
Private imOverButton As WhichButton

Private Sub Form_Initialize()
    'Initially set the tracking variable
    imOverButton = hsNone
End Sub

Private Sub Form_Load()
    Dim iCtr As Integer
    
    'Set up form
    Me.Picture = LoadPicture("backgrnd.bmp")
    Me.Move Me.Left, Me.Top, 2640, 2925
    
    'Create labels
    For iCtr = 0 To 4
        If iCtr > 0 Then _
            Load Me.lblHotSpot(iCtr)
        Me.lblHotSpot(iCtr).Visible = True
        Me.lblHotSpot(iCtr).BackStyle = 0
        Me.lblHotSpot(iCtr).Caption = ""
    Next iCtr
    
    bmLoaded = True
End Sub

Private Sub Form_MouseMove(Button As Integer, Shift As Integer, X As Single, Y As Single)
    'If a button is already highlighted we need to turn it off
    If imOverButton <> hsNone Then
        lblHotSpot(imOverButton).BorderStyle = vbBSNone
    End If
    
    'Reset tracking variable
    imOverButton = hsNone
End Sub

Private Sub Form_Resize()
    'If the labels have not been created yet, get out
    If Not bmLoaded Then _
        Exit Sub
    
    'If the form has been resized, resize it back
    If Me.Width <> 2640 Or Me.Height <> 2925 Then
        Me.Move Me.Left, Me.Top, 2640, 2925
        Exit Sub
    End If
    
    'These locations work with the picture I am using. _
        Your's may be different
    Me.lblHotSpot(0).Move 180, 180, 2175, 435
    Me.lblHotSpot(1).Move 180, 1020, 2175, 435
    Me.lblHotSpot(2).Move 180, 1860, 495, 435
    Me.lblHotSpot(3).Move 1020, 1860, 495, 435
    Me.lblHotSpot(4).Move 1860, 1860, 495, 435
End Sub

Private Sub lblHotSpot_Click(Index As Integer)
    'Stop highlighting button
    lblHotSpot(imOverButton).BorderStyle = vbBSNone
    
    'Reset tracking variable
    imOverButton = hsNone
    
    Select Case Index
        Case hsTop
            MsgBox "Top Button Hit"
        Case hsMiddle
            MsgBox "Middle Button Hit"
        Case hsOne
            MsgBox "Button 1 Hit"
        Case hsTwo
            MsgBox "Button 2 Hit"
        Case hsThree
            MsgBox "Button 3 Hit"
    End Select
End Sub

Private Sub lblHotSpot_MouseMove(Index As Integer, Button As Integer, Shift As Integer, X As Single, Y As Single)
    'If this button is already highlighted, get out
    If imOverButton = Index Then
        Exit Sub
    End If
    
    'If another button is highlighted, turn it off
    If imOverButton <> hsNone Then
        lblHotSpot(imOverButton).BorderStyle = vbBSNone
    End If
    
    'Highlight current button
    lblHotSpot(Index).BorderStyle = vbBSSolid
    
    'Set tracking variable
    imOverButton = Index
End Sub

