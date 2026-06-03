// Machine generated IDispatch wrapper class(es) created with ClassWizard

#include "stdafx.h"
#include "ocrserver.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// IOcrProcessorWrapper properties

/////////////////////////////////////////////////////////////////////////////
// IOcrProcessorWrapper operations

CString IOcrProcessorWrapper::OcrWholeImage(const VARIANT& binaryImageArray)
{
	CString result;
	static BYTE parms[] =
		VTS_VARIANT;
	InvokeHelper(0x1, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms,
		&binaryImageArray);
	return result;
}
