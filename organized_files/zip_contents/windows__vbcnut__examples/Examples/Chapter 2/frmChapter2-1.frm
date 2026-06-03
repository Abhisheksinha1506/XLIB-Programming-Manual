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
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim WithEvents txtMain As TextBox
Attribute txtMain.VB_VarHelpID = -1
Dim WithEvents lstMain As ListBox
Attribute lstMain.VB_VarHelpID = -1

Private Sub Form_Load()
    'Create and Set Up Controls
    Set txtMain = Me.Controls.Add("vb.textbox", "txtMain", Me)
    txtMain.Text = ""
    txtMain.Visible = True
    
    'Setting the OLEDragMode to automatic makes _
        detecting a drag operation much easier than _
        monitoring the mouse position
    txtMain.OLEDragMode = vbOLEDragAutomatic
    Set lstMain = Me.Controls.Add("vb.listbox", "lstMain", Me)
    lstMain.Clear
    lstMain.Visible = True
    
    'We'll handle all the Drop logic
    lstMain.OLEDropMode = vbOLEDropManual
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 990 Or Me.ScaleWidth < 1095 Then
        Exit Sub
    End If
    
    txtMain.Move 120, 120, Me.ScaleWidth - 240, 315
    lstMain.Move 120, 555, Me.ScaleWidth - 240, _
    Me.ScaleHeight - 675
End Sub

Private Sub txtMain_OLEStartDrag(Data As DataObject, AllowedEffects As Long)
    'We'll clear the DataObject first so we have full _
        control over its contents
    Data.Clear
    
    'Now we'll put the selected text into the DataObject
    Data.SetData txtMain.SelText, vbCFText
End Sub

Private Sub lstMain_OLEDragOver(Data As DataObject, Effect As Long, Button As Integer, Shift As Integer, X As Single, Y As Single, State As Integer)
    'We only want the user to drop text data on the _
        ListBox
    If Data.GetFormat(vbCFText) Then
        Effect = vbDropEffectCopy Or vbDropEffectMove
    Else
        Effect = vbDropEffectNone
    End If
End Sub

Private Sub lstMain_OLEDragDrop(Data As DataObject, Effect As Long, Button As Integer, Shift As Integer, X As Single, Y As Single)
    'Now we'll add the text contents of the DataObject _
        to the ListBox
    lstMain.AddItem Data.GetData(vbCFText)
End Sub

'The following is not in the book
Private Sub Form_Activate()
    Static bRunOnce As Boolean
    
    If Not bRunOnce Then
        MsgBox "Text selected in the TextBox control can be dragged into the ListBox control"
        bRunOnce = True
    End If
End Sub


