/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Mon Oct 26 03:30:41 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Security\SecureOcrServer\SecureOcrServer.idl:
    Oicf (OptLev=i2), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 440
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __SecureOcrServer_h__
#define __SecureOcrServer_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __ISecureOcrProcessor_FWD_DEFINED__
#define __ISecureOcrProcessor_FWD_DEFINED__
typedef interface ISecureOcrProcessor ISecureOcrProcessor;
#endif 	/* __ISecureOcrProcessor_FWD_DEFINED__ */


#ifndef __SecureOcrProcessor_FWD_DEFINED__
#define __SecureOcrProcessor_FWD_DEFINED__

#ifdef __cplusplus
typedef class SecureOcrProcessor SecureOcrProcessor;
#else
typedef struct SecureOcrProcessor SecureOcrProcessor;
#endif /* __cplusplus */

#endif 	/* __SecureOcrProcessor_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __ISecureOcrProcessor_INTERFACE_DEFINED__
#define __ISecureOcrProcessor_INTERFACE_DEFINED__

/* interface ISecureOcrProcessor */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_ISecureOcrProcessor;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("7084559B-6CA1-11D2-87D2-006008CDD9AE")
    ISecureOcrProcessor : public IDispatch
    {
    public:
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE SecureOcrImage( void) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct ISecureOcrProcessorVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            ISecureOcrProcessor __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            ISecureOcrProcessor __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            ISecureOcrProcessor __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            ISecureOcrProcessor __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            ISecureOcrProcessor __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            ISecureOcrProcessor __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            ISecureOcrProcessor __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SecureOcrImage )( 
            ISecureOcrProcessor __RPC_FAR * This);
        
        END_INTERFACE
    } ISecureOcrProcessorVtbl;

    interface ISecureOcrProcessor
    {
        CONST_VTBL struct ISecureOcrProcessorVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define ISecureOcrProcessor_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define ISecureOcrProcessor_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define ISecureOcrProcessor_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define ISecureOcrProcessor_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define ISecureOcrProcessor_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define ISecureOcrProcessor_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define ISecureOcrProcessor_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define ISecureOcrProcessor_SecureOcrImage(This)	\
    (This)->lpVtbl -> SecureOcrImage(This)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ISecureOcrProcessor_SecureOcrImage_Proxy( 
    ISecureOcrProcessor __RPC_FAR * This);


void __RPC_STUB ISecureOcrProcessor_SecureOcrImage_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __ISecureOcrProcessor_INTERFACE_DEFINED__ */



#ifndef __SECUREOCRSERVERLib_LIBRARY_DEFINED__
#define __SECUREOCRSERVERLib_LIBRARY_DEFINED__

/* library SECUREOCRSERVERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_SECUREOCRSERVERLib;

EXTERN_C const CLSID CLSID_SecureOcrProcessor;

#ifdef __cplusplus

class DECLSPEC_UUID("7084559C-6CA1-11D2-87D2-006008CDD9AE")
SecureOcrProcessor;
#endif
#endif /* __SECUREOCRSERVERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
