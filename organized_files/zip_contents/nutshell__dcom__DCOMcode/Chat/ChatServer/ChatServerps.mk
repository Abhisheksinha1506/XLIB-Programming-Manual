
ChatServerps.dll: dlldata.obj ChatServer_p.obj ChatServer_i.obj
	link /dll /out:ChatServerps.dll /def:ChatServerps.def /entry:DllMain dlldata.obj ChatServer_p.obj ChatServer_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del ChatServerps.dll
	@del ChatServerps.lib
	@del ChatServerps.exp
	@del dlldata.obj
	@del ChatServer_p.obj
	@del ChatServer_i.obj
