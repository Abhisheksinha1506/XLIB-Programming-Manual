VERSION 5.00
Object = "{248DD890-BB45-11CF-9ABC-0080C7E7B78D}#1.0#0"; "MSWINSCK.OCX"
Begin VB.Form Form1 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   3195
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   ShowInTaskbar   =   0   'False
   StartUpPosition =   3  'Windows Default
   Begin VB.ComboBox cboPorts 
      Height          =   315
      Left            =   1020
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   720
      Width           =   1215
   End
   Begin VB.TextBox txtResponse 
      BeginProperty Font 
         Name            =   "Courier New"
         Size            =   8.25
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      Height          =   495
      Left            =   3120
      MultiLine       =   -1  'True
      ScrollBars      =   3  'Both
      TabIndex        =   0
      Text            =   "frmChapter5-WinSock-1.frx":0000
      Top             =   540
      Width           =   1215
   End
   Begin MSWinsockLib.Winsock sckMain 
      Left            =   2160
      Top             =   1380
      _ExtentX        =   741
      _ExtentY        =   741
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
    a TextBox Control named txtResponse with the _
        MultiLine Property set to True and the _
        ScrollBars Property set to Both _
    a ComboBox Control named cboPorts with the Style _
        Property set to 2 - Dropdown List _
    a Winsock Control named sckMain

'Also, the form's BorderStyle should be set to _
    3 - Fixed Dialog, and set txtResponse's Font to a _
    fixed width font such as Courier New

Dim WithEvents lblIP As Label
Attribute lblIP.VB_VarHelpID = -1
Dim WithEvents lblPort As Label
Attribute lblPort.VB_VarHelpID = -1
Dim WithEvents lblSend As Label
Attribute lblSend.VB_VarHelpID = -1
Dim WithEvents lblResponse As Label
Attribute lblResponse.VB_VarHelpID = -1
Dim WithEvents lblPorts As Label
Attribute lblPorts.VB_VarHelpID = -1
Dim WithEvents txtIP As TextBox
Attribute txtIP.VB_VarHelpID = -1
Dim WithEvents txtPort As TextBox
Attribute txtPort.VB_VarHelpID = -1
Dim WithEvents txtSend As TextBox
Attribute txtSend.VB_VarHelpID = -1
Dim WithEvents cmdConnect As CommandButton
Attribute cmdConnect.VB_VarHelpID = -1
Dim WithEvents cmdSend As CommandButton
Attribute cmdSend.VB_VarHelpID = -1
Dim WithEvents cmdInfo As CommandButton
Attribute cmdInfo.VB_VarHelpID = -1

