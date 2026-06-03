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
 * File name:  ok_mgr.c
 *
 * Ok banking server manager routines
 */
#include <stdio.h>
#include "bank.h"
#include "win.h"		/* contain ERROR_CHECK macro    */
#include "svr_sup.h"

extern res_map_list_t       *res_map_list;    
extern rpc_binding_vector_t *binding_vector;  
extern unsigned_char_t       server_entry_name[STRINGLEN];
extern unsigned_char_t       server_group_name[STRINGLEN];

uuid_t create_account (
    rpc_binding_handle_t  binding_handle,
    account_name          name,
    unsigned32            opening_balance,
    unsigned32            *bank_status,
    unsigned32            *dce_status
    )
{
    uuid_vector_t    uuid_list;
    uuid_t           resource_id;
    char             filename[STRINGLEN];
    unsigned_char_t  annotation[STRINGLEN];
    unsigned32       status;
    void             print_uuids();

    /*
     * Create a resource ID for the account.
     */
    uuid_create (&resource_id, dce_status);

    ERROR_CHECK (*dce_status, "uuid_create failed:");

    /*
     * Create a filename from the account owner's name.
     */
    sprintf (filename, "%s.dat", name);

    /*
     * Create the account itself.
     */
    write_account (filename, &resource_id, name, &opening_balance, 
        bank_status);

    ERROR_CHECK (*bank_status, "write_account failed:");

    /*
     * Add an entry for the account to the resource map
     */
    add_to_resource_map (res_map_list, resource_id, filename);

    /*
     * Write the resource map to disk. If we stop running, we'll know
     * about the new account when we restart.
     */
    write_resources_map ("banking.dat" , res_map_list);

    /*
     * Create a uuid vector containing the new resource id.
     */
    uuid_list.count = 1;
    uuid_list.uuid[0] = &resource_id;

    /*
     * Export only the uuid to the namespace server entry.
     */
    rpc_ns_binding_export (
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        NULL,                       /* Not exporting interface info.  */
        NULL,                       /* Not exporting binding info.    */
        &uuid_list,                 /* Exporting only object UUIDs.   */
        &status
        );

    ERROR_CHECK (status, 
        "Can't export resource.\nrpc_ns_binding_export failed:");

    /*
     * Display the exported uuid.
     */
    printf (">>> Exported uuid to server entry %s:\n", server_entry_name);
    print_uuids (&uuid_list);

    /*
     * Register the resource with the endpoint map
     */
    sprintf ((char *) annotation, "banking object: %s", filename);

    rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
        annotation, dce_status);

    ERROR_CHECK (*dce_status, "rpc_ep_register failed: ");

    *bank_status = bank_s_ok;

    return (resource_id);
}

void delete_account (
    rpc_binding_handle_t  binding_handle,
    unsigned32            *bank_status,
    unsigned32            *dce_status
    )
{
    uuid_t           resource_id;
    uuid_vector_t    uuid_list;
    char             filename[STRINGLEN];
    unsigned32       status;
    void             print_uuids();

    /*
     * Get the object uuid from the binding handle.
     */
    rpc_binding_inq_object (binding_handle, &resource_id, dce_status);
    ERROR_CHECK (*dce_status, "rpc_binding_inq_object failed: ");

    /* 
     * See if we can find this resource.
     */
    resource_to_filename (res_map_list, &resource_id, &filename, bank_status);

    /*
     * If we found the account...
     */
    if (*bank_status == bank_s_ok)
    {
        remove (filename);

        remove_from_resource_map (res_map_list, &resource_id);

        /*
         * Write the resource map to disk. If we stop running, won't think
         * we know about the deleted account when we restart.
         */
        write_resources_map ("banking.dat" , res_map_list);

        /*
         * Create a uuid vector containing the resource id to unexport
         */
        uuid_list.count = 1;
        uuid_list.uuid[0] = &resource_id;

        /*
         * Unexport only the uuid_list to namespace entry entry_name.
         */
        rpc_ns_binding_unexport (
            rpc_c_ns_syntax_default,    /* Syntax of server entry name.     */
            server_entry_name,          /* Namespace server entry name.     */
            NULL,                       /* Not unexporting bindings.        */
            &uuid_list,                 /* Unexporting only an object UUID. */
            &status
            );

        ERROR_CHECK (status, 
            "Can't unexport resource.\nrpc_ns_binding_unexport failed:");

        /*
         * Display the unexported uuids.
         */
        printf (">>> Unexported uuid from server entry %s:\n", 
            server_entry_name);

        print_uuids (&uuid_list);

        /*
         * Unregister the resource from the endpoint map
         */
        rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
            dce_status);

        ERROR_CHECK (*dce_status, "rpc_ep_unregister failed: ");

        /*
         * Display the unregistered uuid.
         */
        printf (">>> Unregistered uuid from endpoint map:\n");

        print_uuids (&uuid_list);

        *bank_status = bank_s_ok;
    }
    return;
}

