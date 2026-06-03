
/*
**
**
** MODULE: server.c
**
**
** PROGRAM: Portable PHNBK2 Application (OpenVMS,DOS,NT,OSF/1,ULTRIX)
**
**
** ABSTRACT: PHNBK2 is a sample RPC application intended to illustrate
**           the basics of RPC interoperation between DCE platforms
**           and Microsoft platforms.  PHNBK2 extends the capabilities
**           of PHNBK by using context handles, and the CDS nameservice.
**
**          
**
**
*/      
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef VMS
#include <malloc.h>
#endif
#ifdef WIN32
#include <process.h>
#define IFSPEC phnbk2_ServerIfHandle
#else 
#include <dce/rpcexc.h>
#define IFSPEC phnbk2_v1_0_s_ifspec
#endif

#include "phnbk2.h"

#ifdef WIN32 
#include "dceport.h" 
#define MAIN_DECL _CRTAPI1
#else
#define MAIN_DECL
#endif

#define SERVER_ENTRY_NAME  "/.:/phnbk2_srv_"
#define SERVER_ENTRY_NAME2 "/.:/subsys/DEC/examples/phnbk2_srv_"


int 
MAIN_DECL main
              (
               ac, 
               av
              )
int    ac;
char *av[];
{
    unsigned int                i;
    error_status_t              status;
    unsigned_char_t             *string_binding;
    rpc_binding_vector_p_t      bvec;


    /*
    **
    ** Specify TCP/IP as a protocol sequences
    */
    rpc_server_use_protseq 
               (
                (unsigned_char_t *)"ncacn_ip_tcp",
                5,
                &status    
               );

    if (status != error_status_ok)
        {
        printf("No available protocol sequences\n");
        exit(EXIT_FAILURE);
        }

    /*
    ** register the server interface
    */
    rpc_server_register_if 
               (
                IFSPEC,
                NULL,
                NULL,
                &status
               );

    if (status != error_status_ok) 
        {
        printf("Can't register interface \n");
        exit(EXIT_FAILURE);
        }

    /*
    ** find out what binding information is actually available
    */
    rpc_server_inq_bindings 
               (
                &bvec, 
                &status     
               );

    if (status != error_status_ok) 
        {
        printf("Can't inquire bindings \n");
        exit(EXIT_FAILURE);
        } 

    /*
    ** register endpoint with the name server
    */

    rpc_ns_binding_export 
               ( 
                rpc_c_ns_syntax_default,
                (unsigned_char_t *) SERVER_ENTRY_NAME,
                IFSPEC,
                bvec,
                NULL,
                &status
               );

    if (status != error_status_ok) 
        {
        printf("Can't register entry with name service\n");
        exit(EXIT_FAILURE);
        } 

    /*
    ** register with endpoint mapper
    */
    rpc_ep_register 
               ( 
                IFSPEC,
                bvec,
                NULL,
                (unsigned_char_t *)"phonebook endpoint",
                &status 
               );

    if (status != error_status_ok) 
        {
        printf("Can't register endpoint\n");
        exit(EXIT_FAILURE);
        } 

    /*
    ** Get the string bindings and print them
    */
    for (i = 0; i < bvec->count; i++)
        {   
        /*
        ** For each binding, convert it to a
        **    string representation
        */
        rpc_binding_to_string_binding
                   ( 
                    bvec->binding_h[i],
                    &string_binding,
                    &status
                   );

        if (status != error_status_ok) 
            {
            printf("Can't get string binding \n");
            exit(EXIT_FAILURE);
            }

        printf("%s\n", string_binding);
        }

    /*
    ** Server is all ready to start listening for client
    **    requests...
    */
    rpc_server_listen
               (
                (long)2, 
                &status
               );

    if (status != error_status_ok)
        printf("Error: rpc_server_listen() returned \n");

    return (EXIT_FAILURE);
}
#ifdef WIN32

/*************************************************************************/
/***                MIDL_user_allocate / MIDL_user_free                ***/
/*************************************************************************/

void * __RPC_API
MIDL_user_allocate
           (
            size
           )
size_t size;
{

    unsigned char * ptr;
    ptr = malloc( size );
    return ( (void *)ptr );
    
}

void __RPC_API
MIDL_user_free
           (
            object
           )
void * object;
{
    free (object);
}

#endif


