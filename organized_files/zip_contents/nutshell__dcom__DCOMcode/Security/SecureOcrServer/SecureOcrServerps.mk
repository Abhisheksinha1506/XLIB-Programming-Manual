
SecureOcrServerps.dll: dlldata.obj SecureOcrServer_p.obj SecureOcrServer_i.obj
	link /dll /out:SecureOcrServerps.dll /def:SecureOcrServerps.def /entry:DllMain dlldata.obj SecureOcrServer_p.obj SecureOcrServer_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del SecureOcrServerps.dll
	@del SecureOcrServerps.lib
	@del SecureOcrServerps.exp
	@del dlldata.obj
	@del SecureOcrServer_p.obj
	@del SecureOcrServer_i.obj
