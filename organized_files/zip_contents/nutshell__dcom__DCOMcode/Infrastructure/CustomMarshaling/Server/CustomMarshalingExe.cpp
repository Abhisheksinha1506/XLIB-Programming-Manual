//*******************************************************************
//*******************************************************************
//***  Demonstrating Custom Marshaling
//*******************************************************************
//*******************************************************************

//-------------------------------------------------------------------
// Required macros
//-------------------------------------------------------------------
#define UNICODE       // UNICODE
#define _WIN32_DCOM    // DCOM

//-------------------------------------------------------------------
// includes
//-------------------------------------------------------------------
#include <assert.h>
#include <stdio.h>
#include <windows.h>
#include <initguid.h>
#include "..\..\..\basics\OCREngine\IDL\ocr.h"

//-------------------------------------------------------------------
// class id of custom proxy
//-------------------------------------------------------------------
// {B4B03F60-DC88-11d1-873B-006008CDD9AE}
static const GUID CLSID_OcrEngineCustomProxy = 
{ 0xb4b03f60, 0xdc88, 0x11d1, { 0x87, 0x3b, 0x0, 0x60, 0x8, 0xcd, 0xd9, 0xae } };


//-------------------------------------------------------------------
// global event telling use wen to shutdown our application
//-------------------------------------------------------------------
HANDLE g_hExitEvent;

//-------------------------------------------------------------------
// Component Level Reference count for the lifetime managment of 
// the whole component.
// These specific implementations are used for out-of-process servers
// There are a pair of functions like these that are used for
// in-process servers.
//-------------------------------------------------------------------
inline ULONG ComponentAddRef()
{
   ULONG ul = CoAddRefServerProcess();
   wprintf(TEXT("ComponentAddRef(%ld)\n"), ul);
   return ul ;
}

inline ULONG ComponentRelease()
{
   ULONG ul = CoReleaseServerProcess();

   // wait 3 second to test for REGCLS_MULTIPLEUSE
   // Sleep(3000);

   wprintf(TEXT("ComponentRelease(%ld)\n"), ul);
   if (ul==0) {
      SetEvent(g_hExitEvent);
   }
   return ul ;
}


//*******************************************************************
//*******************************************************************
//***  UTILITY FUNCTIONS
//*******************************************************************
//*******************************************************************
void DisplayStatus(wchar_t *pwszMsg, HRESULT hr)
{

   if (hr == S_OK) {
      wprintf(TEXT("%s\n"), pwszMsg);
      return;
   }

   if (HRESULT_FACILITY(hr) == FACILITY_WINDOWS) {
      hr = HRESULT_CODE(hr);
   }

   wchar_t *pwszStatus;
   FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER |
      FORMAT_MESSAGE_FROM_SYSTEM,
      NULL,
      hr,
      MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
      (LPWSTR)&pwszStatus,
      0,
      NULL );

   wprintf(TEXT("%s: %s (ECode: %lx)\n"), pwszMsg, pwszStatus, hr);

   LocalFree(pwszStatus);
}

//-------------------------------------------------------------------
// Given a unicode string, get the number of bytes needed to host it
//-------------------------------------------------------------------
inline long ByteLen(wchar_t *pwsz) 
{
   return (sizeof(wchar_t)*(wcslen(pwsz)+1));
}

