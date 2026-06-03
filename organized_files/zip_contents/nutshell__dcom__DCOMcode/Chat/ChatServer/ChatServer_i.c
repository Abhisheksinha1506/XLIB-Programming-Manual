/* this file contains the actual definitions of */
/* the IIDs and CLSIDs */

/* link this file in with the server and any clients */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Oct 21 02:57:36 1998
 */
/* Compiler settings for D:\DCOM\VC6Code\Chat\ChatServer\ChatServer.idl:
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

const IID IID_IRegisterChatServer = {0x3284B5FE,0x6893,0x11D2,{0x87,0xCE,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID IID_ISendMessage = {0x3284B60C,0x6893,0x11D2,{0x87,0xCE,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID IID_IReceiveMessage = {0x3CA09BF1,0xA827,0x11d1,{0x87,0xA6,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID LIBID_CHATSERVERLib = {0x3284B600,0x6893,0x11D2,{0x87,0xCE,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const IID DIID__ISendMessageEvents = {0x3284B60E,0x6893,0x11D2,{0x87,0xCE,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


const CLSID CLSID_ChatServerObj = {0x3284B60D,0x6893,0x11D2,{0x87,0xCE,0x00,0x60,0x08,0xCD,0xD9,0xAE}};


#ifdef __cplusplus
}
#endif

