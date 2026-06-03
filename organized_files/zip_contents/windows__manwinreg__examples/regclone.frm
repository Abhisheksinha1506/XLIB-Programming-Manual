VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.2#0"; "comctl32.ocx"
Begin VB.Form Form1 
   Caption         =   "Registry Editor Clone"
   ClientHeight    =   4788
   ClientLeft      =   2016
   ClientTop       =   2352
   ClientWidth     =   8544
   ClipControls    =   0   'False
   Icon            =   "regclone.frx":0000
   LinkTopic       =   "Form1"
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   4788
   ScaleWidth      =   8544
   Begin VB.PictureBox Picture1 
      ClipControls    =   0   'False
      Height          =   4335
      Left            =   120
      ScaleHeight     =   4284
      ScaleWidth      =   8244
      TabIndex        =   1
      Top             =   0
      Width           =   8295
      Begin ComctlLib.TreeView TreeView1 
         Height          =   4215
         Left            =   -120
         TabIndex        =   3
         Top             =   0
         Width           =   4215
         _ExtentX        =   7430
         _ExtentY        =   7430
         _Version        =   327680
         Indentation     =   583
         LineStyle       =   1
         Style           =   7
         ImageList       =   "ImageList1"
         BorderStyle     =   1
         Appearance      =   1
         MouseIcon       =   "regclone.frx":0442
      End
      Begin ComctlLib.ListView ListView1 
         Height          =   4215
         Left            =   4200
         TabIndex        =   2
         Top             =   0
         Width           =   4000
         _ExtentX        =   7049
         _ExtentY        =   7430
         View            =   3
         Arrange         =   1
         LabelWrap       =   0   'False
         HideSelection   =   -1  'True
         _Version        =   327680
         Icons           =   "ImageList1"
         SmallIcons      =   "ImageList1"
         ForeColor       =   -2147483640
         BackColor       =   -2147483643
         Appearance      =   1
         MouseIcon       =   "regclone.frx":045E
         NumItems        =   0
      End
      Begin ComctlLib.ImageList ImageList1 
         Left            =   7680
         Top             =   3600
         _ExtentX        =   995
         _ExtentY        =   995
         BackColor       =   -2147483643
         ImageWidth      =   16
         ImageHeight     =   16
         _Version        =   327680
         BeginProperty Images {0713E8C2-850A-101B-AFC0-4210102A8DA7} 
            NumListImages   =   5
            BeginProperty ListImage1 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
               Picture         =   "regclone.frx":047A
               Key             =   "comp"
            EndProperty
            BeginProperty ListImage2 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
               Picture         =   "regclone.frx":0794
               Key             =   "closed"
            EndProperty
            BeginProperty ListImage3 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
               Picture         =   "regclone.frx":0AAE
               Key             =   "open"
            EndProperty
            BeginProperty ListImage4 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
               Picture         =   "regclone.frx":0DC8
               Key             =   "string"
            EndProperty
            BeginProperty ListImage5 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
               Picture         =   "regclone.frx":1412
               Key             =   "bin"
            EndProperty
         EndProperty
      End
   End
   Begin ComctlLib.StatusBar StatusBar1 
      Align           =   2  'Align Bottom
      Height          =   372
      Left            =   0
      TabIndex        =   0
      Top             =   4416
      Width           =   8544
      _ExtentX        =   15071
      _ExtentY        =   656
      Style           =   1
      SimpleText      =   ""
      _Version        =   327680
      BeginProperty Panels {0713E89E-850A-101B-AFC0-4210102A8DA7} 
         NumPanels       =   1
         BeginProperty Panel1 {0713E89F-850A-101B-AFC0-4210102A8DA7} 
            TextSave        =   ""
            Key             =   ""
            Object.Tag             =   ""
         EndProperty
      EndProperty
      MouseIcon       =   "regclone.frx":1A44
   End
   Begin VB.Menu mnupad_Reg 
      Caption         =   "&Registry"
      Begin VB.Menu mnuRegistry 
         Caption         =   "&Import Registry File..."
         Index           =   0
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "&Export Registry File..."
         Index           =   1
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "-"
         Index           =   2
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "&Connect Network Registry..."
         Index           =   3
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "&Disconnect Network Registry"
         Index           =   4
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "-"
         Index           =   5
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "&Print"
         Index           =   6
         Shortcut        =   ^P
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "-"
         Index           =   7
      End
      Begin VB.Menu mnuRegistry 
         Caption         =   "E&xit"
         Index           =   8
      End
   End
   Begin VB.Menu mnupad_Edit 
      Caption         =   "&Edit"
   End
   Begin VB.Menu mnupad_View 
      Caption         =   "&View"
   End
   Begin VB.Menu mnupad_Help 
      Caption         =   "&Help"
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim blnWinNT3 As Boolean, blnWinNT4 As Boolean


