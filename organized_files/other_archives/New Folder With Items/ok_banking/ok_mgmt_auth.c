/*
 * File name:  ok_mgmt_auth.c
 *
 * OK banking server management authorization function
 */
#include <stdio.h>
#include "banking.h"
#include "check_status.h"
#include "svr_support.h"

extern res_map_list_t        *res_map_list;    /* UUID/resource map     */
extern rpc_binding_vector_t  *binding_vector;  /* binding handle list   */
extern unsigned_char_t       server_entry_name[STRINGLEN];
extern unsigned_char_t       server_group_name[STRINGLEN];

boolean32 mgmt_auth_fn (client_binding, requested_mgmt_operation, status)
rpc_binding_handle_t    client_binding;
unsigned32              requested_mgmt_operation;
unsigned32              *status;
{
    uuid_vector_t    *uuid_list = NULL;
    unsigned_char_t  *string_binding;
    void             print_uuids();

    /*
     * In a more rigorous application, at this point we would
     * perform an authentication check to see if the calling client
     * is who he says he is.
     * 
     * For this example, we trust all all clients.
     */

    switch (requested_mgmt_operation)
    {
        case rpc_c_mgmt_stop_server_listen:

            rpc_binding_to_string_binding (client_binding, &string_binding,
                status);

            CHECK_DCE_STATUS (*status, 
                "rpc_binding_to_string_binding failed:", ABORT);

            printf (
                ">>> Stop server listening request received from:\n\t%s\n\n",
                string_binding);

            rpc_string_free (&string_binding, status);

            CHECK_DCE_STATUS (*status, "rpc_string_free failed:", ABORT);

            /*
             * In a more rigorous application, at this point we would
             * perform an authorization check to see if the calling client
             * should be allowed to perform this operation.
             * 
             * For this example, all clients are allowed to shutdown the
             * server.
             */

            /*
             * Only if there are active accounts, do we need an object UUID 
             * vector for unexporting resources.
             */
            if (res_map_list->count > 0)
            {
                /*
                 * Create a list of resource object UUIDs from the 
                 * object UUID/resource map
                 */
                create_uuid_list (res_map_list, &uuid_list);
            }
 
            /*
             * Unexport both the interface and any object UUIDs from the 
             * namespace server entry.
             */
            rpc_ns_binding_unexport (
                rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
                server_entry_name,          /* Namespace server entry name.   */
                banking_v1_0_s_ifspec,      /* Unexport bindings for this i/f */
                uuid_list,                  /* Unexport object UUIDs          */
                status
                );

            CHECK_DCE_STATUS (*status, 
                "Can't unexport.\nrpc_ns_binding_unexport failed:", 
                ABORT);

            printf (">>> Unexported interface from server entry: %s\n\n", 
                server_entry_name);

            if (uuid_list != NULL)
            {
                /*
                 * Display the unexported/unregistered UUIDs.
                 */
                printf (">>> Unexported uuids from server entry %s:\n", 
                    server_entry_name);

                print_uuids (uuid_list);
            }

            /*
             * Remove the server entry from the interface's server group.
             */
            rpc_ns_group_mbr_remove (
                rpc_c_ns_syntax_default,    /* Syntax of group entry name.  */
                server_group_name,          /* Namespace group entry name.  */
                rpc_c_ns_syntax_default,    /* Syntax of server entry name. */
                server_entry_name,          /* Namespace server entry name. */
                status
                );

            CHECK_DCE_STATUS (*status, 
               "Can't remove server from interface group. \
               \nrpc_ns_group_mbr_remove failed:", ABORT);

            printf (">>> Removed %s from server group: %s\n\n",
                server_entry_name, server_group_name);

            if (uuid_list != NULL)
            {
                /* 
                 * Remove endpoints from local endpoint map for each object.
                 */
                rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, 
                    uuid_list, status);

                CHECK_DCE_STATUS (*status, "rpc_ep_unregister failed:", ABORT);

                printf (">>> Unregistered UUIDs from endpoint map:\n");

                print_uuids (uuid_list);

                /*
                 * Free the UUID list returned from create_uuid_list.
                 */
                free (uuid_list);
            }

            /* 
             * Remove endpoints from local endpoint map for the interface 
             * itself.
             */
            rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, NULL, 
                status);

            CHECK_DCE_STATUS (*status, "rpc_ep_unregister failed:", ABORT);

            printf (">>> Unregistered interface from endpoint map\n\n");

            /* 
             * Free server binding handles 
             */
            rpc_binding_vector_free (&binding_vector, status);  

            CHECK_DCE_STATUS (*status, "rpc_binding_vector_free failed:", 
                RESUME);

            return (true);

        case rpc_c_mgmt_is_server_listen:

            /*
             * Remember, these requests come from both the banking
             * client as well as the rpcd.
             */
            printf (">>> Request for is server listening received\n\n");

            *status = rpc_s_ok;
            return (true);

        default:
            printf (">>> Unauthorized mgmt op request received\n\n");

            *status = rpc_s_mgmt_op_disallowed;
            return (false);
    }
}
