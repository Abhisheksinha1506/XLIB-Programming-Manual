
detailsps.dll: dlldata.obj details_p.obj details_i.obj
	link /dll /out:detailsps.dll /def:detailsps.def /entry:DllMain dlldata.obj details_p.obj details_i.obj kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib 

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL $<

clean:
	@del detailsps.dll
	@del detailsps.lib
	@del detailsps.exp
	@del dlldata.obj
	@del details_p.obj
	@del details_i.obj
