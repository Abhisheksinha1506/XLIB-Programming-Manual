/*
 * File name:  ok_mgr.c
 *
 * Ok banking server manager routines
 */
#include <stdio.h>
#include "banking.h"
#include "check_status.h"
#include "svr_support.h"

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
    void             print_uuids();

    /*
     * Create a resource ID for the account.
     */
    uuid_create (&resource_id, dce_status);

    CHECK_DCE_STATUS (*dce_status, "uuid_create failed:", ABORT);

    /*
     * Create a filename from the account owner's name.
     */
    sprintf (filename, "%s.dat", name);

    /*
     * Create the account itself.
     */
    write_account (filename, &resource_id, name, &opening_balance, 
        bank_status);

    CHECK_BANK_STATUS (*bank_status, "write_account failed:", ABORT);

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
     * Create a UUID vector containing the new resource ID.
     */
    uuid_list.count = 1;
    uuid_list.uuid[0] = &resource_id;

    /*
     * Export only the UUID to the namespace server entry.
     */
    rpc_ns_binding_export (
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        NULL,                       /* Not exporting interface info.  */
        NULL,                       /* Not exporting binding info.    */
        &uuid_list,                 /* Exporting only object UUIDs.   */
        dce_status
        );

    CHECK_DCE_STATUS (*dce_status, 
        "Can't export resource.\nrpc_ns_binding_export failed:", ABORT);

    /*
     * Display the exported UUID.
     */
    printf (">>> Exported UUID to server entry %s:\n", server_entry_name);
    print_uuids (&uuid_list);

    /*
     * Register the resource with the endpoint map
     */
    sprintf ((char *) annotation, "banking object: %s", filename);

    rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
        annotation, dce_status);

    CHECK_DCE_STATUS (*dce_status, "rpc_ep_register failed: ", ABORT);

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
     * Get the object UUID from the binding handle.
     */
    rpc_binding_inq_object (binding_handle, &resource_id, dce_status);

    CHECK_DCE_STATUS (*dce_status, "rpc_binding_inq_object failed: ", ABORT);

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
         * Create a UUID vector containing the resource ID to unexport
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

        CHECK_DCE_STATUS (status, 
            "Can't unexport resource.\nrpc_ns_binding_unexport failed:", 
            ABORT);

        /*
         * Display the unexported UUIDs.
         */
        printf (">>> Unexported UUID from server entry %s:\n", 
            server_entry_name);

        print_uuids (&uuid_list);

        /*
         * Unregister the resource from the endpoint map
         */
        rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
            dce_status);

        CHECK_DCE_STATUS (*dce_status, "rpc_ep_unregister failed: ", ABORT);

        /*
         * Display the unregistered UUID.
         */
        printf (">>> Unregistered UUID from endpoint map:\n");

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
     * Get the object UUID from the binding handle.
     */
    rpc_binding_inq_object (binding_handle, &resource_id, dce_status);

    CHECK_DCE_STATUS (*dce_status, "rpc_binding_inq_object failed: ", 
        ABORT);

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
    CHECK_BANK_STATUS (temp_status, "write_account failed: ", ABORT);

    return;
}
