VERSION 5.00
Object = "{67397AA1-7FB1-11D0-B148-00A0C922E820}#6.0#0"; "MSADODC.OCX"
Object = "{F0D2F211-CCB0-11D0-A316-00AA00688B10}#1.0#0"; "MSDATLST.OCX"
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
   Begin MSAdodcLib.Adodc adcStates 
      Height          =   795
      Left            =   1620
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      ConnectMode     =   0
      CursorLocation  =   3
      IsolationLevel  =   -1
      ConnectionTimeout=   15
      CommandTimeout  =   30
      CursorType      =   3
      LockType        =   3
      CommandType     =   8
      CursorOptions   =   0
      CacheSize       =   50
      MaxRecords      =   0
      BOFAction       =   0
      EOFAction       =   0
      ConnectStringType=   1
      Appearance      =   1
      BackColor       =   -2147483643
      ForeColor       =   -2147483640
      Orientation     =   0
      Enabled         =   -1
      Connect         =   ""
      OLEDBString     =   ""
      OLEDBFile       =   ""
      DataSourceName  =   ""
      OtherAttributes =   ""
      UserName        =   ""
      Password        =   ""
      RecordSource    =   ""
      Caption         =   "Adodc1"
      BeginProperty Font {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "MS Sans Serif"
         Size            =   8.25
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      _Version        =   393216
   End
   Begin MSAdodcLib.Adodc adcPeople 
      Height          =   795
      Left            =   1620
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      ConnectMode     =   0
      CursorLocation  =   3
      IsolationLevel  =   -1
      ConnectionTimeout=   15
      CommandTimeout  =   30
      CursorType      =   3
      LockType        =   3
      CommandType     =   8
      CursorOptions   =   0
      CacheSize       =   50
      MaxRecords      =   0
      BOFAction       =   0
      EOFAction       =   0
      ConnectStringType=   1
      Appearance      =   1
      BackColor       =   -2147483643
      ForeColor       =   -2147483640
      Orientation     =   0
      Enabled         =   -1
      Connect         =   ""
      OLEDBString     =   ""
      OLEDBFile       =   ""
      DataSourceName  =   ""
      OtherAttributes =   ""
      UserName        =   ""
      Password        =   ""
      RecordSource    =   ""
      Caption         =   "Adodc1"
      BeginProperty Font {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "MS Sans Serif"
         Size            =   8.25
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      _Version        =   393216
   End
   Begin MSDataListLib.DataCombo dtcStates 
      Height          =   315
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   556
      _Version        =   393216
      Text            =   "DataCombo1"
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
'For this example, create the following controls: _
    a DataCombo named dtcStates _
    an ADO Data control named adcPeople _
    an ADO Data control named adcStates

Option Explicit

Dim lblName As Label
Dim lblCompany As Label
Dim lblState As Label
Dim txtLastName As TextBox
Dim txtFirstName As TextBox
Dim txtCompany As TextBox

Private Sub Form_Load()
    'The following line may help to locate the bitmaps
    ChDir App.Path
    
    'Create controls
    Set lblName = Me.Controls.Add("vb.label", "lblName", Me)
    lblName.Caption = "&Name:"
    lblName.TabIndex = 0
    lblName.Visible = True
    
    'These TextBox controls are bound to an ADO Data _
    control at runtime.
    Set txtFirstName = Me.Controls.Add("vb.textbox", "txtFirstName", Me)
    Set txtFirstName.DataSource = Me.adcPeople
    txtFirstName.DataField = "FIRSTNAME"
    txtFirstName.TabIndex = 1
    txtFirstName.Visible = True
    
    Set txtLastName = Me.Controls.Add("vb.textbox", "txtLastName", Me)
    Set txtLastName.DataSource = Me.adcPeople
    txtLastName.DataField = "LASTNAME"
    txtLastName.TabIndex = 2
    txtLastName.Visible = True
    
    Set lblCompany = Me.Controls.Add("vb.label", "lblCompany", Me)
    lblCompany.Caption = "Company:"
    lblCompany.TabIndex = 3
    lblCompany.Visible = True
    
    Set txtCompany = Me.Controls.Add("vb.textbox", "txtCompany", Me)
    Set txtCompany.DataSource = Me.adcPeople
    txtCompany.DataField = "COMPANY"
    txtCompany.TabIndex = 4
    txtCompany.Visible = True
    
    Set lblState = Me.Controls.Add("vb.label", "lblState", Me)
    lblState.Caption = "State:"
    lblState.TabIndex = 5
    lblState.Visible = True
    
    'adcPeople is the main ADO Data control for the _
        form. The DataCombo is bound to the StateCode _
        column. The rows will be populated from the _
        adcStates StateName field, but the StateCode field _
        from the adcStates control will be used to set the _
        StateCode field in the adcPeople control.
    
    Set Me.dtcStates.DataSource = Me.adcPeople
    Set Me.dtcStates.RowSource = Me.adcStates
    
    Me.dtcStates.DataField = "StateCode"
    Me.dtcStates.ListField = "StateName"
    Me.dtcStates.BoundColumn = "StateCode"
    Me.dtcStates.TabIndex = 6
    
    'Here we'll connect to the data provider
    Me.adcPeople.ConnectionString = "Provider=Microsoft.Jet.OLEDB.3.51;Persist Security Info=False;Data Source=book.mdb"
    Me.adcPeople.RecordSource = _
        "Select " & _
            "FirstName, " & _
            "LastName, " & _
            "Company, " & _
            "StateCode " & _
        "From " & _
            "People " & _
        "Order By " & _
            "LastName, " & _
            "FirstName "
            
    Me.adcPeople.Caption = ""
    Me.adcPeople.Visible = True
    Me.adcPeople.Align = vbAlignBottom
    Me.adcPeople.Refresh
    Me.adcStates.ConnectionString = "Provider=Microsoft.Jet.OLEDB.3.51;Persist Security Info=False;Data Source=book.mdb"
    Me.adcStates.RecordSource = _
        "Select " & _
            "StateCode, " & _
            "StateName " & _
        "From " & _
            "States " & _
        "Order By " & _
            "StateCode"
            
    Me.adcStates.Visible = False
    
    Me.adcStates.Refresh
    
    Me.adcPeople.Recordset.MoveFirst
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1785 Or Me.ScaleWidth < 3750 Then _
        Exit Sub
    
    lblName.Move 120, 180, 1095, 255
    lblCompany.Move 120, 615, 1095, 255
    lblState.Move 120, 1050, 1095, 255
    txtFirstName.Move 1335, 120, 1095, 315
    txtLastName.Move 2550, 120, Me.ScaleWidth - 2670, 315
    txtCompany.Move 1335, 555, Me.ScaleWidth - 1455, 315
    Me.dtcStates.Move 1335, 1035, Me.ScaleWidth - 1455
End Sub
