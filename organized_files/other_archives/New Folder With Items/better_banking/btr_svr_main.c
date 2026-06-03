/*
 * File name:  btr_svr_main.c
 *
 * Better banking server initialization.
 */
#include <stdio.h>
#include <string.h>
#include <dce/dce_cf.h>        /* DCE configuration file, DCE provided */
#include "banking.h"           /* Application specific, IDL generated  */
#include "check_status.h"      /* Contains macros to check status      */ 
#include "svr_support.h"       /* Defines obj UUID/res map data type   */

#define bank_c_max_map_size 50      /* Obj UUID/res map size          */

res_map_list_t       *res_map_list;    /* Object UUID/resource map    */
rpc_binding_vector_t *binding_vector;  /* Binding handle list         */
unsigned_char_t  server_entry_name[STRINGLEN];
unsigned_char_t  server_group_name[STRINGLEN];
unsigned_char_t  resource_group_name[STRINGLEN];
unsigned_char_t  *host_name;

main ()
{
    uuid_vector_t    *uuid_list;        /* Object UUID list            */
    uuid_vector_t    resource_uuid;     /* Object UUID list            */
    unsigned_char_t  resource_entry_name[STRINGLEN];
    unsigned_char_t  annotation[STRINGLEN];
    char             resource_name[STRINGLEN];
    unsigned32       status;
    int              i;
    boolean32        mgmt_auth_fn();    /* Management operations
                                         * authorization function      */
 
    /*
     * Create the server entry name for export. 
     * Make it: <interface-name>_<host-name>.
     */
    dce_cf_get_host_name (&host_name, (unsigned long *) &status);

    CHECK_DCE_STATUS (status, "dce_cf_get_host_name failed:", ABORT);

    /*
     * Since the returned hostname is relative to the cell root
     * (for ex: hosts/hdqrts), we need to extract the leaf name
     * (the host's name) from the returned pathname and use it
     * to create the server entry name.
     */
    sprintf ((char *) server_entry_name, "/.:/banking_%s",
             strrchr (host_name, '/')+1);

    /*
     * Deallocate the returned host name.
     */
    free (host_name);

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
    rpc_server_register_if (banking_v1_0_s_ifspec, NULL, NULL, &status);

    CHECK_DCE_STATUS (status, "rpc_server_register_if failed:", ABORT);
  
    /*
     * Use all available protocol sequences.
     */
    rpc_server_use_all_protseqs (rpc_c_protseq_max_calls_default, &status);    

    CHECK_DCE_STATUS (status, "rpc_server_use_all_protseqs failed:", ABORT);

    /*
     * Get the server's binding information.
     */
    rpc_server_inq_bindings (&binding_vector, &status);

    CHECK_DCE_STATUS (status, "rpc_server_inq_bindings failed:", ABORT);

    /*
     * Export binding information to namespace server entry.
     */
    rpc_ns_binding_export (
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        banking_v1_0_s_ifspec,      /* Exporting interface info.      */
        binding_vector,             /* Exporting binding info.        */
        NULL,                       /* Not exporting object UUIDs.    */
        &status
        );

    CHECK_DCE_STATUS (status, 
        "Can't export interface.\nrpc_ns_binding_export failed:", ABORT);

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

    CHECK_DCE_STATUS (status, 
        "Can't add server to interface group.\nrpc_ns_group_mbr_add failed:", 
        ABORT);

    printf (">>> Added %s to server group: %s\n\n",
        server_entry_name, server_group_name);

    /* 
     * Register the binding information and dynamic endpoints in the endpoint 
     * map. No objects are registered here.
     */
    rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, NULL, 
        (unsigned_char_t *) "banking server", &status);

    CHECK_DCE_STATUS (status, "rpc_ep_register failed: ", ABORT);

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
    read_resources_map ("banking.dat", res_map_list);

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
         * Export the resource's object UUID to namespace resource entry.
         */
        rpc_ns_binding_export (
            rpc_c_ns_syntax_default,    /* Syntax of resource entry name  */
            resource_entry_name,        /* Namespace resource entry name. */
            NULL,                       /* Not exporting interface info.  */
            NULL,                       /* Not exporting binding info.    */
            &resource_uuid,             /* Exporting only an object UUID. */
            &status
            );

        CHECK_DCE_STATUS (status, 
            "Can't export resource.\nrpc_ns_binding_export failed:", ABORT);

        /*
         * Display the exported UUIDs.
         */
        printf (">>> Exported UUID to resource entry %s:\n", 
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

        CHECK_DCE_STATUS (status, 
            "Can't add server to resource entry. \
            \nrpc_ns_group_mbr_add failed:", ABORT);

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

        CHECK_DCE_STATUS (status, 
            "Can't add resource entry to resource group. \
            \nrpc_ns_group_mbr_add failed:",  ABORT);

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
         * Place the object UUID for the current resource into a UUID 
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

        CHECK_DCE_STATUS (status, "rpc_ep_register failed:", ABORT);

        printf (">>> Registered UUID in endpoint map:\n");

        print_uuids (&resource_uuid);
     }

    /*
     * NOTE: Don't free bindings since we'll need them for ep-registering 
     *       each newly created account.
     */

    /*
     * Register a management authorization function to control client 
     * access to rpc-provided management routines. 
     */
    rpc_mgmt_set_authorization_fn (&mgmt_auth_fn, &status);

    CHECK_DCE_STATUS(status, "rpc_mgmt_set_authorization_fn failed:", ABORT);

    /*
     * Begin listening for one remote procedure call at a time
     */
    rpc_server_listen (1, &status);

    CHECK_DCE_STATUS (status, "rpc_server_listen failed:", ABORT);
}
