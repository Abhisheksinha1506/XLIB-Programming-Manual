/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Oct 21 02:57:36 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Chat\ChatServer\ChatServer.idl:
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

#ifndef __ChatServer_h__
#define __ChatServer_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IRegisterChatServer_FWD_DEFINED__
#define __IRegisterChatServer_FWD_DEFINED__
typedef interface IRegisterChatServer IRegisterChatServer;
#endif 	/* __IRegisterChatServer_FWD_DEFINED__ */


#ifndef __ISendMessage_FWD_DEFINED__
#define __ISendMessage_FWD_DEFINED__
typedef interface ISendMessage ISendMessage;
#endif 	/* __ISendMessage_FWD_DEFINED__ */


#ifndef __IReceiveMessage_FWD_DEFINED__
#define __IReceiveMessage_FWD_DEFINED__
typedef interface IReceiveMessage IReceiveMessage;
#endif 	/* __IReceiveMessage_FWD_DEFINED__ */


#ifndef ___ISendMessageEvents_FWD_DEFINED__
#define ___ISendMessageEvents_FWD_DEFINED__
typedef interface _ISendMessageEvents _ISendMessageEvents;
#endif 	/* ___ISendMessageEvents_FWD_DEFINED__ */


#ifndef __ChatServerObj_FWD_DEFINED__
#define __ChatServerObj_FWD_DEFINED__

#ifdef __cplusplus
typedef class ChatServerObj ChatServerObj;
#else
typedef struct ChatServerObj ChatServerObj;
#endif /* __cplusplus */

#endif 	/* __ChatServerObj_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __IRegisterChatServer_INTERFACE_DEFINED__
#define __IRegisterChatServer_INTERFACE_DEFINED__

/* interface IRegisterChatServer */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_IRegisterChatServer;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3284B5FE-6893-11D2-87CE-006008CDD9AE")
    IRegisterChatServer : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Register( 
            /* [in] */ IUnknown __RPC_FAR *pChatServer,
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Unregister( 
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IRegisterChatServerVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IRegisterChatServer __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IRegisterChatServer __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IRegisterChatServer __RPC_FAR * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Register )( 
            IRegisterChatServer __RPC_FAR * This,
            /* [in] */ IUnknown __RPC_FAR *pChatServer,
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Unregister )( 
            IRegisterChatServer __RPC_FAR * This,
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion);
        
        END_INTERFACE
    } IRegisterChatServerVtbl;

    interface IRegisterChatServer
    {
        CONST_VTBL struct IRegisterChatServerVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IRegisterChatServer_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IRegisterChatServer_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IRegisterChatServer_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IRegisterChatServer_Register(This,pChatServer,pwszDiscussion)	\
    (This)->lpVtbl -> Register(This,pChatServer,pwszDiscussion)

#define IRegisterChatServer_Unregister(This,pwszDiscussion)	\
    (This)->lpVtbl -> Unregister(This,pwszDiscussion)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring] */ HRESULT STDMETHODCALLTYPE IRegisterChatServer_Register_Proxy( 
    IRegisterChatServer __RPC_FAR * This,
    /* [in] */ IUnknown __RPC_FAR *pChatServer,
    /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion);


void __RPC_STUB IRegisterChatServer_Register_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring] */ HRESULT STDMETHODCALLTYPE IRegisterChatServer_Unregister_Proxy( 
    IRegisterChatServer __RPC_FAR * This,
    /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion);


void __RPC_STUB IRegisterChatServer_Unregister_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IRegisterChatServer_INTERFACE_DEFINED__ */


#ifndef __ISendMessage_INTERFACE_DEFINED__
#define __ISendMessage_INTERFACE_DEFINED__

