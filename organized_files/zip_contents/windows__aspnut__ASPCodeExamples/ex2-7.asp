<HTML>
<HEAD><TITLE>Function Example</TITLE></HEAD>
<BODY>
<%
' In this script we'll simply initialize a string
' example parameter, but this value could have
' come from another script.
strDomainString = "perl.ora.com"
strDomainType = DomainType(strDomainString)
%>
<%=strDomainString%> is a <%=strDomainType%> site.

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

</BODY>
</HTML>