Private Sub Form_Load()

Dim intctr As Integer, intHdrWidth As Integer
Dim hKey As Long
Dim lngLenSubkeyName As Long
Dim strSubkeyName As String
Dim strNode As String, strClass As String
Dim nodRegTree As Node

Dim udtOS As OSVERSIONINFO

udtOS.dwOSVersionInfoSize = Len(udtOS)
Call GetVersionEx(udtOS)
If udtOS.dwPlatformId = VER_PLATFORM_WIN32_NT Then
   If udtOS.dwMajorVersion = 3 Then
      blnWinNT3 = True
   Else
      blnWinNT4 = True
   End If
End If
' Create ListView column headers
intHdrWidth = (ListView1.Width / 2) * 0.84
Dim objHeader As ColumnHeader
Set objHeader = ListView1.ColumnHeaders.Add(, , "Value Name", intHdrWidth)
Set objHeader = ListView1.ColumnHeaders.Add(, , "Data", intHdrWidth)

' Add "My Computer" as top-level node
Set nodRegTree = TreeView1.Nodes.Add(, , "home", "My Computer", "comp")

nodRegTree.Tag = 1      ' Mark as fully expanded
' Add six top-level keys as nodes of "My Computer"
Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKCR", "HKEY_CLASSES_ROOT", "closed", "open")
Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKCU", "HKEY_CURRENT_USER", "closed", "open")
Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKLM", "HKEY_LOCAL_MACHINE", "closed", "open")
Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKU", "HKEY_USERS", "closed", "open")
If Not blnWinNT3 Then
   Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKCC", "HKEY_CURRENT_CONFIG", "closed", "open")
End If
If Not blnWinNT3 Then
   Set nodRegTree = TreeView1.Nodes.Add("home", tvwChild, "HKDD", "HKEY_DYN_DATA", "closed", "open")
End If
' Display tree view up to this point
nodRegTree.EnsureVisible

' Check that each root key has at least 1 subkey
For intctr = 1 To TreeView1.Nodes.Count
   strNode = TreeView1.Nodes.Item(intctr).Key
   If strNode <> "home" Then
      ' Convert node abbreviation to handle
      Select Case strNode
         Case "HKCR"
            hKey = HKEY_CLASSES_ROOT
         Case "HKCU"
            hKey = HKEY_CURRENT_USER
         Case "HKLM"
            hKey = HKEY_LOCAL_MACHINE
         Case "HKU"
            hKey = HKEY_USERS
         Case "HKCC"
            hKey = HKEY_CURRENT_CONFIG
         Case "HKDD"
            hKey = HKEY_DYN_DATA
      End Select
      ' Get size of each key's longest name to allocate buffer
      Call RegQueryInfoKey(hKey, 0, 0, 0, 0, lngLenSubkeyName, 0, 0, 0, 0, 0, 0)
      lngLenSubkeyName = lngLenSubkeyName + 1
      strSubkeyName = String(lngLenSubkeyName + 1, 0)
      ' Retrieve one subkey
      If RegEnumKeyEx(hKey, 0, strSubkeyName, lngLenSubkeyName, 0&, _
                      strClass, ByVal 0, ByVal 0&) = ERROR_SUCCESS Then
         strSubkeyName = Left(strSubkeyName, lngLenSubkeyName)
         'Add node to top-level key so icon appears with a "+"
         Set nodRegTree = TreeView1.Nodes.Add(strNode, tvwChild, _
                          , strSubkeyName, "closed", "open")
      End If
   End If
Next

End Sub


Private Sub mnuRegistry_Click(Index As Integer)
Dim newNode As Node
Dim whoName As String, cuString As String, lmString As String

' figure out who to connect to
GetRemoteName.Show


whoName = GetRemoteName.RemoteName.Text

Set newNode = TreeView1.Nodes.Add("home", tvwNext, whoName, whoName, "comp")
newNode.Tag = 1      ' Mark as fully expanded
lmString = whoName + "HKLM"
cuString = whoName + "HKCU"

Set newNode = TreeView1.Nodes.Add(whoName, tvwChild, cuString, "HKEY_CURRENT_USER", "closed", "open")
newNode.Tag = 0
Set newNode = TreeView1.Nodes.Add(whoName, tvwChild, lmString, "HKEY_LOCAL_MACHINE", "closed", "open")
newNode.Tag = 0

End Sub


Private Sub TreeView1_Collapse(ByVal Node As Node)