void transaction (
    rpc_binding_handle_t  binding_handle,
    trans_type            trans_code,
    unsigned32            amount,
    unsigned32            *balance,
    unsigned32            *bank_status,
    unsigned32            *dce_status
    )
{
    char             filename[STRINGLEN];
    char             name[STRINGLEN];
    uuid_t           resource_id;
    unsigned32       temp_status;

    /*
     * Get the object uuid from the binding handle.
     */
    rpc_binding_inq_object (binding_handle, &resource_id, dce_status);

    ERROR_CHECK (*dce_status, "rpc_binding_inq_object failed: ");

    /*
     * Read the savings account info.
     */
    read_account (&resource_id, filename, &name, balance, bank_status);

    if (*bank_status != bank_s_ok)
    {
        return;
    }

    switch (trans_code)
    {
        case DEPOSIT:

            *balance = *balance + amount;
            *bank_status = bank_s_ok;

            break;

        case WITHDRAWAL:

            if (amount <= *balance)
            {
                *balance = *balance - amount;
                *bank_status = bank_s_ok;
            }
            else
            {
                *bank_status = bank_s_insuf_funds;
            }

            break;

        case BALANCE:

            *bank_status = bank_s_ok;

            break;
    }

    write_account (filename, &resource_id, name, balance, &temp_status);
    ERROR_CHECK (temp_status, "write_account failed: ");

    return;
}

void shutdown (
    rpc_binding_handle_t  binding_handle,
    unsigned32            *bank_status,
    unsigned32            *dce_status
    )
{
    uuid_vector_t    *uuid_list;
    unsigned32       status;
    void             print_uuids();

    /*
     * Only if there are active accounts, should we unexport resources.
     */
    if (res_map_list->count > 0)
    {
        /*
         * Create a list of resource object UUIDs from the resource/UUID map
         */
        create_uuid_list (res_map_list, &uuid_list);

        /*
         * Unexport only object UUIDs from the namespace server entry.
         */
        rpc_ns_binding_unexport (
            rpc_c_ns_syntax_default,    /* Syntax of server entry name.     */
            server_entry_name,          /* Namespace server entry name.     */
            NULL,                       /* Not unexporting bindings.        */
            uuid_list,                  /* Unexporting only an object UUID. */
            &status
            );

        ERROR_CHECK (status, 
            "Can't unexport resources.\nrpc_ns_binding_unexport failed:");

    /*
     * Display the unexported/unregistered uuids.
     */
    printf (">>> Unexported uuids from server entry %s:\n", server_entry_name);

    print_uuids (uuid_list);
    }
 
    /*
     * Unexport the interface from the namespace server entry.
     */
    rpc_ns_binding_unexport (
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        banking_v1_0_s_ifspec,      /* Unexport bindings for this if  */
        NULL,                       /* Not unexporting objects.       */
        &status
        );

    ERROR_CHECK (status, 
        "Can't unexport interface.\nrpc_ns_binding_unexport failed:");

    printf (">>> Unexported interface from server entry: %s\n\n", 
        server_entry_name);

    /*
     * Remove the server entry from the interface's server group.
     */
    rpc_ns_group_mbr_remove (
        rpc_c_ns_syntax_default,    /* Syntax of group entry name.  */
        server_group_name,          /* Namespace group entry name.  */
        rpc_c_ns_syntax_default,    /* Syntax of server entry name. */
        server_entry_name,          /* Namespace server entry name. */
        &status
        );

    ERROR_CHECK (status, 
       "Can't remove server from interface group. \
       \nrpc_ns_group_mbr_remove failed:");

    printf (">>> Removed %s from server group: %s\n\n",
        server_entry_name, server_group_name);

    /* 
     * Remove endpoints from local endpoint map for each object.
     */
    rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, uuid_list,
        &status);

    ERROR_CHECK (status, "rpc_ep_unregister failed:");

    printf (">>> Unregistered uuids from endpoint map:\n");

    print_uuids (uuid_list);

    /* 
     * Remove endpoints from local endpoint map for the interface itself.
     */
    rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, NULL, &status);

    ERROR_CHECK (status, "rpc_ep_unregister failed:");

    printf (">>> Unregistered interface from endpoint map\n\n");

    /*
     * Free the UUID list returned from create_uuid_list.
     */
    free (uuid_list);

    /* 
     * Free server binding handles 
     */
    rpc_binding_vector_free (&binding_vector, &status);  

    ERROR_CHECK (status, "rpc_binding_vector_free failed:");

    /*
     * Stop the server from listening for new calls.
     */
    rpc_mgmt_stop_server_listening (NULL, &status);

    ERROR_CHECK (status, "Shutdown stop listenting:");

    *bank_status = bank_s_ok;

    return;
} 
