/*
 * File name:  btr_mgr.c
 *
 * Better banking server manager routines
 */
#include <stdio.h>
#include <string.h>
#include "banking.h"
#include "check_status.h"
#include "svr_support.h"

extern res_map_list_t        *res_map_list;    /* UUID/resource map     */
extern rpc_binding_vector_t  *binding_vector;  /* binding handle list   */
extern unsigned_char_t       server_entry_name[STRINGLEN];
extern unsigned_char_t       server_group_name[STRINGLEN];
extern unsigned_char_t       resource_group_name[STRINGLEN];
extern unsigned_char_t       host_name[STRINGLEN];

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
    unsigned_char_t  resource_entry_name[STRINGLEN];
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
     * Create resource entry name. 
     * Using:  <account-name>_savings
     */
    sprintf ((char *) resource_entry_name, "/.:/%s_savings", name);

    /*
     * Export the resource's object UUID to namespace resource entry.
     */
    rpc_ns_binding_export (
        rpc_c_ns_syntax_default,    /* Syntax of resource entry name. */
        resource_entry_name,        /* Namespace resource entry name. */
        NULL,                       /* Not exporting interface info.  */
        NULL,                       /* Not exporting binding info.    */
        &uuid_list,                 /* Exporting only an object UUID. */
        dce_status
        );

    CHECK_DCE_STATUS (*dce_status, 
       "Can't export resource.\nrpc_ns_binding_export failed:", ABORT);

    printf (">>> Exported UUID to resource entry %s:\n", 
        resource_entry_name);

    print_uuids (&uuid_list);

    /*
     * Add the server entry as a member of the resource entry.
     */
    rpc_ns_group_mbr_add (
        rpc_c_ns_syntax_default,    /* Syntax of resource entry name. */
        resource_entry_name,        /* Namespace resource entry name. */
        rpc_c_ns_syntax_default,    /* Syntax of server entry name.   */
        server_entry_name,          /* Namespace server entry name.   */
        dce_status
        );

    CHECK_DCE_STATUS (*dce_status, 
        "Can't add server to resource entry.\nrpc_ns_group_mbr_add failed:", 
        ABORT);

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
        dce_status
        );

     CHECK_DCE_STATUS (*dce_status, 
        "Can't add resource entry to resource group.\nrpc_ns_group_mbr_add failed:", 
        ABORT);

    printf (">>> Added %s to resource group: %s\n\n",
        resource_entry_name, resource_group_name);

    /*
     * Register the resource with the endpoint map
     */
    sprintf ((char *) annotation, "banking object: %s", filename);

    rpc_ep_register (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
        annotation, dce_status);

    CHECK_DCE_STATUS (*dce_status, "rpc_ep_register failed: ", ABORT);

    printf (">>> Registered UUID in endpoint map:\n");

    print_uuids (&uuid_list);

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
    char             resource_name[STRINGLEN];
    char             resource_entry_name[STRINGLEN];
    rpc_ns_handle_t  inquiry_context;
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
         * Remove ".dat" from the resource filename.
         */
        strcpy (resource_name, filename); 
        *(strchr(resource_name, '.')) = '\0';

        /*
         * Create resource entry name. 
         * Using:  <account-name>_savings
         */
        sprintf ((char *) resource_entry_name, "/.:/%s_savings", 
            resource_name);

        /*
         * This example assumes that only a single server manages each 
         * resource.  If the application supported multiply accessed 
         * resources - that is that a resource is available through 
         * multiple servers - then at this point, instead of deleting 
         * the resource entry, the server would do the following:
         * 
         * - call rpc_ns_group_mbr_remove to remove the server entry from the
         *   resource entry.
         * 
         * - call the routines beginning with rpc_ns_group_mbr_inq_ to see if 
         *   the resource entry contains any other servers as members. 
         * 
         * - if the resource entry has no more members, it means the object 
         *   is no longer offered by any server. In this case, the server 
         *   cleans up the namespace by calling:
         *   
         *   . rpc_ns_group_mbr_remove to remove the resource entry from the
         *     resource group 
         *   
         *   . rpc_ns_mgmt_entry_delete to remove the resource entry 
         *     from the namespace
         * 
         * - if the resource entry has at least one more member, it means the
         *   object is still offered by another server. In this case, the
         *   server leaves the resource entry alone.
         */

        /*
         * Remove the resource entry from the namespace.
         */
        rpc_ns_mgmt_entry_delete (
            rpc_c_ns_syntax_default,    /* Syntax of resource entry name. */
            resource_entry_name,        /* Namespace resource entry name. */
            dce_status
            );

        CHECK_DCE_STATUS (*dce_status, "rpc_ns_mgmt_entry_delete failed: ", 
            ABORT);

        printf (">>> Deleted resource entry %s\n\n", resource_entry_name);

        /*
         * Remove the resource entry from the resource group.
         */
        rpc_ns_group_mbr_remove (
            rpc_c_ns_syntax_default, /* Syntax of resource group name. */
            resource_group_name,     /* Namespace resource group name. */
            rpc_c_ns_syntax_default, /* Syntax of resource entry name. */
            resource_entry_name,     /* Namespace resource entry name. */
            dce_status
            );

        CHECK_DCE_STATUS (*dce_status, 
           "Can't remove resource entry from resource group. \
            \nrpc_ns_group_mbr_remove failed:", ABORT);

        printf (">>> Removed %s from resource group: %s\n\n",
            resource_entry_name, resource_group_name);

        /*
         * Create a UUID vector containing the resource's object UUID.
         */
        uuid_list.count = 1;
        uuid_list.uuid[0] = &resource_id;

        /*
         * Unregister the resource from the endpoint map
         */
        rpc_ep_unregister (banking_v1_0_s_ifspec, binding_vector, &uuid_list,
            dce_status);

        CHECK_DCE_STATUS (*dce_status, "rpc_ep_unregister failed: ", ABORT);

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
