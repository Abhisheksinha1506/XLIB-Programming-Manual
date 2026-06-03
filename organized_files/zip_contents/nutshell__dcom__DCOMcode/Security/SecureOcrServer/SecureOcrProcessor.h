// SecureOcrProcessor.h : Declaration of the CSecureOcrProcessor

#ifndef __SECUREOCRPROCESSOR_H_
#define __SECUREOCRPROCESSOR_H_

#include "resource.h"       // main symbols

#include "..\..\include\ImpersonatedUser.h"

/////////////////////////////////////////////////////////////////////////////
// CSecureOcrProcessor
class ATL_NO_VTABLE CSecureOcrProcessor : 
	public CComObjectRootEx<CComSingleThreadModel>,
	public CComCoClass<CSecureOcrProcessor, &CLSID_SecureOcrProcessor>,
	public ISupportErrorInfo,
	public IDispatchImpl<ISecureOcrProcessor, &IID_ISecureOcrProcessor, &LIBID_SECUREOCRSERVERLib>
{
public:
	CSecureOcrProcessor()
	{
	}

DECLARE_REGISTRY_RESOURCEID(IDR_SECUREOCRPROCESSOR)

DECLARE_PROTECT_FINAL_CONSTRUCT()

BEGIN_COM_MAP(CSecureOcrProcessor)
	COM_INTERFACE_ENTRY(ISecureOcrProcessor)
	COM_INTERFACE_ENTRY(IDispatch)
	COM_INTERFACE_ENTRY(ISupportErrorInfo)
END_COM_MAP()

// ISupportsErrorInfo
	STDMETHOD(InterfaceSupportsErrorInfo)(REFIID riid);

// ISecureOcrProcessor
public:
	STDMETHOD(SecureOcrImage)();
};

#endif //__SECUREOCRPROCESSOR_H_
