/*
**
**
** MODULE: server.c
**
**
** PROGRAM: Portable SEARCH Application (OpenVMS,DOS,NT,OSF/1,ULTRIX)
**
**
** ABSTRACT: SEARCH is a sample RPC application intended to illustrate
**           the basics of RPC interoperation between DCE platforms
**           and Microsoft platforms.  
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
#include "search.h"

#ifdef WIN32 
#include "dceport.h" 
#define MAIN_DECL _CRTAPI1
#define IFSPEC search_ServerIfHandle
#else
#define MAIN_DECL
#define IFSPEC search_v1_0_s_ifspec
#endif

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
    ** Register the server interface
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
    ** Find out what binding information is actually available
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
    ** Register with endpoint mapper
    */
    rpc_ep_register 
               ( 
                IFSPEC,
                bvec,
                NULL,
                (unsigned_char_t *)"SEARCH endpoint",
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