//-------------------------------------------------------------------
// Automatic registration; for out-of-process server support the
// -regserver option
//-------------------------------------------------------------------
void RegisterComponent()
{
   wchar_t wszKey[MAX_PATH];
   wchar_t wszValue[MAX_PATH];
   HKEY hKey = 0;

   // HKEY_CLASSES_ROOT\CLSID\{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}
   //  @="OcrEngine"
   wcscpy(wszKey, TEXT("CLSID\\{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}"));
   RegCreateKey(HKEY_CLASSES_ROOT, wszKey, &hKey);
   wcscpy(wszValue, TEXT("OcrEngine"));
   RegSetValueEx(hKey, 0, 0, REG_SZ, (BYTE*)wszValue, ByteLen(wszValue));

   //  "AppID"="{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"
   wcscpy(wszValue, TEXT("{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"));
   RegSetValueEx(hKey, TEXT("AppID"), 0, REG_SZ, 
              (BYTE*)wszValue, ByteLen(wszValue));
   RegCloseKey(hKey);

   // HKEY_CLASSES_ROOT\CLSID\{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}\LocalServer32
   //     @="...path...\ocrsvr.exe"
   wcscpy(wszKey, TEXT("CLSID\\{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}\\")
         TEXT("LocalServer32"));
   RegCreateKey(HKEY_CLASSES_ROOT, wszKey, &hKey);
   GetModuleFileName(0, wszValue, MAX_PATH);
   RegSetValueEx(hKey, 0, 0, REG_SZ, (BYTE*)wszValue, ByteLen(wszValue));
   RegCloseKey(hKey);

   // HKEY_CLASSES_ROOT\AppID\ocrsvr.exe
   //     "AppID"="{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"
   wcscpy(wszKey, TEXT("AppID\\ocrsvr.exe"));
   RegCreateKey(HKEY_CLASSES_ROOT, wszKey, &hKey);
   wcscpy(wszValue, TEXT("{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"));
   RegSetValueEx(hKey, TEXT("AppID"), 0, REG_SZ, 
              (BYTE*)wszValue, ByteLen(wszValue));
   RegCloseKey(hKey);

   // HKEY_CLASSES_ROOT\AppID\{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}
   //     @="OcrEngine"
   wcscpy(wszKey, TEXT("AppID\\{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"));
   RegCreateKey(HKEY_CLASSES_ROOT, wszKey, &hKey);
   wcscpy(wszValue, TEXT("OcrEngine"));
   RegSetValueEx(hKey, 0, 0, REG_SZ, 
              (BYTE*)wszValue, ByteLen(wszValue));
   RegCloseKey(hKey);
}

//-------------------------------------------------------------------
// Automatic unregistration; for out-of-process server support the
// -unregserver option
//-------------------------------------------------------------------
void UnregisterComponent()
{   
   long lRc = 0 ;
   lRc = RegDeleteKey(HKEY_CLASSES_ROOT, TEXT("CLSID\\") 
          TEXT("{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}\\") 
          TEXT("LocalServer32"));
   DisplayStatus(TEXT("Unregistered LocalServer32"), lRc);
   lRc = RegDeleteKey(HKEY_CLASSES_ROOT, TEXT("CLSID\\") 
          TEXT("{DF22A6B2-A58A-11d1-ABCC-00207810D5FE}"));
   DisplayStatus(TEXT("Unregistered CLSID"), lRc);
   lRc = RegDeleteKey(HKEY_CLASSES_ROOT, TEXT("AppID\\") 
          TEXT("{EF20ACA0-C12A-11d1-ABF6-00207810D5FE}"));
   DisplayStatus(TEXT("Unregistered AppID"), lRc);
   lRc = RegDeleteKey(HKEY_CLASSES_ROOT, TEXT("AppID\\ocrsvr.exe"));
   DisplayStatus(TEXT("Unregistered ocrsvr.exe"), lRc);
}
 
//*******************************************************************
//*******************************************************************
//***  Class CoOcrEngine - A component object that implements two
//***  interfaces:  IOcr and ISpell
//***  Simple implementation that doesn't support aggregation.
//***  This object cannot be aggregated by another object,
//***  Containment works with every component object!
//*******************************************************************
//*******************************************************************
class CoOcrEngine : public IOcr, public IMarshal {
public:
   // constructors/destructors
   CoOcrEngine() : m_lRefCount(0) { ComponentAddRef(); }
   ~CoOcrEngine() { ComponentRelease(); }

