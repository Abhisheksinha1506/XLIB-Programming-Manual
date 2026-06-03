/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Sun Oct 25 21:47:49 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\OCRServer\OCRServer.idl:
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

#ifndef __OCRServer_h__
#define __OCRServer_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IOcrProcessor_FWD_DEFINED__
#define __IOcrProcessor_FWD_DEFINED__
typedef interface IOcrProcessor IOcrProcessor;
#endif 	/* __IOcrProcessor_FWD_DEFINED__ */


#ifndef __ISpell_FWD_DEFINED__
#define __ISpell_FWD_DEFINED__
typedef interface ISpell ISpell;
#endif 	/* __ISpell_FWD_DEFINED__ */


#ifndef __IDispSpell_FWD_DEFINED__
#define __IDispSpell_FWD_DEFINED__
typedef interface IDispSpell IDispSpell;
#endif 	/* __IDispSpell_FWD_DEFINED__ */


#ifndef __OcrProcessor_FWD_DEFINED__
#define __OcrProcessor_FWD_DEFINED__

#ifdef __cplusplus
typedef class OcrProcessor OcrProcessor;
#else
typedef struct OcrProcessor OcrProcessor;
#endif /* __cplusplus */

#endif 	/* __OcrProcessor_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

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


/* interface __MIDL_itf_OCRServer_0209 */
/* [local] */ 

struct  PossibleWords
    {
    wchar_t wszOne[ 16 ];
    wchar_t wszTwo[ 16 ];
    };


extern RPC_IF_HANDLE __MIDL_itf_OCRServer_0209_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_OCRServer_0209_v0_0_s_ifspec;

#ifndef __ISpell_INTERFACE_DEFINED__
#define __ISpell_INTERFACE_DEFINED__

/* interface ISpell */
/* [uuid][object] */ 


EXTERN_C const IID IID_ISpell;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("00000002-AAAA-11D1-8753-006008CDD9AE")
    ISpell : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Check( 
            /* [string][in] */ wchar_t __RPC_FAR *pwszWord,
            /* [out] */ struct PossibleWords __RPC_FAR *pWords) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct ISpellVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            ISpell __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            ISpell __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            ISpell __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Check )( 
            ISpell __RPC_FAR * This,
            /* [string][in] */ wchar_t __RPC_FAR *pwszWord,
            /* [out] */ struct PossibleWords __RPC_FAR *pWords);
        
        END_INTERFACE
    } ISpellVtbl;

    interface ISpell
    {
        CONST_VTBL struct ISpellVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define ISpell_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define ISpell_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define ISpell_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define ISpell_Check(This,pwszWord,pWords)	\
    (This)->lpVtbl -> Check(This,pwszWord,pWords)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE ISpell_Check_Proxy( 
    ISpell __RPC_FAR * This,
    /* [string][in] */ wchar_t __RPC_FAR *pwszWord,
    /* [out] */ struct PossibleWords __RPC_FAR *pWords);


void __RPC_STUB ISpell_Check_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __ISpell_INTERFACE_DEFINED__ */


#ifndef __IDispSpell_INTERFACE_DEFINED__
#define __IDispSpell_INTERFACE_DEFINED__

/* interface IDispSpell */
/* [uuid][dual][object] */ 


EXTERN_C const IID IID_IDispSpell;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("00000003-AAAA-11D1-8753-006008CDD9AE")
    IDispSpell : public IDispatch
    {
    public:
        virtual /* [id] */ HRESULT STDMETHODCALLTYPE Check( void) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IDispSpellVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IDispSpell __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IDispSpell __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IDispSpell __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            IDispSpell __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            IDispSpell __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            IDispSpell __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            IDispSpell __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        /* [id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Check )( 
            IDispSpell __RPC_FAR * This);
        
        END_INTERFACE
    } IDispSpellVtbl;

    interface IDispSpell
    {
        CONST_VTBL struct IDispSpellVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IDispSpell_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IDispSpell_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IDispSpell_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IDispSpell_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IDispSpell_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IDispSpell_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IDispSpell_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define IDispSpell_Check(This)	\
    (This)->lpVtbl -> Check(This)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [id] */ HRESULT STDMETHODCALLTYPE IDispSpell_Check_Proxy( 
    IDispSpell __RPC_FAR * This);


void __RPC_STUB IDispSpell_Check_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IDispSpell_INTERFACE_DEFINED__ */



#ifndef __OCRSERVERLib_LIBRARY_DEFINED__
#define __OCRSERVERLib_LIBRARY_DEFINED__

/* library OCRSERVERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_OCRSERVERLib;

EXTERN_C const CLSID CLSID_OcrProcessor;

#ifdef __cplusplus

class DECLSPEC_UUID("926AC9C4-6C4A-11D2-87D1-006008CDD9AE")
OcrProcessor;
#endif
#endif /* __OCRSERVERLib_LIBRARY_DEFINED__ */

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
