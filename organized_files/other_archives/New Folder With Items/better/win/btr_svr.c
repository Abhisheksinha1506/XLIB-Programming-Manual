/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/*
 * File name:  btr_svr_main.c
 *
 * Better banking server initialization.
 */
#include <stdio.h>
#include <string.h>
#include "bank.h"        /* Application specific, IDL generated */
#include "win.h"     	 /* Contains macros to check status     */ 
#include "svr_sup.h"     /* Defines obj uuid/res map data type  */
#include <dce/pcdce.h>
#include <dce/stubbase.h>/* Needed by PC-DCE for redefinition of malloc */

#define bank_c_max_map_size 50

res_map_list_t       *res_map_list;    /* Object UUID/resource map    */
rpc_binding_vector_t *binding_vector;  /* Binding handle list         */
unsigned_char_t  server_entry_name[STRINGLEN];
unsigned_char_t  server_group_name[STRINGLEN];
unsigned_char_t  resource_group_name[STRINGLEN];
unsigned_char_t  host_name[STRINGLEN];


/*  main ()
                           		 not used with windows port  *
				    * instead we enter this module   *
				    * by way of ServerListen() below */
int ServerListen(
	char *server_name
)
{
    uuid_vector_t    *uuid_list;        /* Object UUID list            */
    uuid_vector_t    resource_uuid;     /* Object UUID list            */
    unsigned_char_t  resource_entry_name[STRINGLEN];
    unsigned_char_t  annotation[STRINGLEN];
    char             resource_name[STRINGLEN];
    unsigned32       status;
    int              i;

    /*
     * Create the server entry name for export. 
     * Make it: <interface-name>_<host-name>.
     */
    gethostname (host_name, STRINGLEN);
    sprintf ((char *) server_entry_name, "/.:/banking_%s", host_name);

    /*
     * Create interface group name. 
     * Using:  <interface-name>_servers.
     */
    strcpy ((char *) server_group_name, "/.:/banking_servers");

    /*
     * Create resource group name. 
     * Using:  <interface-name>_resources
     */
    strcpy ((char *) resource_group_name, "/.:/banking_resources");

    /*
     * Register the interface with the RPC runtime library.
     * The two NULL arguments are the default manager type and manager EPV.
     */
    printf ("Register the interface...");
    rpc_server_register_if (banking_v1_0_s_ifspec, NULL, NULL, &status);

    ERROR_CHECK (status, "rpc_server_register_if failed:");
  
    /*
     * Use all available protocol sequences.
     */

/*
    rpc_server_use_all_protseqs (rpc_c_protseq_max_calls_default, &status);    
*/
    rpc_server_use_protseq ((unsigned_char_t *)"ncacn_ip_tcp", 
        rpc_c_protseq_max_calls_default, &status);

    ERROR_CHECK (status, "rpc_server_use_all_protseqs failed:");

    /*
     * Get the server's binding information.
     */
    rpc_server_inq_bindings (&binding_vector, &status);

    ERROR_CHECK (status, "rpc_server_inq_bindings failed:");

    /*
     * Export binding information to namespace server entry.
     */
    printf ("Export the bindings to the CDS...");
    rpc_ns_binding_export (
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        banking_v1_0_s_ifspec,      /* Exporting interface info.      */
        binding_vector,             /* Exporting binding info.        */
        NULL,                       /* Not exporting object UUIDs.    */
        &status
        );

    ERROR_CHECK (status, 
        "Can't export interface.\nrpc_ns_binding_export failed:");

    printf (">>> Exported interface to server entry: %s\n\n",
        server_entry_name);

    /*
     * Add the server entry to the interface's server group.
     */
    rpc_ns_group_mbr_add (
        rpc_c_ns_syntax_default,    /* Syntax of server group name.  */
        server_group_name,          /* Namespace server group name.  */
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.  */
        server_entry_name,          /* Namespace server entry name.  */
        &status
        );

    ERROR_CHECK (status, 
        "Can't add server to interface group.\nrpc_ns_group_mbr_add failed:");

    printf (">>> Added %s to server group: %s\n\n",
        server_entry_name, server_group_name);

    /* 
     * Register the binding information and dynamic endpoints in the endpoint 
     * map. No objects are registered here.
     */
    rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, NULL, 
        (unsigned_char_t *) "banking server", &status);

    ERROR_CHECK (status, "rpc_ep_register failed: ");

    printf (">>> Registered interface in endpoint map\n\n");

    /*
     * Allocate an object UUID/resource map for bank_c_max_map_size 
     * entries. 
     */
    res_map_list = (res_map_list_t *) malloc (sizeof(res_map_list_t) + 
        (bank_c_max_map_size - 1) * sizeof(res_map_element_t));

    /*
     * Get the list of server-managed resources, if any.
     */
    read_resources_map (".\banking.dat", res_map_list);

    /*
     * For each resource in the object UUID/resource map...
     */
    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * Place the object UUID for the current resource into a
         * UUID list that is one element long.
         */
        resource_uuid.count = 1;
        resource_uuid.uuid[0] = &res_map_list->map_element[i].resource_id;

        /*
         * Remove ".dat" from the resource filename.
         */
        strcpy (resource_name, res_map_list->map_element[i].resource_file); 
        *(strchr(resource_name, '.')) = '\0';

        /*
         * Create resource entry name. 
         * Using:  <account-name>_savings
         */
        sprintf ((char *) resource_entry_name, "/.:/%s_savings", 
            resource_name);

        /*
         * Export the resources object UUID to namespace resource entry.
         */
        rpc_ns_binding_export (
            rpc_c_ns_syntax_default,    /* Syntax of resource entry name  */
            resource_entry_name,        /* Namespace resource entry name. */
            NULL,                       /* Not exporting interface info.  */
            NULL,                       /* Not exporting binding info.    */
            &resource_uuid,             /* Exporting only an object UUID. */
            &status
            );

        ERROR_CHECK (status, 
            "Can't export resource.\nrpc_ns_binding_export failed:");

        /*
         * Display the exported uuids.
         */
        printf (">>> Exported uuid to resource entry %s:\n", 
            resource_entry_name);

        print_uuids (&resource_uuid);

        /*
         * Add the server entry as a member of the resource entry 
         * (which is a group).
         */
        rpc_ns_group_mbr_add (
            rpc_c_ns_syntax_default,    /* Syntax of resource entry name.  */
            resource_entry_name,        /* Namespace resource entry name.  */
            rpc_c_ns_syntax_default,    /* Syntax of server entry name.    */
            server_entry_name,          /* Namespace server entry name.    */
            &status
            );

        ERROR_CHECK (status, 
            "Can't add server to resrouce entry. \
            \nrpc_ns_group_mbr_add failed:");

        printf (">>> Added %s to resource entry: %s\n\n",
            server_entry_name, resource_entry_name);

        /*
         * Add the resource entry as a member of the resource group.
         */
        rpc_ns_group_mbr_add (
            rpc_c_ns_syntax_default,    /* Syntax of resource group name.  */
            resource_group_name,        /* Namespace resource group name.  */
            rpc_c_ns_syntax_default,    /* Syntax of resource entry name.  */
            resource_entry_name,        /* Namespace resource entry name.  */
            &status
            );

        ERROR_CHECK (status, 
            "Can't add resrouce entry to resource group. \
            \nrpc_ns_group_mbr_add failed:");

        printf (">>> Added %s to resource group: %s\n\n",
            resource_entry_name, resource_group_name);
    }

    /*
     * For each resource in the object UUID/resource map...
     */
    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * Create an annotation string (that is, a documentation string) 
         * using the interface name and the resource name.
         */
        sprintf ((char *) annotation, "banking object: %s",
            res_map_list->map_element[i].resource_file);

        /*
         * Place the object UUID for the current resource into a uuid 
         * list which is one element long.
         */
        resource_uuid.count = 1;
        resource_uuid.uuid[0] = &res_map_list->map_element[i].resource_id;

        /*
         * For this managed resource, add binding information and enpoints 
         * to the local endpoint map.
         */
        rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, 
            &resource_uuid, annotation, &status);

        ERROR_CHECK (status, "rpc_ep_register failed:");

        printf (">>> Registered uuid in endpoint map:\n");

        print_uuids (&resource_uuid);
     }

    /*
     * NOTE: Don't free bindings since we'll need them for ep-registering 
     *       each newly created account.
     */

    /*
     * Begin listening for one remote procedure call at a time
     */
    rpc_server_listen (1, &status);

    ERROR_CHECK (status, "rpc_server_listen failed:");

    BackgroundThread = FALSE;

    EndDialog(hwndBetterDlg,0);
    PostMessage (hwnd,WM_DESTROY,0,0);

    return 0;
}
