/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Oct 21 02:56:48 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Chat\ChatBroker\ChatBroker.idl:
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

#ifndef __ChatBroker_h__
#define __ChatBroker_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IRegisterChatServer_FWD_DEFINED__
#define __IRegisterChatServer_FWD_DEFINED__
typedef interface IRegisterChatServer IRegisterChatServer;
#endif 	/* __IRegisterChatServer_FWD_DEFINED__ */


#ifndef __IDiscussions_FWD_DEFINED__
#define __IDiscussions_FWD_DEFINED__
typedef interface IDiscussions IDiscussions;
#endif 	/* __IDiscussions_FWD_DEFINED__ */


#ifndef __ChatBrokerObj_FWD_DEFINED__
#define __ChatBrokerObj_FWD_DEFINED__

#ifdef __cplusplus
typedef class ChatBrokerObj ChatBrokerObj;
#else
typedef struct ChatBrokerObj ChatBrokerObj;
#endif /* __cplusplus */

#endif 	/* __ChatBrokerObj_FWD_DEFINED__ */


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


#ifndef __IDiscussions_INTERFACE_DEFINED__
#define __IDiscussions_INTERFACE_DEFINED__

/* interface IDiscussions */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_IDiscussions;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("573F3BE4-A81A-11d1-87A6-006008CDD9AE")
    IDiscussions : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE GetDiscussionList( 
            /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *ppwszDiscussionList) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetChatServer( 
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion,
            /* [out] */ IUnknown __RPC_FAR *__RPC_FAR *ppUnk) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IDiscussionsVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IDiscussions __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IDiscussions __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IDiscussions __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetDiscussionList )( 
            IDiscussions __RPC_FAR * This,
            /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *ppwszDiscussionList);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetChatServer )( 
            IDiscussions __RPC_FAR * This,
            /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion,
            /* [out] */ IUnknown __RPC_FAR *__RPC_FAR *ppUnk);
        
        END_INTERFACE
    } IDiscussionsVtbl;

    interface IDiscussions
    {
        CONST_VTBL struct IDiscussionsVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IDiscussions_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IDiscussions_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IDiscussions_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IDiscussions_GetDiscussionList(This,ppwszDiscussionList)	\
    (This)->lpVtbl -> GetDiscussionList(This,ppwszDiscussionList)

#define IDiscussions_GetChatServer(This,pwszDiscussion,ppUnk)	\
    (This)->lpVtbl -> GetChatServer(This,pwszDiscussion,ppUnk)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE IDiscussions_GetDiscussionList_Proxy( 
    IDiscussions __RPC_FAR * This,
    /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *ppwszDiscussionList);


void __RPC_STUB IDiscussions_GetDiscussionList_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IDiscussions_GetChatServer_Proxy( 
    IDiscussions __RPC_FAR * This,
    /* [string][in] */ wchar_t __RPC_FAR *pwszDiscussion,
    /* [out] */ IUnknown __RPC_FAR *__RPC_FAR *ppUnk);


void __RPC_STUB IDiscussions_GetChatServer_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IDiscussions_INTERFACE_DEFINED__ */



#ifndef __CHATBROKERLib_LIBRARY_DEFINED__
#define __CHATBROKERLib_LIBRARY_DEFINED__

/* library CHATBROKERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_CHATBROKERLib;

EXTERN_C const CLSID CLSID_ChatBrokerObj;

#ifdef __cplusplus

class DECLSPEC_UUID("3284B5FF-6893-11D2-87CE-006008CDD9AE")
ChatBrokerObj;
#endif
#endif /* __CHATBROKERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