   // The factory will call this method to actually 
   // create this object
   static HRESULT CreateObject(LPUNKNOWN pUnkOuter, REFIID riid, 
                        void** ppv);
public: 
   // IUnknown Methods
   STDMETHODIMP QueryInterface(REFIID riid, void **ppv);
   STDMETHODIMP_(ULONG) AddRef(void)
   {
      //------debug messages
      // wchar_t wszMsg[MAX_PATH];
      // wsprintf(wszMsg, TEXT("CoOcrEngine::AddRef (%ld)"), m_lRefCount); 
      // DisplayStatus(wszMsg, S_OK);
      return InterlockedIncrement(&m_lRefCount);
   }
   STDMETHODIMP_(ULONG) Release(void)
   {
      //------debug messages
      // wchar_t wszMsg[MAX_PATH];
      // wsprintf(wszMsg, TEXT("CoOcrEngine::Release (%ld)"), m_lRefCount-1); 
      // DisplayStatus(wszMsg, S_OK);

      long lCount = InterlockedDecrement(&m_lRefCount);
      if (lCount == 0) {
         // DisplayStatus(TEXT("CoOcrEngine::Release - delete object"), S_OK);
         delete this; 
      } 
      return lCount; 
   }

   // IOcr Methods
   STDMETHODIMP OcrImage(long lImageSize, 
                    byte *pbImage,                    
                    wchar_t **pwszOcrText);
   STDMETHODIMP OcrZone(long lImageSize, 
                   byte *pbImage,
                   Zone zone,
                   wchar_t **pwszOcrText);

   // IMarshal Methods
   STDMETHODIMP GetUnmarshalClass(
      REFIID riid,         // IID to be marshaled
      void* pv,            // interface pointer to be marshaled
      DWORD dwDestContext,   // destination - how far away?
      void* pvDestContext,   // reserved
      DWORD dwFlags,        // reason for marshaling
      CLSID* pClsid         // CLSID of custom proxy
   );
   STDMETHODIMP GetMarshalSizeMax(
      REFIID riid,        // IID to be marshaled
      void *pv,          // interface pointer to be marshaled
      DWORD dwDestContext,  // destination - how far away?
      void * pvDestContext, // reserved 
      DWORD mshlflags,     // reason for marshaling
      ULONG * pSize       // returned upper-bound value
   );  
   STDMETHODIMP MarshalInterface(
      IStream *pStm,      // pointer to stream used for marshaling
      REFIID riid,        // IID to be marshaled
      void *pv,          // interface pointer to be marshaled
      DWORD dwDestContext,  // destination - how far away
      void *pvDestContext,  // reserved
      DWORD mshlflags      // reason for marshaling      
   );
   STDMETHODIMP UnmarshalInterface(
      IStream * pStm,  // pointer to the stream to be unmarshaled
      REFIID riid,    // IID to be unmarshaled
      void ** ppv     // returned interface pointer
   );
   STDMETHODIMP ReleaseMarshalData(
     IStream * pStm  // pointer to stream used for unmarshaling
   );
   STDMETHODIMP DisconnectObject(DWORD dwReserved);

private:
   LONG m_lRefCount;
};

//-------------------------------------------------------------------
// CoOcrEngine::CreateObject - static function to create an
// CoOcrEngine object
//-------------------------------------------------------------------
HRESULT CoOcrEngine::CreateObject(LPUNKNOWN pUnkOuter, 
                          REFIID riid, 
                          void** ppv)
{
   *ppv = NULL;

   // CoOcrEngine doesn't support aggregation
   if (pUnkOuter != NULL) { return CLASS_E_NOAGGREGATION; }

   CoOcrEngine * pEngine = new CoOcrEngine;
   if (pEngine == NULL) { return E_OUTOFMEMORY; }

   HRESULT hr = pEngine->QueryInterface(riid, ppv);
   if (FAILED(hr)) { delete pEngine; }

   return hr;
}

//-------------------------------------------------------------------
// CoOcrEngine::QueryInterface
//-------------------------------------------------------------------
STDMETHODIMP
CoOcrEngine::QueryInterface(REFIID riid, void** ppv)
{
   //DisplayStatus(TEXT("CoOcrEngine::QueryInterface"), S_OK);

   if (ppv==NULL) { return E_INVALIDARG; }

   wchar_t *pIID=0;
   StringFromIID(riid, &pIID);
   wprintf(TEXT("CoOcrEngine::QueryInterface[%s]\n"), pIID);
   CoTaskMemFree(pIID);

   if (riid==IID_IUnknown) {
      *ppv= static_cast<IOcr *>(this);
   } else if (riid==IID_IOcr) {
      *ppv= static_cast<IOcr *>(this);
   } else if (riid==IID_IMarshal) {
      *ppv= static_cast<IMarshal *>(this);
   } else {
      *ppv=NULL; return E_NOINTERFACE ;
   }

   reinterpret_cast<IUnknown *>(*ppv)->AddRef();

   return S_OK;
}

