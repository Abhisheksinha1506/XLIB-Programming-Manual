/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Oct 21 02:57:15 1998
 */
/* Compiler settings for ChatServerBroker.idl:
    Os (OptLev=s), W1, Zp8, env=Win32, ms_ext, c_ext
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

#ifndef __ChatServerBroker_h__
#define __ChatServerBroker_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IDiscussions_FWD_DEFINED__
#define __IDiscussions_FWD_DEFINED__
typedef interface IDiscussions IDiscussions;
#endif 	/* __IDiscussions_FWD_DEFINED__ */


#ifndef __ISendMessage_FWD_DEFINED__
#define __ISendMessage_FWD_DEFINED__
typedef interface ISendMessage ISendMessage;
#endif 	/* __ISendMessage_FWD_DEFINED__ */


#ifndef __IReceiveMessage_FWD_DEFINED__
#define __IReceiveMessage_FWD_DEFINED__
typedef interface IReceiveMessage IReceiveMessage;
#endif 	/* __IReceiveMessage_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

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


/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
