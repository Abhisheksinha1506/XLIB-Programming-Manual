VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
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
   Begin MSComctlLib.ImageList imlImages 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
      _Version        =   393216
   End
   Begin MSComctlLib.ImageCombo icbMain 
      Height          =   330
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   582
      _Version        =   393216
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      Text            =   "ImageCombo1"
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'For this example, create the following controls: _
    an ImageCombo control named icbMain _
    an ImageList control named imlImages _
    You'll also need the icons pc03.ico, monitr01.ico, _
        keybrd02.ico, and mouse02.ico, found on the VB CD

Dim lblItem As Label
Dim lblPrice As Label

Dim WithEvents txtPrice As TextBox
Attribute txtPrice.VB_VarHelpID = -1

Private Sub Form_Load()
    Dim cbiVar As ComboItem
    
    'The following line may be necessary to locate the pictures
    'ChDir App.Path
    
    'Create Labels and TextBox
    Set lblItem = Me.Controls.Add("vb.label", "lblItem", Me)
    Set lblPrice = Me.Controls.Add("vb.label", "lblPrice", Me)
    Set txtPrice = Me.Controls.Add("vb.textbox", "txtPrice", Me)
    
    lblItem.Caption = "Item"
    lblItem.Visible = True
    lblItem.TabIndex = 0
    lblPrice.Caption = "Price"
    lblPrice.Visible = True
    lblPrice.TabIndex = 2
    txtPrice.Text = ""
    txtPrice.Visible = True
    txtPrice.TabIndex = 3
    txtPrice.Locked = True
    
    'Load Images into ImageList
    Me.imlImages.ListImages.Add , "CPU", LoadPicture("pc03.ico")
    Me.imlImages.ListImages.Add , "MONITOR", LoadPicture("monitr01.ico")
    Me.imlImages.ListImages.Add , "KEYBOARD", LoadPicture("keybrd02.ico")
    Me.imlImages.ListImages.Add , "MOUSE", LoadPicture("mouse02.ico")
    
    'Set up ImageCombo
    Me.icbMain.Text = ""
    Set Me.icbMain.ImageList = Me.imlImages
    
    'Load ComboItems into icbMain. Put the price into _
        the Tag property
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P200", "Pentium 200 MMX", "CPU")
    cbiVar.Tag = 1200
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P233", "Pentium 233 MMX", "CPU")
    cbiVar.Tag = 1400
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P300", "Pentium II 300", "CPU")
    cbiVar.Tag = 1600
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P333", "Pentium II 333", "CPU")
    cbiVar.Tag = 1800
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P360", "Pentium II 360", "CPU")
    cbiVar.Tag = 2000
    Set cbiVar = Me.icbMain.ComboItems.Add(, "P400", "Pentium II 400", "CPU")
    cbiVar.Tag = 2200
    Set cbiVar = Me.icbMain.ComboItems.Add(, "M14", "14 Inch Monitor", "MONITOR")
    cbiVar.Tag = 250
    Set cbiVar = Me.icbMain.ComboItems.Add(, "M17", "17 Inch Monitor", "MONITOR")
    cbiVar.Tag = 400
    Set cbiVar = Me.icbMain.ComboItems.Add(, "M19", "19 Inch Monitor", "MONITOR")
    cbiVar.Tag = 800
    Set cbiVar = Me.icbMain.ComboItems.Add(, "K102", "102 Key Keyboard", "KEYBOARD")
    cbiVar.Tag = 29.95
    Set cbiVar = Me.icbMain.ComboItems.Add(, "K104", "104 Key Keyboard", "KEYBOARD")
    cbiVar.Tag = 39.95
    Set cbiVar = Me.icbMain.ComboItems.Add(, "K104E", "104 Key Ergonomic Keyboard", "KEYBOARD")
    cbiVar.Tag = 69
    Set cbiVar = Me.icbMain.ComboItems.Add(, "M2", "2 Button Mouse", "MOUSE")
    cbiVar.Tag = 60
    Set cbiVar = Me.icbMain.ComboItems.Add(, "M3", "3 Button Mouse", "MOUSE")
    cbiVar.Tag = 75
End Sub

Private Sub Form_Resize()
    'Resize the items on the form
    lblItem.Move 120, 180, 1095, 255
    lblPrice.Move 120, 300 + Me.icbMain.Height, 1095, 255
    Me.icbMain.Move 1335, 120, Me.ScaleWidth - 1455
    txtPrice.Move 1335, 240 + Me.icbMain.Height, Me.ScaleWidth - 1455, 315
End Sub

Private Sub icbMain_Click()
    'The price is formatted as currency
    txtPrice = Format$(Me.icbMain.SelectedItem.Tag, "Currency")
End Sub


