
OCRServerps.dll: dlldata.obj OCRServer_p.obj OCRServer_i.obj
	link /dll /out:OCRServerps.dll /def:OCRServerps.def /entry:DllMain dlldata.obj OCRServer_p.obj OCRServer_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del OCRServerps.dll
	@del OCRServerps.lib
	@del OCRServerps.exp
	@del dlldata.obj
	@del OCRServer_p.obj
	@del OCRServer_i.obj
