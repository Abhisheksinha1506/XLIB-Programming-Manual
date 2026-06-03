
ATLCyberCompositeps.dll: dlldata.obj ATLCyberComposite_p.obj ATLCyberComposite_i.obj
	link /dll /out:ATLCyberCompositeps.dll /def:ATLCyberCompositeps.def /entry:DllMain dlldata.obj ATLCyberComposite_p.obj ATLCyberComposite_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del ATLCyberCompositeps.dll
	@del ATLCyberCompositeps.lib
	@del ATLCyberCompositeps.exp
	@del dlldata.obj
	@del ATLCyberComposite_p.obj
	@del ATLCyberComposite_i.obj