//-------------------------------------------------------------------
// IMarshal methods
//-------------------------------------------------------------------
STDMETHODIMP 
CoOcrEngine::GetUnmarshalClass(REFIID, void*, DWORD,
                        void*, DWORD, 
                        CLSID* pCustomProxyCLSID)
{
   wprintf(TEXT("CoOcrEngine::GetUnmarshalClass is Called\n"));
   *pCustomProxyCLSID = CLSID_OcrEngineCustomProxy;
   return S_OK;
}

/********************************************************************
 *******     EXAMPLE of delegating to standard marshaler
 ********************************************************************

STDMETHODIMP CoOcrEngine::GetUnmarshalClass(REFIID riidToBeMarshaled, 
   void* pIntToBeMarshaled, DWORD dwDestinationContext, void* pReserved, 
   DWORD dwMarshalFlags, CLSID* pCustomProxyCLSID)
{
   HRESULT hr=S_OK;
   if (dwDestinationContext==MSHCTX_LOCAL) {
     // Only support local destination context
     *pCustomProxyCLSID = CLSID_OcrEngineCustomProxy;
   } else {
     // Delegate to the standard marshaler
     IMarshal *pMarshal=NULL;
     hr = CoGetStandardMarshal(riidToBeMarshaled, 
         reinterpret_cast<IUnknown*>(pIntToBeMarshaled), 
         dwDestinationContext, pReserved, dwMarshalFlags, &pMarshal);
     if (SUCCEEDED(hr)) {
       hr = pMarshal->GetUnmarshalClass(riidToBeMarshaled, 
           pIntToBeMarshaled, dwDestinationContext, pReserved, 
           dwMarshalFlags, pCustomProxyCLSID);
       pMarshal->Release();
     }
   }
   return S_OK;
}

 ********************************************************************
 *******     EXAMPLE of delegating to standard marshaler
 ********************************************************************
********************************************************************/

char g_szLegacyOcrServer[] = "monster.dcom.com";

STDMETHODIMP
CoOcrEngine::GetMarshalSizeMax(REFIID, void*, DWORD, void*, 
                        DWORD, DWORD* pSize)
{
   wprintf(TEXT("CoOcrEngine::GetMarshalSizeMax is Called\n"));
   *pSize = strlen(g_szLegacyOcrServer)+1;
   return S_OK;
}

STDMETHODIMP
CoOcrEngine::MarshalInterface(IStream* pStream, REFIID, 
                       void*, DWORD, 
                       void*, DWORD)
{
   wprintf(TEXT("CoOcrEngine::MarshalInterface is Called\n"));
   return pStream->Write(g_szLegacyOcrServer, 
                    strlen(g_szLegacyOcrServer)+1, 0);
}

STDMETHODIMP
CoOcrEngine::ReleaseMarshalData(IStream*)
{
   wprintf(TEXT("CoOcrEngine::ReleaseMarshalData is Called\n"));
   return E_NOTIMPL;
}

STDMETHODIMP
CoOcrEngine::UnmarshalInterface(IStream*, REFIID, void**)
{
   wprintf(TEXT("CoOcrEngine::UnmarshalInterface is Called\n"));
   return E_NOTIMPL;
}

STDMETHODIMP
CoOcrEngine::DisconnectObject(DWORD dwReserved)
{
   wprintf(TEXT("CoOcrEngine::DisconnectObject is Called\n"));
   return E_NOTIMPL;
}

//-------------------------------------------------------------------
// CoOcrEngine::OcrImage
//-------------------------------------------------------------------
STDMETHODIMP 
CoOcrEngine::OcrImage(long lImageSize, byte *pbImage,wchar_t **pwszOcrText)
{   
   wprintf(TEXT("CoOcrEngine::OcrImage is Called\n"));

   return S_OK ;
}


