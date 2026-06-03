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
   Begin VB.TextBox txtMain 
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   1
      Text            =   "Text1"
      Top             =   1380
      Width           =   1215
   End
   Begin VB.Label lblMain 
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
'For this example, create the following controls: _
    Label named lblMain with the Index property set to 0 _
    TextBox named txtMain with the Index property set to 0

Dim picOutside As PictureBox
Dim picInside As PictureBox
Dim WithEvents hsbMain As HScrollBar
Attribute hsbMain.VB_VarHelpID = -1
Dim WithEvents vsbMain As VScrollBar
Attribute vsbMain.VB_VarHelpID = -1

Private Sub Form_Load()
    Dim iCtr As Integer
    
    'Create and/or setup controls
    Set hsbMain = Me.Controls.Add("vb.hscrollbar", "hsbMain", Me)
    Set vsbMain = Me.Controls.Add("vb.vscrollbar", "vsbMain", Me)
    
    Set picOutside = Me.Controls.Add("vb.picturebox", "picOutside", Me)
    picOutside.Visible = True
    picOutside.BorderStyle = vbBSNone
    
    Set picInside = Me.Controls.Add("vb.picturebox", "picInside", Me)
    'Note that picOutside contains picInside, but not the scrollbars
    Set picInside.Container = picOutside
    picInside.Visible = True
    picInside.BorderStyle = vbBSNone
    
    For iCtr = 0 To 19
        If iCtr <> 0 Then
            Load lblMain(iCtr)
            Load txtMain(iCtr)
        End If
        lblMain(iCtr).Visible = True
        Set lblMain(iCtr).Container = picInside
        lblMain(iCtr).Caption = "Field " & Format$(iCtr, "00") & ":"
        txtMain(iCtr).Visible = True
        Set txtMain(iCtr).Container = picInside
        txtMain(iCtr).Text = ""
    Next iCtr
    
    Me.Caption = "Data Entry Form"
End Sub

Private Sub Form_Resize()
    Dim iCtr1 As Integer
    Dim iCtr2 As Integer
    Dim lSbH As Long
    Dim lSbW As Long
    
    Static bAlreadyDone As Boolean
    
    'Only need to move controls in picInside once
    If Not bAlreadyDone Then
        For iCtr1 = 0 To 1
            For iCtr2 = 0 To 9
                lblMain(iCtr2 + (10 * iCtr1)).Move 120 + (2430 * iCtr1), (180 * iCtr2) + (255 * iCtr2) + 180, 1095, 255
                txtMain(iCtr2 + (10 * iCtr1)).Move 1135 + (2430 * iCtr1), (120 * iCtr2) + (315 * iCtr2) + 120, 1095, 315
            Next iCtr2
        Next iCtr1
        
        picInside.Move 0, 0, 4980, (10 * 120) + (10 * 315) + 120
        bAlreadyDone = True
    End If
    
    Const SB_SMCHG = 0.05 'The % change for small change
    Const SB_LGCHG = 0.25 'The % change for a large change
    Const SB_SIZE = 195 'Width of vertical scrollbar _
        and height of the horizontal _
        scrollbar
    
    If Me.ScaleWidth < 395 Or Me.ScaleHeight < 395 Then
        Exit Sub
    End If
    
    If Me.ScaleWidth > picInside.Width + SB_SIZE Then
        'If the form is wide enough, don't show the _
            HScrollBar
        hsbMain.Visible = False
        lSbH = 0
    Else
        hsbMain.Visible = True
        lSbH = SB_SIZE
    End If
    
    If Me.ScaleHeight > picInside.Height + SB_SIZE Then
        'If the form is high enough, don't show the _
            VScrollBar
        vsbMain.Visible = False
        lSbW = 0
    Else
        vsbMain.Visible = True
        lSbW = SB_SIZE
    End If
    hsbMain.Move 0, Me.ScaleHeight - lSbH, Me.ScaleWidth - lSbW, SB_SIZE
    vsbMain.Move Me.ScaleWidth - lSbW, 0, SB_SIZE, Me.ScaleHeight - lSbH
    picOutside.Move 0, 0, Me.ScaleWidth - lSbW, Me.ScaleHeight - lSbH
    
    If hsbMain.Visible Then
        'Set the HScrollBar properties based on form size
        hsbMain.Min = 0
        hsbMain.Max = picInside.Width - picOutside.Width
        hsbMain.SmallChange = IIf(hsbMain.Max * SB_SMCHG < 1, 1, hsbMain.Max * SB_SMCHG)
        hsbMain.LargeChange = IIf(hsbMain.Max * SB_LGCHG < 1, 1, hsbMain.Max * SB_LGCHG)
    Else
        hsbMain.Value = 0
    End If
    
    If vsbMain.Visible Then
        'Set the VScrollBar properties based on form size
        vsbMain.Min = 0
        vsbMain.Max = picInside.Height - picOutside.Height
        vsbMain.SmallChange = IIf(vsbMain.Max * SB_SMCHG < 1, 1, vsbMain.Max * SB_SMCHG)
        vsbMain.LargeChange = IIf(vsbMain.Max * SB_LGCHG < 1, 1, vsbMain.Max * SB_LGCHG)
    Else
        vsbMain.Value = 0
    End If
End Sub

Private Sub hsbMain_Change()
    ScrollPic
End Sub

Private Sub hsbMain_Scroll()
    ScrollPic
End Sub

Private Sub vsbMain_Change()
    ScrollPic
End Sub

Private Sub vsbMain_Scroll()
    ScrollPic
End Sub

Private Sub ScrollPic()
    'This procedure scrolls the picturebox to wherever _
        the values of the scrollbars say
    picInside.Move 0 - hsbMain.Value, 0 - vsbMain.Value
End Sub
