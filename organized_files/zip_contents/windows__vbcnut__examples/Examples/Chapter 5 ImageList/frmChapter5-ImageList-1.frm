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
   Begin MSComctlLib.ImageList imlProducts 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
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
    an ImageList Control named imlProducts

Private WithEvents cmdPurchase As CommandButton
Attribute cmdPurchase.VB_VarHelpID = -1
Private WithEvents lstProducts As ListBox
Attribute lstProducts.VB_VarHelpID = -1
Private picProduct As PictureBox

Dim maCounts(1 To 2) As Integer

Private Sub Form_Load()
    'The following line may be necessary to locate the pictures
    'ChDir App.Path
    
    'Create and/or set up controls
    imlProducts.ImageHeight = 128
    imlProducts.ImageWidth = 128
    imlProducts.MaskColor = &HFFFFFF
    imlProducts.UseMaskColor = True
    
    imlProducts.ListImages.Add 1, "A1", LoadPicture(App.Path & "\Product1.bmp")
    imlProducts.ListImages.Add 2, "A2", LoadPicture(App.Path & "\Product2.bmp")
    imlProducts.ListImages.Add 3, "SOLDOUT", LoadPicture(App.Path & "\SoldOut.bmp")
    
    Set lstProducts = Me.Controls.Add("vb.listbox", "lstProducts", Me)
    lstProducts.Visible = True
    lstProducts.TabIndex = 0
    lstProducts.AddItem "Product1"
    lstProducts.ItemData(lstProducts.NewIndex) = 1
    maCounts(1) = 3
    'There are 3 of this item in stock
    
    lstProducts.AddItem "Product2"
    lstProducts.ItemData(lstProducts.NewIndex) = 2
    maCounts(2) = 1
    'There is 1 of this item in stock
    
    Set picProduct = Me.Controls.Add("vb.picturebox", "picProducts", Me)
    picProduct.Visible = True
    Set cmdPurchase = Me.Controls.Add("vb.commandbutton", "cmdPurchase", Me)
    cmdPurchase.Visible = True
    cmdPurchase.TabIndex = 1
    cmdPurchase.Caption = "&Purchase"
End Sub

Private Sub Form_Resize()
    Dim lBorderHeight As Long
    Dim lBorderWidth As Long
    Dim lPicHeight As Long
    Dim lPicWidth As Long
    
    'Determine the size for the PictureBox
    lBorderHeight = picProduct.Height - picProduct.ScaleHeight
    lBorderWidth = picProduct.Width - picProduct.ScaleWidth
    lPicHeight = (Me.imlProducts.ImageHeight * Screen.TwipsPerPixelY) + lBorderHeight
    lPicWidth = (Me.imlProducts.ImageWidth * Screen.TwipsPerPixelX) + lBorderWidth
    
    If Me.ScaleHeight < lPicHeight + 735 Or Me.ScaleWidth < lPicWidth + 1455 Then _
        Exit Sub
    
    lstProducts.Move 120, 120, Me.ScaleWidth - (lPicWidth + 360), Me.ScaleHeight - 735
    picProduct.Move Me.ScaleWidth - (lPicWidth + 120), 120, lPicWidth, lPicHeight
    cmdPurchase.Move Me.ScaleWidth - 1225, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub cmdPurchase_Click()
    Dim iImage As Integer
    
    iImage = lstProducts.ItemData(lstProducts.ListIndex)
    maCounts(iImage) = maCounts(iImage) - 1
    'Reduce the number of that item in stock
    
    UpdatePicture
End Sub

Private Sub lstProducts_Click()
    UpdatePicture
End Sub

Private Sub UpdatePicture()
    Dim iImage As Integer
    
    iImage = lstProducts.ItemData(lstProducts.ListIndex)
    
    If maCounts(iImage) <= 0 Then
        picProduct.Picture = imlProducts.Overlay(imlProducts.ListImages(iImage).Key, "SOLDOUT")
        cmdPurchase.Enabled = False
    Else
        picProduct.Picture = imlProducts.ListImages(iImage).Picture
        cmdPurchase.Enabled = True
    End If
End Sub

