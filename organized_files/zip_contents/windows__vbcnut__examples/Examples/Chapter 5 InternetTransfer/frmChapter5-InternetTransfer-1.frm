VERSION 5.00
Object = "{48E59290-9880-11CF-9754-00AA00C00908}#1.0#0"; "MSINET.OCX"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "RICHTX32.OCX"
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
   Begin VB.PictureBox picGIF 
      Height          =   495
      Left            =   1740
      ScaleHeight     =   435
      ScaleWidth      =   1155
      TabIndex        =   1
      Top             =   1380
      Width           =   1215
   End
   Begin RichTextLib.RichTextBox rtbHTML 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393217
      Enabled         =   -1  'True
      ScrollBars      =   3
      TextRTF         =   $"frmChapter5-InternetTransfer-1.frx":0000
   End
   Begin InetCtlsObjects.Inet itcMain 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      _Version        =   393216
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    a RichTextBox Control named rtbHTML with the _
        ScrollBars Property set to rtfBoth _
    a PictureBox Control named picGIF _
    an Internet Transfer Control named itcMain

Dim WithEvents cmdHTML As CommandButton
Attribute cmdHTML.VB_VarHelpID = -1
Dim WithEvents cmdGIF As CommandButton
Attribute cmdGIF.VB_VarHelpID = -1

Private Sub Form_Load()
    Dim ctlVar As Control
    
    Me.Caption = "Internet Transfer Control (Synchronous)"
    
    'Create the CommandButtons and set properties
    Set cmdHTML = Me.Controls.Add("VB.CommandButton", "cmdHTML", Me)
    cmdHTML.Caption = "Get &HTML"
    cmdHTML.TabIndex = 0
    cmdHTML.Visible = True
    
    Set cmdGIF = Me.Controls.Add("vb.commandbutton", "cmdGIF", Me)
    cmdGIF.Caption = "Get &GIF"
    cmdGIF.TabIndex = 1
    cmdGIF.Visible = True
    
    Me.picGIF.TabIndex = 2
    Me.picGIF.Visible = False
    
    Me.rtbHTML.TextRTF = ""
    Me.rtbHTML.TabIndex = 3
    Me.rtbHTML.Visible = False
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1050 Or Me.ScaleWidth < 1050 Then
        Exit Sub
    End If
    
    cmdHTML.Move Me.ScaleWidth - 2430, Me.ScaleHeight - 495, 1095, 375
    cmdGIF.Move Me.ScaleWidth - 1215, Me.ScaleHeight - 495, 1095, 375
    Me.rtbHTML.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 735
    Me.picGIF.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 735
End Sub

Private Sub cmdHTML_Click()
    Dim sHTML As String
    
    If Me.itcMain.StillExecuting Then
        MsgBox "A request is still processing.", vbExclamation
        Exit Sub
    End If
    
    If Me.picGIF.Visible Then _
        Me.picGIF.Visible = False
    
    Me.rtbHTML.Visible = True
    Me.itcMain.Protocol = icHTTP
    Me.itcMain.RemoteHost = "www.oreilly.com/catalog/vbcnut"
    
    Screen.MousePointer = vbHourglass
    Me.rtbHTML.Text = Me.itcMain.OpenURL()
    Screen.MousePointer = vbDefault
End Sub

Private Sub cmdGIF_Click()
    Dim lHBorder As Long
    Dim lVBorder As Long
    Dim lPicWidth As Long
    Dim lPicHeight As Long
    Dim bytGIF() As Byte
    
    If Me.itcMain.StillExecuting Then
        MsgBox "A request is still processing.", vbExclamation
        Exit Sub
    End If
    
    If Me.rtbHTML.Visible Then _
        Me.rtbHTML.Visible = False
    
    Me.picGIF.Visible = True
    Me.itcMain.Protocol = icHTTP
    Me.itcMain.RemoteHost = "www.oreilly.com/catalog/covers/vbcnut.s.gif"
    
    Screen.MousePointer = vbHourglass
    bytGIF() = Me.itcMain.OpenURL(DataType:=icByteArray)
    
    'Store the size of the form's border
    lHBorder = Me.Width - Me.ScaleWidth
    lVBorder = Me.Height - Me.ScaleHeight
    
    'The Width and Height of a GIF file are stored in _
        the 7th and 9th Bytes. Since the bytGIF array is _
        zero based, we will use elements 6 and 8 to find _
        out the size.
    lPicWidth = bytGIF(6)
    lPicHeight = bytGIF(8)
    
    If Dir("C:\Temp\VBCNut.gif") <> "" Then
        Kill "C:\Temp\VBCNut.gif"
    End If
    
    Open "C:\Temp\VBCNut.gif" For Binary Access Write As #1
    Put #1, , bytGIF()
    Close #1
    
    Me.Move Me.Left, Me.Top, lPicWidth * Screen.TwipsPerPixelX + lHBorder + 240, lPicHeight * Screen.TwipsPerPixelY + lVBorder + 735
    
    Me.picGIF.Picture = LoadPicture("C:\Temp\VBCNut.gif")
    
    Screen.MousePointer = vbDefault
End Sub