Call TreeView1_NodeClick(Node)


End Sub

Private Sub TreeView1_Expand(ByVal Node As Node)

' My Computer is constant – nothing to do other than expand
If Node.Text = "My Computer" Then Exit Sub

Dim intctr As Integer
Dim hKey As Long, hRootKey As Long, hChildKey As Long
Dim lngSubkeys As Long, lngValues As Long
Dim lngLenSubkeyName As Long, lngLenValueName As Long
Dim lngLenValueData As Long, lngLenSubkey As Long
Dim lngIndex As Long, lngSubSubkeys As Long
Dim lngChildren As Long, lngNodeIndex As Long
Dim strSubkey As String, strRoot As String
Dim strPath As String
Dim blnKeyOpen As Boolean
Dim nodRegTree As Node

' Parse node name
strPath = Node.FullPath
strPath = Mid(strPath, InStr(1, strPath, "\") + 1)
If InStr(1, strPath, "\") > 0 Then
   strRoot = Left(strPath, InStr(1, strPath, "\") - 1)
   strSubkey = Mid(strPath, InStr(1, strPath, "\") + 1)
Else
   strRoot = strPath
End If
Select Case strRoot
   Case "HKEY_CLASSES_ROOT"
      hRootKey = HKEY_CLASSES_ROOT
   Case "HKEY_CURRENT_USER"
      hRootKey = HKEY_CURRENT_USER
   Case "HKEY_LOCAL_MACHINE"
      hRootKey = HKEY_LOCAL_MACHINE
   Case "HKEY_USERS"
      hRootKey = HKEY_USERS
   Case "HKEY_CURRENT_CONFIG"
      hRootKey = HKEY_CURRENT_CONFIG
   Case "HKEY_DYN_DATA"
      hRootKey = HKEY_DYN_DATA
End Select
' Gather subkey information
If Len(Trim(strSubkey)) > 0 Then
   Call RegOpenKey(hRootKey, strSubkey, hKey)
   blnKeyOpen = True
Else
   hKey = hRootKey
End If
Call RegQueryInfoKey(hKey, 0, 0, 0, lngSubkeys, lngLenSubkeyName, _
                     0, lngValues, lngLenValueName, lngLenValueData, 0, 0)
' See if node is fully expanded
If (Val(Node.Tag)) <> 1 Or (Node.Children <> lngSubkeys) Then
   ' Delete existing nodes
   lngChildren = Node.Children
   For intctr = 1 To lngChildren
      TreeView1.Nodes.Remove Node.Child.Index
   Next
   ' Enumerate subkeys
   For lngIndex = 0 To lngSubkeys - 1
      lngLenSubkey = lngLenSubkeyName + 1
      strSubkey = String(lngLenSubkey, 0)
      Call RegEnumKeyEx(hKey, lngIndex, strSubkey, lngLenSubkey, 0&, 0, 0, 0)
      strSubkey = Left(strSubkey, lngLenSubkey)
      ' Add node
      Set nodRegTree = TreeView1.Nodes.Add(Node.Index, tvwChild, , strSubkey, "closed", "open")
      ' Determine if new node has subkeys
      Call RegOpenKey(hKey, strSubkey, hChildKey)
      Call RegQueryInfoKey(hChildKey, 0, 0, 0, lngSubSubkeys, lngLenSubkey, _
                     0, 0, 0, 0, 0, 0)
      If lngSubSubkeys > 0 Then
         lngLenSubkey = lngLenSubkey + 1
         strSubkey = String(lngLenSubkey, 0)
         Call RegEnumKeyEx(hChildKey, 0, strSubkey, lngLenSubkey, 0&, 0, 0, 0)
         Call RegCloseKey(hChildKey)
         ' Add to most recent key
         lngNodeIndex = nodRegTree.Index
         Set nodRegTree = TreeView1.Nodes.Add(lngNodeIndex, tvwChild, , strSubkey, "closed", "open")
      End If
   Next
   Node.Tag = 1
End If
Node.Sorted = True
' Close Registry key
If blnKeyOpen Then Call RegCloseKey(hKey)

End Sub

Private Sub TreeView1_NodeClick(ByVal Node As Node)

' If node is "My Computer", clear ListView
If Node.Text = "My Computer" Then
   ListView1.ListItems.Clear
   Exit Sub
End If

Dim intPos As Integer, intctr As Integer, intPwr As Integer
Dim hRootKey As Long, hKey As Long, lngDataType As Long
Dim lngValues As Long, lngIndex As Long
Dim lngMaxNameLen As Long, lngMaxValueLen As Long
Dim lngNameLen As Long, lngValueLen As Long, lngTemp As Long
Dim lngLenDW As Long
Dim strPath As String, strRoot As String, strData As String
Dim strTemp As String, strHex As String
Dim strValueName As String, strIcon As String
Dim bytValue() As Byte
Dim blnOpenKey As Boolean
Dim objLItem As ListItem
' Parse node
strPath = Node.FullPath
strPath = Mid(strPath, InStr(1, strPath, "My Computer\") + 12)
intPos = InStr(1, strPath, "\")
If intPos > 0 Then
   strRoot = Left(strPath, intPos - 1)
   strPath = Mid(strPath, intPos + 1)
Else
   strRoot = strPath
   strPath = ""
End If

Select Case strRoot
   Case "HKEY_CLASSES_ROOT"
      hRootKey = HKEY_CLASSES_ROOT
   Case "HKEY_LOCAL_MACHINE"
      hRootKey = HKEY_LOCAL_MACHINE
   Case "HKEY_CURRENT_USER"
      hRootKey = HKEY_CURRENT_USER
   Case "HKEY_USERS"
      hRootKey = HKEY_USERS
   Case "HKEY_CURRENT_CONFIG"
      hRootKey = HKEY_CURRENT_CONFIG
   Case "HKEY_DYN_DATA"
      hRootKey = HKEY_DYN_DATA
End Select

' Clear current contents of ListView control
ListView1.ListItems.Clear
' Open registry key
If Len(Trim(strPath)) > 0 Then
   Call RegOpenKey(hRootKey, strPath, hKey)
   blnOpenKey = True
Else
   hKey = hRootKey
End If

' Get value information
Call RegQueryInfoKey(hKey, 0, 0, 0, 0, 0, 0, lngValues, _
                     lngMaxNameLen, lngMaxValueLen, 0, 0)
' Add default value entry if none is present
If lngValues = 0 Then
   Set objLItem = ListView1.ListItems.Add(, , "<Default>", "string", "string")
   Exit Sub
End If
' Redimension byte array for data
ReDim bytValue(lngMaxValueLen)
' Enumerate value entries
For lngIndex = 0 To lngValues - 1
   lngNameLen = lngMaxNameLen + 1
   strValueName = String(lngMaxNameLen, 0)
   lngValueLen = lngMaxValueLen
   Call RegEnumValue(hKey, lngIndex, strValueName, lngNameLen, 0, _
                     lngDataType, bytValue(0), lngValueLen)
   ' Determine icon type
   Select Case lngDataType
      Case REG_SZ, REG_MULTI_SZ, REG_EXPAND_SZ
         strIcon = "string"
      Case Else
         strIcon = "bin"
   End Select
   If lngNameLen = 0 Then
      strValueName = ""
      Set objLItem = ListView1.ListItems.Add(, , "< Default >", strIcon, strIcon)
   Else
      strValueName = Left(strValueName, lngNameLen)
      Set objLItem = ListView1.ListItems.Add(, , strValueName, strIcon, strIcon)
   End If
   ' Format and display data
   Select Case lngDataType
      Case REG_SZ, REG_EXPAND_SZ
         strTemp = String(lngValueLen, 0)
         Call RegQueryValueEx(hKey, strValueName, 0, 0, ByVal strTemp, lngValueLen)
         objLItem.SubItems(1) = Left(strTemp, lngValueLen)
      Case REG_MULTI_SZ
         strTemp = String(lngValueLen, 0)
         Call RegQueryValueEx(hKey, strValueName, 0, 0, ByVal strTemp, lngValueLen)
         strTemp = Left(strTemp, lngValueLen - 2)
         intPos = 1
         While intPos > 0
            intPos = InStr(1, strTemp, Chr(0))
            If intPos > 1 Then
               strTemp = Left(strTemp, intPos - 1) & "|" & Mid(strTemp, intPos + 1)
            End If
         Wend
         objLItem.SubItems(1) = strTemp
      Case REG_BINARY, REG_DWORD_BIG_ENDIAN
         strTemp = ""
         For intctr = 0 To lngValueLen - 1
            strHex = Hex(bytValue(intctr))
            If Len(strHex) = 1 Then strHex = "0" & strHex
            strTemp = strTemp & strHex & " "
         Next
         objLItem.SubItems(1) = strTemp
      Case REG_DWORD
         lngLenDW = Len(lngTemp)
         Call RegQueryValueEx(hKey, strValueName, 0, 0, lngTemp, lngLenDW)
         objLItem.SubItems(1) = lngTemp
      End Select
Next
' Close open key
If blnOpenKey Then Call RegCloseKey(hKey)
   
End Sub


