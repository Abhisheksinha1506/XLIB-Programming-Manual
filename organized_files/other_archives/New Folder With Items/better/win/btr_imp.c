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
 * File name:  btr_import.c
 *
 * Better banking client import routines.
 */

#include <stdio.h>
#include <stdlib.h>
#include <dce/rpc.h>
#include "chk_stat.h"
#define STRINGLEN 50

extern unsigned_char_t  server_group_name[STRINGLEN];

void import_interface (if_name, if_spec, binding_h, status)
unsigned_char_t       *if_name;
rpc_if_handle_t       if_spec;
rpc_binding_handle_t  *binding_h;
unsigned32            *status;
{
    rpc_ns_handle_t   import_context;
    unsigned_char_t   *string_binding;
    unsigned32        temp_status;

    /*
     * Import binding information from the namespace server group.
     */
    rpc_ns_binding_import_begin (
        rpc_c_ns_syntax_default,    /* Syntax for server group name.  */
        server_group_name,          /* Namespace server entry name.   */
        if_spec,                    /* Interface to import            */
        NULL,                       /* Not importing an object UUID.  */
        &import_context,            /* Import context.                */
        status
        );

    CHECK_DCE_STATUS (*status, 
        "Can't import by interface\nrpc_ns_binding_import_begin failed", ABORT);

    do
    {
        /*
         * Get a server binding handle.
         */
        rpc_ns_binding_import_next (import_context, binding_h, status);

        if (*status == rpc_s_ok)
        {
            /*
             * Get an endpoint for the binding.
             */
            rpc_ep_resolve_binding (*binding_h, if_spec, status);

            CHECK_DCE_STATUS (*status, "rpc_ep_resolve_binding failed:", ABORT);

            /*
             * Verify the server is available.
             */
            if (rpc_mgmt_is_server_listening (*binding_h, &temp_status))
            {
                break;
            }
            else
            {
                CHECK_DCE_STATUS (temp_status, 
                    "Server not listening\nrpc_mgmt_is_server_listening failed:",
                    RESUME);

                rpc_binding_to_string_binding (*binding_h, &string_binding,
                    &temp_status);

                CHECK_DCE_STATUS (temp_status, 
                    "rpc_binding_to_string_binding failed:", ABORT);

                fprintf (stderr, "Failed binding: %s\n", string_binding);

                rpc_string_free (&string_binding, &temp_status);
                CHECK_DCE_STATUS (temp_status, "rpc_string_free failed:", 
                    ABORT);
            }
        }
        else
        {
            if (*status != rpc_s_no_more_bindings)
            {
                CHECK_DCE_STATUS (*status, 
                    "Can't import by interface\nrpc_ns_binding_import_next failed:", 
                    RESUME);
            }
        }
    } while (*status == rpc_s_ok);

    /*
     * If we have a binding...
     */
    if (*status == rpc_s_ok)
    {
        /*
         * Make sure the returned binding doesn't reference an existing account.
         */
        rpc_binding_set_object (*binding_h, NULL, status);    
        CHECK_DCE_STATUS (*status, "rpc_binding_set_object failed:", ABORT);
    }

    return;
}

void import_resource (if_spec, account_name, binding_h, status)
rpc_if_handle_t       if_spec;
unsigned_char_t       *account_name;
rpc_binding_handle_t  *binding_h;
unsigned32            *status;
{
    rpc_ns_handle_t   import_context;
    rpc_ns_handle_t   obj_inq_context;
    unsigned_char_t   resource_entry_name[STRINGLEN];
    uuid_t            account_id;
    unsigned_char_t   *string_binding;
    unsigned32        temp_status;

    /*
     * Create resource entry name for import. 
     * Using:  <account-name>_savings
     */
    sprintf ((char *) resource_entry_name, "/.:/%s_savings", account_name);

    /*
     * Import binding information from the namespace resource entry.
     */
    rpc_ns_binding_import_begin (
        rpc_c_ns_syntax_default,    /* Syntax for resource entry name.  */
        resource_entry_name,        /* Namespace resource entry name.   */
        if_spec,                    /* Interface to import              */
        NULL,                       /* Importing without object UUID.   */
        &import_context,            /* Import context.                  */
        status
        );

    CHECK_DCE_STATUS (*status, 
        "Can't import by resource\nrpc_ns_binding_import_begin failed:", ABORT);

    do
    {
        /*
         * Get a server binding handle.
         */
        rpc_ns_binding_import_next (import_context, binding_h, status);

        if (*status == rpc_s_ok)
        {
            /*
             * Get the current resource's object UUID from the resource 
             * entry (a group) and place it into the current 
             * binding handle.
             */
            rpc_ns_entry_object_inq_begin (
                rpc_c_ns_syntax_default, /* Syntax for resource entry name */
                resource_entry_name,     /* Namespace resource entry name. */
                &obj_inq_context,        /* Inquiry context handle.        */
                status
                );

            CHECK_DCE_STATUS (*status, "rpc_ns_entry_object_inq_begin failed:", 
                ABORT);

            /*
             * Get the object uuid.
             */
            rpc_ns_entry_object_inq_next (obj_inq_context, &account_id,
                status);

            CHECK_DCE_STATUS (*status, "rpc_ns_entry_object_inq_next failed:", 
                ABORT);

            /*
             * End the search.
             */
            rpc_ns_entry_object_inq_done (&obj_inq_context, status);

            CHECK_DCE_STATUS (*status, "rpc_ns_entry_object_inq_done failed:",
                ABORT);

            /*
             * Place the UUID into the binding handle.
             */
            rpc_binding_set_object (*binding_h, &account_id, status);

            CHECK_DCE_STATUS (*status, "rpc_binding_set_object failed:", ABORT);

            /*
             * Verify the server is available.
             */
            if (rpc_mgmt_is_server_listening (*binding_h, &temp_status))
            {
                break;
            }
            else
            {
                CHECK_DCE_STATUS (temp_status, 
                    "Server not listening\nrpc_mgmt_is_server_listening failed:",
                    RESUME);

                rpc_binding_to_string_binding (*binding_h, &string_binding,
                    &temp_status);

                CHECK_DCE_STATUS (temp_status, 
                    "rpc_binding_to_string_binding failed:", ABORT);

                fprintf (stderr, "Failed binding: %s\n", string_binding);

                rpc_string_free (&string_binding, &temp_status);
                CHECK_DCE_STATUS (temp_status, "rpc_string_free failed:", 
                    ABORT);
            }
        }
        else
        {
            if (*status != rpc_s_no_more_bindings)
            {
                CHECK_DCE_STATUS (*status, 
                    "Can't import by resource\nrpc_ns_binding_import_next failed:", 
                    RESUME);
            }
        }
    } while (*status == rpc_s_ok);

    return;
}


