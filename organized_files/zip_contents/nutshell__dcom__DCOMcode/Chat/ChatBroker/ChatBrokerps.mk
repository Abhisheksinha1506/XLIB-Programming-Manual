
ChatBrokerps.dll: dlldata.obj ChatBroker_p.obj ChatBroker_i.obj
	link /dll /out:ChatBrokerps.dll /def:ChatBrokerps.def /entry:DllMain dlldata.obj ChatBroker_p.obj ChatBroker_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del ChatBrokerps.dll
	@del ChatBrokerps.lib
	@del ChatBrokerps.exp
	@del dlldata.obj
	@del ChatBroker_p.obj
	@del ChatBroker_i.obj