/* interface ISendMessage */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_ISendMessage;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3284B60C-6893-11D2-87CE-006008CDD9AE")
    ISendMessage : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Talk( 
            /* [string][in] */ wchar_t __RPC_FAR *pMessage) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct ISendMessageVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            ISendMessage __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            ISendMessage __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            ISendMessage __RPC_FAR * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Talk )( 
            ISendMessage __RPC_FAR * This,
            /* [string][in] */ wchar_t __RPC_FAR *pMessage);
        
        END_INTERFACE
    } ISendMessageVtbl;

    interface ISendMessage
    {
        CONST_VTBL struct ISendMessageVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define ISendMessage_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define ISendMessage_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define ISendMessage_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define ISendMessage_Talk(This,pMessage)	\
    (This)->lpVtbl -> Talk(This,pMessage)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring] */ HRESULT STDMETHODCALLTYPE ISendMessage_Talk_Proxy( 
    ISendMessage __RPC_FAR * This,
    /* [string][in] */ wchar_t __RPC_FAR *pMessage);


void __RPC_STUB ISendMessage_Talk_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __ISendMessage_INTERFACE_DEFINED__ */


#ifndef __IReceiveMessage_INTERFACE_DEFINED__
#define __IReceiveMessage_INTERFACE_DEFINED__

/* interface IReceiveMessage */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_IReceiveMessage;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3CA09BF1-A827-11d1-87A6-006008CDD9AE")
    IReceiveMessage : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE OnReply( 
            /* [string][in] */ wchar_t __RPC_FAR *pwszReply) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IReceiveMessageVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IReceiveMessage __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IReceiveMessage __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IReceiveMessage __RPC_FAR * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *OnReply )( 
            IReceiveMessage __RPC_FAR * This,
            /* [string][in] */ wchar_t __RPC_FAR *pwszReply);
        
        END_INTERFACE
    } IReceiveMessageVtbl;

    interface IReceiveMessage
    {
        CONST_VTBL struct IReceiveMessageVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IReceiveMessage_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IReceiveMessage_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IReceiveMessage_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IReceiveMessage_OnReply(This,pwszReply)	\
    (This)->lpVtbl -> OnReply(This,pwszReply)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring] */ HRESULT STDMETHODCALLTYPE IReceiveMessage_OnReply_Proxy( 
    IReceiveMessage __RPC_FAR * This,
    /* [string][in] */ wchar_t __RPC_FAR *pwszReply);


void __RPC_STUB IReceiveMessage_OnReply_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IReceiveMessage_INTERFACE_DEFINED__ */



#ifndef __CHATSERVERLib_LIBRARY_DEFINED__
#define __CHATSERVERLib_LIBRARY_DEFINED__

/* library CHATSERVERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_CHATSERVERLib;

#ifndef ___ISendMessageEvents_DISPINTERFACE_DEFINED__
#define ___ISendMessageEvents_DISPINTERFACE_DEFINED__

/* dispinterface _ISendMessageEvents */
/* [helpstring][uuid] */ 


EXTERN_C const IID DIID__ISendMessageEvents;

#if defined(__cplusplus) && !defined(CINTERFACE)

    MIDL_INTERFACE("3284B60E-6893-11D2-87CE-006008CDD9AE")
    _ISendMessageEvents : public IDispatch
    {
    };
    
#else 	/* C style interface */

    typedef struct _ISendMessageEventsVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            _ISendMessageEvents __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            _ISendMessageEvents __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            _ISendMessageEvents __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            _ISendMessageEvents __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            _ISendMessageEvents __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            _ISendMessageEvents __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            _ISendMessageEvents __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        END_INTERFACE
    } _ISendMessageEventsVtbl;

    interface _ISendMessageEvents
    {
        CONST_VTBL struct _ISendMessageEventsVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define _ISendMessageEvents_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define _ISendMessageEvents_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define _ISendMessageEvents_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define _ISendMessageEvents_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define _ISendMessageEvents_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define _ISendMessageEvents_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define _ISendMessageEvents_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)

#endif /* COBJMACROS */


#endif 	/* C style interface */


#endif 	/* ___ISendMessageEvents_DISPINTERFACE_DEFINED__ */


EXTERN_C const CLSID CLSID_ChatServerObj;

#ifdef __cplusplus

class DECLSPEC_UUID("3284B60D-6893-11D2-87CE-006008CDD9AE")
ChatServerObj;
#endif
#endif /* __CHATSERVERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
