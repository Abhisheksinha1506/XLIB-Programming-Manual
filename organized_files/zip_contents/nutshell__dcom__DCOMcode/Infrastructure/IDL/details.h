/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Sun Oct 25 19:57:57 1998
 */
/* Compiler settings for details.idl:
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

#ifndef __details_h__
#define __details_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IDetails_FWD_DEFINED__
#define __IDetails_FWD_DEFINED__
typedef interface IDetails IDetails;
#endif 	/* __IDetails_FWD_DEFINED__ */


#ifndef __IMemoryManagement_FWD_DEFINED__
#define __IMemoryManagement_FWD_DEFINED__
typedef interface IMemoryManagement IMemoryManagement;
#endif 	/* __IMemoryManagement_FWD_DEFINED__ */


/* header files for imported files */
#include "unknwn.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __IDetails_INTERFACE_DEFINED__
#define __IDetails_INTERFACE_DEFINED__

/* interface IDetails */
/* [uuid][object] */ 


EXTERN_C const IID IID_IDetails;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3CC346E2-D3CC-11d1-915C-006008052F2D")
    IDetails : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE VoidCall( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE LongCall( 
            /* [in] */ long lNumber) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ArrayCall( 
            /* [in] */ long lSize,
            /* [size_is][in] */ long __RPC_FAR *pArrayLong) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IDetailsVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IDetails __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IDetails __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IDetails __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *VoidCall )( 
            IDetails __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *LongCall )( 
            IDetails __RPC_FAR * This,
            /* [in] */ long lNumber);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *ArrayCall )( 
            IDetails __RPC_FAR * This,
            /* [in] */ long lSize,
            /* [size_is][in] */ long __RPC_FAR *pArrayLong);
        
        END_INTERFACE
    } IDetailsVtbl;

    interface IDetails
    {
        CONST_VTBL struct IDetailsVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IDetails_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IDetails_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IDetails_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IDetails_VoidCall(This)	\
    (This)->lpVtbl -> VoidCall(This)

#define IDetails_LongCall(This,lNumber)	\
    (This)->lpVtbl -> LongCall(This,lNumber)

#define IDetails_ArrayCall(This,lSize,pArrayLong)	\
    (This)->lpVtbl -> ArrayCall(This,lSize,pArrayLong)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE IDetails_VoidCall_Proxy( 
    IDetails __RPC_FAR * This);


void __RPC_STUB IDetails_VoidCall_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IDetails_LongCall_Proxy( 
    IDetails __RPC_FAR * This,
    /* [in] */ long lNumber);


void __RPC_STUB IDetails_LongCall_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IDetails_ArrayCall_Proxy( 
    IDetails __RPC_FAR * This,
    /* [in] */ long lSize,
    /* [size_is][in] */ long __RPC_FAR *pArrayLong);


void __RPC_STUB IDetails_ArrayCall_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IDetails_INTERFACE_DEFINED__ */


/* interface __MIDL_itf_details_0006 */
/* [local] */ 

struct  Zone
    {
    short m_sX;
    short m_sY;
    short m_sWidth;
    short m_sHeight;
    };
struct  Resolution
    {
    short m_sX;
    short m_sY;
    };
struct  BinaryData
    {
    long m_lSize;
    /* [size_is][full] */ byte __RPC_FAR *m_pBuffer;
    };


extern RPC_IF_HANDLE __MIDL_itf_details_0006_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_details_0006_v0_0_s_ifspec;

#ifndef __IMemoryManagement_INTERFACE_DEFINED__
#define __IMemoryManagement_INTERFACE_DEFINED__

/* interface IMemoryManagement */
/* [uuid][object] */ 


EXTERN_C const IID IID_IMemoryManagement;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("693C3050-D582-11d1-915D-006008052F2D")
    IMemoryManagement : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OcrZoneAndGetImageDimension( 
            /* [in] */ long lImageSize,
            /* [size_is][in] */ byte __RPC_FAR *pbImage,
            /* [out][in] */ struct Zone __RPC_FAR *pZoneInputDimensionOutput,
            /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *pwszOcrText) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Pixels2Inches( 
            /* [in] */ struct Resolution res,
            /* [in] */ long lArraySize,
            /* [size_is][out][in] */ struct Zone __RPC_FAR *pZone) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetAge( 
            /* [in] */ short age) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetAge( 
            /* [out] */ short __RPC_FAR *age) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ChangeAge( 
            /* [out][in] */ short __RPC_FAR *age) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetBinaryData( 
            /* [in] */ struct BinaryData Data) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetBinaryData( 
            /* [out] */ struct BinaryData __RPC_FAR *pData) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ChangeBinaryData( 
            /* [out][in] */ struct BinaryData __RPC_FAR *pData) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IMemoryManagementVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IMemoryManagement __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IMemoryManagement __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IMemoryManagement __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *OcrZoneAndGetImageDimension )( 
            IMemoryManagement __RPC_FAR * This,
            /* [in] */ long lImageSize,
            /* [size_is][in] */ byte __RPC_FAR *pbImage,
            /* [out][in] */ struct Zone __RPC_FAR *pZoneInputDimensionOutput,
            /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *pwszOcrText);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Pixels2Inches )( 
            IMemoryManagement __RPC_FAR * This,
            /* [in] */ struct Resolution res,
            /* [in] */ long lArraySize,
            /* [size_is][out][in] */ struct Zone __RPC_FAR *pZone);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SetAge )( 
            IMemoryManagement __RPC_FAR * This,
            /* [in] */ short age);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetAge )( 
            IMemoryManagement __RPC_FAR * This,
            /* [out] */ short __RPC_FAR *age);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *ChangeAge )( 
            IMemoryManagement __RPC_FAR * This,
            /* [out][in] */ short __RPC_FAR *age);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SetBinaryData )( 
            IMemoryManagement __RPC_FAR * This,
            /* [in] */ struct BinaryData Data);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetBinaryData )( 
            IMemoryManagement __RPC_FAR * This,
            /* [out] */ struct BinaryData __RPC_FAR *pData);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *ChangeBinaryData )( 
            IMemoryManagement __RPC_FAR * This,
            /* [out][in] */ struct BinaryData __RPC_FAR *pData);
        
        END_INTERFACE
    } IMemoryManagementVtbl;

    interface IMemoryManagement
    {
        CONST_VTBL struct IMemoryManagementVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IMemoryManagement_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IMemoryManagement_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IMemoryManagement_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IMemoryManagement_OcrZoneAndGetImageDimension(This,lImageSize,pbImage,pZoneInputDimensionOutput,pwszOcrText)	\
    (This)->lpVtbl -> OcrZoneAndGetImageDimension(This,lImageSize,pbImage,pZoneInputDimensionOutput,pwszOcrText)

#define IMemoryManagement_Pixels2Inches(This,res,lArraySize,pZone)	\
    (This)->lpVtbl -> Pixels2Inches(This,res,lArraySize,pZone)

#define IMemoryManagement_SetAge(This,age)	\
    (This)->lpVtbl -> SetAge(This,age)

#define IMemoryManagement_GetAge(This,age)	\
    (This)->lpVtbl -> GetAge(This,age)

#define IMemoryManagement_ChangeAge(This,age)	\
    (This)->lpVtbl -> ChangeAge(This,age)

#define IMemoryManagement_SetBinaryData(This,Data)	\
    (This)->lpVtbl -> SetBinaryData(This,Data)

#define IMemoryManagement_GetBinaryData(This,pData)	\
    (This)->lpVtbl -> GetBinaryData(This,pData)

#define IMemoryManagement_ChangeBinaryData(This,pData)	\
    (This)->lpVtbl -> ChangeBinaryData(This,pData)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE IMemoryManagement_OcrZoneAndGetImageDimension_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [in] */ long lImageSize,
    /* [size_is][in] */ byte __RPC_FAR *pbImage,
    /* [out][in] */ struct Zone __RPC_FAR *pZoneInputDimensionOutput,
    /* [string][out] */ wchar_t __RPC_FAR *__RPC_FAR *pwszOcrText);


