VERSION 5.00
Begin VB.MDIForm MDIForm1 
   BackColor       =   &H8000000C&
   Caption         =   "MDIForm1"
   ClientHeight    =   3195
   ClientLeft      =   165
   ClientTop       =   735
   ClientWidth     =   4680
   LinkTopic       =   "MDIForm1"
   StartUpPosition =   3  'Windows Default
   Begin VB.Menu mnuFileTop 
      Caption         =   ""
      Begin VB.Menu mnuFile 
         Caption         =   ""
         Index           =   0
      End
   End
   Begin VB.Menu mnuWindowTop 
      Caption         =   ""
      Begin VB.Menu mnuWindow 
         Caption         =   ""
         Index           =   0
      End
      Begin VB.Menu mnuWindowList 
         Caption         =   ""
         WindowList      =   -1  'True
      End
   End
End
Attribute VB_Name = "MDIForm1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'This MDIForm should be set as the StartUp Object. _
    It should contain a menu named mnuFileTop. _
    mnuFileTop should contain a submenu named mnuFile _
        with its Index property set to 0. _
    There should be a menu named mnuWindowTop. _
        mnuWindowTop should contain a submenu named _
        mnuWindow with its Index property set to 0. _
        mnuWindowTop should also contain a submenu named _
        mnuWindowList with its WindowList property set _
        to True.

Private iFormCount As Integer

Private Sub MDIForm_Load()
    Me.mnuFileTop.Caption = "&File"
    Me.mnuFile(0).Caption = "&New"
    
    Load Me.mnuFile(1)
    Me.mnuFile(1).Caption = "Confirm &Text"
    
    Load Me.mnuFile(2)
    Me.mnuFile(2).Caption = "-"
    
    Load Me.mnuFile(3)
    Me.mnuFile(3).Caption = "E&xit"
    Me.mnuWindowTop.Caption = "&Window"
    Me.mnuWindow(0).Caption = "Tile &Horizontally"
    
    Load Me.mnuWindow(1)
    Me.mnuWindow(1).Caption = "Tile &Vertically"
    
    Load Me.mnuWindow(2)
    Me.mnuWindow(2).Caption = "&Cascade"
    
    Load Me.mnuWindow(3)
    Me.mnuWindow(3).Caption = "&Arrange Icons"
    
    Load Me.mnuWindow(4)
    Me.mnuWindow(4).Caption = "-"
    Me.mnuWindowList.Caption = "Open Windows"
End Sub

Private Sub mnuFile_Click(Index As Integer)
    Dim frmVar As Form
    
    Select Case Index
        Case 0 'New
            Set frmVar = New frmChild
            iFormCount = iFormCount + 1
            frmVar.Caption = "New Form Number " & iFormCount
            frmVar.Show
        Case 1 'Confirm Text
            'Here we just want to show the text from _
                the current window
            MsgBox Me.ActiveForm.txtMain.Text
        Case 2 'Exit
            Unload Me
    End Select
End Sub

Private Sub mnuWindow_Click(Index As Integer)
    Select Case Index
        Case 0 'Tile Horizontally
            Me.Arrange 1
        Case 1 'Tile Vertically
            Me.Arrange 2
        Case 2 'Cascade
            Me.Arrange 0
        Case 3 'Arrange Icons
            Me.Arrange 3
    End Select
End Sub