Private Sub Form_Load()
Me.Caption = "Winsock Example"
'Create and/or Set up Controls.
Set lblIP = Me.Controls.Add("vb.Label", "lblIP", Me)
lblIP.Caption = "&IP Address:"
lblIP.TabIndex = 0
lblIP.Visible = True
Set txtIP = Me.Controls.Add("vb.TextBox", "txtIP", _
Me)
txtIP.Text = ""
txtIP.TabIndex = 1
txtIP.Visible = True
Set lblPort = Me.Controls.Add("vb.Label", _
"lblPort", Me)
lblPort.Caption = "&Port:"
lblPort.TabIndex = 2
lblPort.Visible = True
Set txtPort = Me.Controls.Add("vb.TextBox", _
"txtPort", Me)
txtPort.Text = ""
txtPort.TabIndex = 3
txtPort.Visible = True
Set lblPorts = Me.Controls.Add("vb.Label", _
"lblPorts", Me)
lblPorts.Caption = "Sample Por&ts:"
lblPorts.TabIndex = 4
lblPorts.Visible = True
'Set up cboPorts
Me.cboPorts.AddItem "Echo"
Me.cboPorts.ItemData(Me.cboPorts.NewIndex) = 7
Me.cboPorts.AddItem "Day/Time"
Me.cboPorts.ItemData(Me.cboPorts.NewIndex) = 13
Me.cboPorts.AddItem "Quote of the Day"
Me.cboPorts.ItemData(Me.cboPorts.NewIndex) = 17
Me.cboPorts.AddItem "FTP"
Me.cboPorts.ItemData(Me.cboPorts.NewIndex) = 21
Me.cboPorts.AddItem "Finger"
Me.cboPorts.ItemData(Me.cboPorts.NewIndex) = 79
'Not all of these work on every server.
Me.cboPorts.TabIndex = 5
Set lblSend = Me.Controls.Add("vb.Label", _
"lblSend", Me)
lblSend.Caption = "&Data to Send:"
lblSend.TabIndex = 6
lblSend.Visible = True
Set txtSend = Me.Controls.Add("vb.TextBox", _
"txtSend", Me)
txtSend.Text = ""
txtSend.TabIndex = 7
txtSend.Visible = True
Set lblResponse = Me.Controls.Add("vb.Label", _
"lblResponse", Me)
lblResponse.Caption = "Server &Response:"
lblResponse.TabIndex = 8
lblResponse.Visible = True
Me.txtResponse.Text = ""
Me.txtResponse.TabIndex = 9
Set cmdConnect = Me.Controls.Add( _
"vb.CommandButton", "cmdConnect", Me)
cmdConnect.Caption = "&Connect"
cmdConnect.TabIndex = 10
cmdConnect.Visible = True
Set cmdSend = Me.Controls.Add("vb.CommandButton", _
"cmdSend", Me)
cmdSend.Caption = "&Send"
cmdSend.TabIndex = 11
cmdSend.Visible = True
Set cmdInfo = Me.Controls.Add("vb.CommandButton", _
"cmdInfo", Me)
cmdInfo.Caption = "Inf&o"
cmdInfo.TabIndex = 12
cmdInfo.Visible = True
Me.Width = 5000
Me.Height = 4000
End Sub
Private Sub Form_Resize()
'Because this form is not resizable, we can just _
position the controls as desired.
lblIP.Move 120, 180, 2190, 255
txtIP.Move 1430, 120, 3285, 315
lblPort.Move 120, 575, 2190, 255
txtPort.Move 1430, 515, 3285, 315
lblPorts.Move 120, 970, 2190, 255
cboPorts.Move 1430, 910, 3285
lblSend.Move 120, 1360, 2190, 255
txtSend.Move 1430, 1300, 3285, 315
lblResponse.Move 120, 1755, 2190, 255
txtResponse.Move 1430, 1695, 3285, 1260
cmdConnect.Move 620, 3135, 1095, 375
cmdSend.Move 1835, 3135, 1095, 375
cmdInfo.Move 3050, 3135, 1095, 375
End Sub
Private Sub cboPorts_Click()
'The Port number is stored in the ItemData.
txtPort.Text = _
Me.cboPorts.ItemData(Me.cboPorts.ListIndex)
End Sub
Private Sub sckMain_Connect()
'Provide the user with some visual feedback.
Me.Caption = "Winsock Example" & " - Connected"
End Sub
Private Sub sckMain_DataArrival(ByVal bytesTotal As _
Long)
Dim sResponse As String
'We take the string and append it to whatever is _
already in txtResponse.
If bytesTotal > 0 Then
Me.sckMain.GetData sResponse, vbString
Me.txtResponse.Text = Me.txtResponse.Text & _
sResponse
End If
End Sub
Private Sub sckMain_Error(ByVal Number As Integer, _
Description As String, _
ByVal Scode As Long, _
ByVal Source As String, _
ByVal HelpFile As String, _
ByVal HelpContext As Long, _
CancelDisplay As Boolean)
'We need to inform the user of the error. Because _
many servers don't necessarilly support all of _
the messages we can send, we'll get lots of errors.
MsgBox "Error " & Number & vbCrLf & Description
Me.sckMain.Close
Me.Caption = "Winsock Example"
End Sub
Private Sub cmdConnect_Click()
If Me.sckMain.State <> sckClosed Then
'You may want to inform the user instead of just _
closing the port here.
Me.sckMain.Close
End If
Me.txtResponse.Text = ""
Me.Caption = "Winsock Example" & " - Connecting"
Me.sckMain.Connect txtIP.Text, txtPort.Text
End Sub
Private Sub cmdSend_Click()
If Me.sckMain.State <> sckConnected Then
MsgBox "You must connect first"
Exit Sub
End If
Me.txtResponse.Text = ""
Me.sckMain.SendData txtSend.Text & vbCrLf
End Sub
Private Sub cmdInfo_Click()
Dim sInfo As String
sInfo = "Your Machine Name: " & _
Me.sckMain.LocalHostName & vbCrLf & _
"Your IP Address: " & Me.sckMain.LocalIP
MsgBox sInfo, vbInformation
End Sub