void __RPC_STUB IMemoryManagement_OcrZoneAndGetImageDimension_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_Pixels2Inches_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [in] */ struct Resolution res,
    /* [in] */ long lArraySize,
    /* [size_is][out][in] */ struct Zone __RPC_FAR *pZone);


void __RPC_STUB IMemoryManagement_Pixels2Inches_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_SetAge_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [in] */ short age);


void __RPC_STUB IMemoryManagement_SetAge_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_GetAge_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [out] */ short __RPC_FAR *age);


void __RPC_STUB IMemoryManagement_GetAge_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_ChangeAge_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [out][in] */ short __RPC_FAR *age);


void __RPC_STUB IMemoryManagement_ChangeAge_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_SetBinaryData_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [in] */ struct BinaryData Data);


void __RPC_STUB IMemoryManagement_SetBinaryData_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_GetBinaryData_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [out] */ struct BinaryData __RPC_FAR *pData);


void __RPC_STUB IMemoryManagement_GetBinaryData_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IMemoryManagement_ChangeBinaryData_Proxy( 
    IMemoryManagement __RPC_FAR * This,
    /* [out][in] */ struct BinaryData __RPC_FAR *pData);


void __RPC_STUB IMemoryManagement_ChangeBinaryData_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IMemoryManagement_INTERFACE_DEFINED__ */


/* interface __MIDL_itf_details_0007 */
/* [local] */ 

DEFINE_GUID(CLSID_Details, 0x3cc346e1, 0xd3cc, 0x11d1, 0x91, 0x5c, 0x0, 0x60, 0x8, 0x5, 0x2f, 0x2d);
DEFINE_GUID(IID_IDetails,0x3cc346e2, 0xd3cc, 0x11d1, 0x91, 0x5c, 0x0, 0x60, 0x8, 0x5, 0x2f, 0x2d);
DEFINE_GUID(IID_IMemoryManagement,0x693c3050, 0xd582, 0x11d1, 0x91, 0x5d, 0x0, 0x60, 0x8, 0x5, 0x2f, 0x2d);


extern RPC_IF_HANDLE __MIDL_itf_details_0007_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_details_0007_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
