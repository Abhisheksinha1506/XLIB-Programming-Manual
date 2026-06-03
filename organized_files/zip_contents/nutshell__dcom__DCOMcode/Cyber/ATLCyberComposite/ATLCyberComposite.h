/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Tue Oct 27 00:43:49 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Cyber\ATLCyberComposite\ATLCyberComposite.idl:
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

#ifndef __ATLCyberComposite_h__
#define __ATLCyberComposite_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IATLCyberGUI_FWD_DEFINED__
#define __IATLCyberGUI_FWD_DEFINED__
typedef interface IATLCyberGUI IATLCyberGUI;
#endif 	/* __IATLCyberGUI_FWD_DEFINED__ */


#ifndef __ATLCyberGUI_FWD_DEFINED__
#define __ATLCyberGUI_FWD_DEFINED__

#ifdef __cplusplus
typedef class ATLCyberGUI ATLCyberGUI;
#else
typedef struct ATLCyberGUI ATLCyberGUI;
#endif /* __cplusplus */

#endif 	/* __ATLCyberGUI_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __IATLCyberGUI_INTERFACE_DEFINED__
#define __IATLCyberGUI_INTERFACE_DEFINED__

/* interface IATLCyberGUI */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_IATLCyberGUI;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("34DEBD7E-6D5D-11D2-87D3-006008CDD9AE")
    IATLCyberGUI : public IDispatch
    {
    public:
    };
    
#else 	/* C style interface */

    typedef struct IATLCyberGUIVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IATLCyberGUI __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IATLCyberGUI __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IATLCyberGUI __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            IATLCyberGUI __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            IATLCyberGUI __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            IATLCyberGUI __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            IATLCyberGUI __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        END_INTERFACE
    } IATLCyberGUIVtbl;

    interface IATLCyberGUI
    {
        CONST_VTBL struct IATLCyberGUIVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IATLCyberGUI_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IATLCyberGUI_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IATLCyberGUI_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IATLCyberGUI_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IATLCyberGUI_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IATLCyberGUI_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IATLCyberGUI_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IATLCyberGUI_INTERFACE_DEFINED__ */



#ifndef __ATLCYBERCOMPOSITELib_LIBRARY_DEFINED__
#define __ATLCYBERCOMPOSITELib_LIBRARY_DEFINED__

/* library ATLCYBERCOMPOSITELib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_ATLCYBERCOMPOSITELib;

EXTERN_C const CLSID CLSID_ATLCyberGUI;

#ifdef __cplusplus

class DECLSPEC_UUID("34DEBD7F-6D5D-11D2-87D3-006008CDD9AE")
ATLCyberGUI;
#endif
#endif /* __ATLCYBERCOMPOSITELib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
