/* this file contains the actual definitions of */
/* the IIDs and CLSIDs */

/* link this file in with the server and any clients */


/* File created by MIDL compiler version 5.01.0164 */
/* at Sun Oct 25 21:47:49 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\OCRServer\OCRServer.idl:
    Oicf (OptLev=i2), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )
#ifdef __cplusplus
extern "C"{
#endif 


#ifndef __IID_DEFINED__
#define __IID_DEFINED__

typedef struct _IID
{
    unsigned long x;
    unsigned short s1;
    unsigned short s2;
    unsigned char  c[8];
} IID;

#endif // __IID_DEFINED__

#ifndef CLSID_DEFINED
#define CLSID_DEFINED
typedef IID CLSID;
#endif // CLSID_DEFINED

const IID IID_IOcrProcessor = {0x926AC9C3,0x6C4A,0x11D2,{0x87,0xD1,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID IID_ISpell = {0x00000002,0xAAAA,0x11D1,{0x87,0x53,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID IID_IDispSpell = {0x00000003,0xAAAA,0x11D1,{0x87,0x53,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID LIBID_OCRSERVERLib = {0x926AC9B7,0x6C4A,0x11D2,{0x87,0xD1,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const CLSID CLSID_OcrProcessor = {0x926AC9C4,0x6C4A,0x11D2,{0x87,0xD1,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


#ifdef __cplusplus
}
#endif

