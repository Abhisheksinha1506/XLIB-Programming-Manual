
ATLCyberServerps.dll: dlldata.obj ATLCyberServer_p.obj ATLCyberServer_i.obj
	link /dll /out:ATLCyberServerps.dll /def:ATLCyberServerps.def /entry:DllMain dlldata.obj ATLCyberServer_p.obj ATLCyberServer_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del ATLCyberServerps.dll
	@del ATLCyberServerps.lib
	@del ATLCyberServerps.exp
	@del dlldata.obj
	@del ATLCyberServer_p.obj
	@del ATLCyberServer_i.obj
