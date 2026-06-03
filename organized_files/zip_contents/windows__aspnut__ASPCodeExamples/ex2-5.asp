<SCRIPT LANGUAGE = "VBScript" RUNAT = SERVER>
Function DomainType(strDomainString)

	strPossibleDomain = Right(strDomainString, 3)

	Select Case Ucase(strPossibleDomain)
		Case "COM"
			DomainType = "company"
		Case "EDU"
			DomainType = "educational"
		Case "GOV"
			DomainType = "government_civil"
		Case "MIL"
			DomainType = "government_military"		
		Case Else
			DomainType = "UNKNOWN"
	End Select

End Function
</SCRIPT>
