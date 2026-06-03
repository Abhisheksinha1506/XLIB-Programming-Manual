// Machine generated IDispatch wrapper class(es) created with ClassWizard
/////////////////////////////////////////////////////////////////////////////
// IOcrProcessorWrapper wrapper class

class IOcrProcessorWrapper : public COleDispatchDriver
{
public:
	IOcrProcessorWrapper() {}		// Calls COleDispatchDriver default constructor
	IOcrProcessorWrapper(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	IOcrProcessorWrapper(const IOcrProcessorWrapper& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

// Attributes
public:

// Operations
public:
	CString OcrWholeImage(const VARIANT& binaryImageArray);
};
