/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Sun Oct 25 23:33:49 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Cyber\ATLCyberServer\ATLCyberServer.idl:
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

#ifndef __ATLCyberServer_h__
#define __ATLCyberServer_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IATLCyberOcr_FWD_DEFINED__
#define __IATLCyberOcr_FWD_DEFINED__
typedef interface IATLCyberOcr IATLCyberOcr;
#endif 	/* __IATLCyberOcr_FWD_DEFINED__ */


#ifndef __IOcrProcessor_FWD_DEFINED__
#define __IOcrProcessor_FWD_DEFINED__
typedef interface IOcrProcessor IOcrProcessor;
#endif 	/* __IOcrProcessor_FWD_DEFINED__ */


#ifndef __ATLCyberOcr_FWD_DEFINED__
#define __ATLCyberOcr_FWD_DEFINED__

#ifdef __cplusplus
typedef class ATLCyberOcr ATLCyberOcr;
#else
typedef struct ATLCyberOcr ATLCyberOcr;
#endif /* __cplusplus */

#endif 	/* __ATLCyberOcr_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __IATLCyberOcr_INTERFACE_DEFINED__
#define __IATLCyberOcr_INTERFACE_DEFINED__

/* interface IATLCyberOcr */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_IATLCyberOcr;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("926AC9E5-6C4A-11D2-87D1-006008CDD9AE")
    IATLCyberOcr : public IDispatch
    {
    public:
        virtual /* [helpstring][id][propget] */ HRESULT STDMETHODCALLTYPE get_OCRServerName( 
            /* [retval][out] */ BSTR __RPC_FAR *pVal) = 0;
        
        virtual /* [helpstring][id][propput] */ HRESULT STDMETHODCALLTYPE put_OCRServerName( 
            /* [in] */ BSTR newVal) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE OcrImage( 
            /* [in] */ BSTR Image,
            /* [retval][out] */ BSTR __RPC_FAR *pText) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IATLCyberOcrVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IATLCyberOcr __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IATLCyberOcr __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        /* [helpstring][id][propget] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *get_OCRServerName )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [retval][out] */ BSTR __RPC_FAR *pVal);
        
        /* [helpstring][id][propput] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *put_OCRServerName )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ BSTR newVal);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *OcrImage )( 
            IATLCyberOcr __RPC_FAR * This,
            /* [in] */ BSTR Image,
            /* [retval][out] */ BSTR __RPC_FAR *pText);
        
        END_INTERFACE
    } IATLCyberOcrVtbl;

    interface IATLCyberOcr
    {
        CONST_VTBL struct IATLCyberOcrVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IATLCyberOcr_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IATLCyberOcr_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IATLCyberOcr_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IATLCyberOcr_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IATLCyberOcr_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IATLCyberOcr_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IATLCyberOcr_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define IATLCyberOcr_get_OCRServerName(This,pVal)	\
    (This)->lpVtbl -> get_OCRServerName(This,pVal)

#define IATLCyberOcr_put_OCRServerName(This,newVal)	\
    (This)->lpVtbl -> put_OCRServerName(This,newVal)

#define IATLCyberOcr_OcrImage(This,Image,pText)	\
    (This)->lpVtbl -> OcrImage(This,Image,pText)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring][id][propget] */ HRESULT STDMETHODCALLTYPE IATLCyberOcr_get_OCRServerName_Proxy( 
    IATLCyberOcr __RPC_FAR * This,
    /* [retval][out] */ BSTR __RPC_FAR *pVal);


void __RPC_STUB IATLCyberOcr_get_OCRServerName_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id][propput] */ HRESULT STDMETHODCALLTYPE IATLCyberOcr_put_OCRServerName_Proxy( 
    IATLCyberOcr __RPC_FAR * This,
    /* [in] */ BSTR newVal);


void __RPC_STUB IATLCyberOcr_put_OCRServerName_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE IATLCyberOcr_OcrImage_Proxy( 
    IATLCyberOcr __RPC_FAR * This,
    /* [in] */ BSTR Image,
    /* [retval][out] */ BSTR __RPC_FAR *pText);


void __RPC_STUB IATLCyberOcr_OcrImage_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IATLCyberOcr_INTERFACE_DEFINED__ */


#ifndef __IOcrProcessor_INTERFACE_DEFINED__
#define __IOcrProcessor_INTERFACE_DEFINED__

/* interface IOcrProcessor */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_IOcrProcessor;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("926AC9C3-6C4A-11D2-87D1-006008CDD9AE")
    IOcrProcessor : public IDispatch
    {
    public:
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE OcrWholeImage( 
            /* [in] */ VARIANT binaryImageArray,
            /* [retval][out] */ BSTR __RPC_FAR *pOcrText) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IOcrProcessorVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IOcrProcessor __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IOcrProcessor __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IOcrProcessor __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            IOcrProcessor __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            IOcrProcessor __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            IOcrProcessor __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            IOcrProcessor __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *OcrWholeImage )( 
            IOcrProcessor __RPC_FAR * This,
            /* [in] */ VARIANT binaryImageArray,
            /* [retval][out] */ BSTR __RPC_FAR *pOcrText);
        
        END_INTERFACE
    } IOcrProcessorVtbl;

    interface IOcrProcessor
    {
        CONST_VTBL struct IOcrProcessorVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IOcrProcessor_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IOcrProcessor_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IOcrProcessor_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IOcrProcessor_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IOcrProcessor_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IOcrProcessor_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IOcrProcessor_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define IOcrProcessor_OcrWholeImage(This,binaryImageArray,pOcrText)	\
    (This)->lpVtbl -> OcrWholeImage(This,binaryImageArray,pOcrText)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE IOcrProcessor_OcrWholeImage_Proxy( 
    IOcrProcessor __RPC_FAR * This,
    /* [in] */ VARIANT binaryImageArray,
    /* [retval][out] */ BSTR __RPC_FAR *pOcrText);


void __RPC_STUB IOcrProcessor_OcrWholeImage_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IOcrProcessor_INTERFACE_DEFINED__ */



#ifndef __ATLCYBERSERVERLib_LIBRARY_DEFINED__
#define __ATLCYBERSERVERLib_LIBRARY_DEFINED__

/* library ATLCYBERSERVERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_ATLCYBERSERVERLib;

EXTERN_C const CLSID CLSID_ATLCyberOcr;

#ifdef __cplusplus

class DECLSPEC_UUID("926AC9E6-6C4A-11D2-87D1-006008CDD9AE")
ATLCyberOcr;
#endif
#endif /* __ATLCYBERSERVERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

unsigned long             __RPC_USER  BSTR_UserSize(     unsigned long __RPC_FAR *, unsigned long            , BSTR __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  BSTR_UserMarshal(  unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, BSTR __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  BSTR_UserUnmarshal(unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, BSTR __RPC_FAR * ); 
void                      __RPC_USER  BSTR_UserFree(     unsigned long __RPC_FAR *, BSTR __RPC_FAR * ); 

unsigned long             __RPC_USER  VARIANT_UserSize(     unsigned long __RPC_FAR *, unsigned long            , VARIANT __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  VARIANT_UserMarshal(  unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, VARIANT __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  VARIANT_UserUnmarshal(unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, VARIANT __RPC_FAR * ); 
void                      __RPC_USER  VARIANT_UserFree(     unsigned long __RPC_FAR *, VARIANT __RPC_FAR * ); 

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