//-------------------------------------------------------------------
// CoOcrEngine::OcrZone
//-------------------------------------------------------------------
STDMETHODIMP 
CoOcrEngine::OcrZone(long lImageSize, byte *pbImage, 
                Zone zone, wchar_t **pwszOcrText)
{
   wprintf(TEXT("CoOcrEngine::OcrZone is Called\n"));

   return S_OK ;
}


//*******************************************************************
//*******************************************************************
//***  Class Factory: manufacturing CoOcrEngine objects
//*******************************************************************
//*******************************************************************
class CoOcrEngineFactory : public IClassFactory 
{
public:
   // IUnknown Methods
   STDMETHODIMP QueryInterface (REFIID riid, void** ppv);
   STDMETHODIMP_(ULONG) AddRef(void)
   { return 1; }
   STDMETHODIMP_(ULONG) Release(void) 
   { return 1; }

   // IClassFactory Methods
   STDMETHODIMP CreateInstance(LPUNKNOWN pUnkOuter, 
                        REFIID riid, 
                        void **ppv)
   {
      // call CoOcrEngine's static function to create
      // a CoOcrEngine component object
      return CoOcrEngine::CreateObject(pUnkOuter, riid, ppv);
   }

   STDMETHODIMP LockServer(BOOL fLock)
   {
      if (fLock) {
         ComponentAddRef();
      } else {
         ComponentRelease();
      }
      return S_OK;      
   }   
};

//-------------------------------------------------------------------
//  Singleton factory instance that manufacture CoCorEngine
//  component objects
//-------------------------------------------------------------------
CoOcrEngineFactory g_OcrEngineClassFactory;

//-------------------------------------------------------------------
//  CoOcrEngineFactory::QueryInterface
//-------------------------------------------------------------------
STDMETHODIMP 
CoOcrEngineFactory::QueryInterface(REFIID riid, void** ppv)
{
   if (ppv==NULL) { return E_INVALIDARG; }

   wchar_t *pIID=0;
   StringFromIID(riid, &pIID);
   wprintf(TEXT("CoOcrEngineFactory::QueryInterface[%s]\n"), pIID);
   CoTaskMemFree(pIID);

   if (riid==IID_IUnknown) {
      *ppv= static_cast<IClassFactory *>(this);
   } else if (riid==IID_IClassFactory) {
      *ppv= static_cast<IClassFactory *>(this);
   } else {
      *ppv=NULL; return E_NOINTERFACE ;
   }

   reinterpret_cast<IUnknown *>(*ppv)->AddRef();

   return S_OK;
}

//*******************************************************************
//*******************************************************************
//***  Main Program
//*******************************************************************
//*******************************************************************
void main(int argc, char **argv)
{
   DisplayStatus(TEXT("Server: Started"), S_OK);

   g_hExitEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
   assert(g_hExitEvent);

   // registration if required
   if (argc > 1) {
      if (_stricmp(argv[1], "-RegServer")==0){
         RegisterComponent();
         DisplayStatus(TEXT("Registered..."), S_OK);
         return ;
      }
      if (_stricmp(argv[1], "-UnRegServer")==0){
         UnregisterComponent();
         DisplayStatus(TEXT("Unregistered..."), S_OK);
         return ;
      }
   }

   // Init COM
   HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
   assert(SUCCEEDED(hr));

   // Register OcrEngine Class Factory with COM
   DWORD dwRegister;
   hr = CoRegisterClassObject(CLSID_OcrEngine, 
                        &g_OcrEngineClassFactory,
                        CLSCTX_SERVER, 
                        REGCLS_MULTIPLEUSE, 
                        &dwRegister);
   assert(SUCCEEDED(hr));
   // we don't have to do this, but it's a good habit
   g_OcrEngineClassFactory.Release();  

   // sit and wait until CoOcrEngine object is used
   WaitForSingleObject(g_hExitEvent, INFINITE);

   // revoke the factory from public view
   CoRevokeClassObject(dwRegister);

   // uninitialize
   CoUninitialize();

   DisplayStatus(TEXT("Server shutting down in 5 seconds..."), S_OK);

   Sleep(5000);
}
