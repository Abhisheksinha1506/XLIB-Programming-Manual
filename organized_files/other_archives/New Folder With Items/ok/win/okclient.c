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
 * File name:  ok_client.c
 *
 * Ok banking client 
 */
#include <stdio.h>
#include "bank.h"
#include "chk_stat.h"

#include <dce/pcdce.h>

#define STRINGLEN       80
#define UUID_STRING_LEN 37

unsigned_char_t  server_group_name[STRINGLEN];

main()
{
    int                   selection;
    rpc_binding_handle_t  binding_h = NULL;
    uuid_t                account_id;
    unsigned_char_t       *string_account_id;
    unsigned_char_t       name[STRINGLEN];
    unsigned32            amount;
    unsigned32            balance;
    unsigned32            retry_count;
    unsigned32            dce_status;
    unsigned32            bank_status;
    void                  get_id_and_binding();

				/* Newly added PC-DCE call to establish */
				/* context for the PC-DCE DLL		*/
    if (DCETaskInit ("okclient", 0, NULL) == -1)
        return FALSE;
    /*
     * Create interface group name. 
     * Using:  <interface-name>_servers.
     */
    strcpy ((char *) server_group_name, "/.:/banking_servers");

    do 
    {
        printf ("1. Open new account\n");
        printf ("2. Deposit\n");
        printf ("3. Withdrawal\n");
        printf ("4. Account balance\n");
        printf ("5. Close account\n");
        printf ("6. Shutdown server\n");
        printf ("7. Exit\n");
        printf ("\nSelection: ");

        scanf ("%d", &selection);

        switch (selection)
        {
            case 1:

                /*
                 * Get a binding handle to any banking server.
                 */
                import_interface ("banking", banking_v1_0_c_ifspec, 
                    &binding_h, &dce_status);

                CHECK_DCE_STATUS (dce_status, "import_interface:", ABORT);

                printf ("Enter account owner's name: ");
                scanf ("%s", name);

                printf ("Enter opening balance: ");
                scanf ("%d", &amount);

                /*
                 * Call remote procedure to create a new account.
                 */
                account_id = create_account (binding_h, name, amount, 
                    &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "create_account:", ABORT);

                CHECK_BANK_STATUS (bank_status, "create_account:", ABORT);

                /*
                 * Set the new account's id into the binding handle in case
                 * there are more transactions on this account. In this way
                 * we don't need to import by resource for future 
                 * transactions on this account.
                 */
                rpc_binding_set_object (binding_h, &account_id, &dce_status);

                CHECK_DCE_STATUS (dce_status,
                    "rpc_binding_set_object failed:", ABORT);

                /*
                 * Convert the account's object uuid from binary 
                 * representation to its string representation.
                 */
                uuid_to_string (&account_id, &string_account_id, &dce_status);

                CHECK_DCE_STATUS (dce_status, "uuid_to_string failed:", 
                    ABORT);
                
                printf ("Your account's id is: %s\n\n", string_account_id);

                /*
                 * Free the rpc runtime allocated string.
                 */
                rpc_string_free (&string_account_id, &dce_status);

                CHECK_DCE_STATUS (dce_status, "rpc_string_free failed:", 
                    ABORT);

                break;

            case 2:

                /*
                 * Get the id of the account to operate on, and then a
                 * binding for the server managing that account.
                 */
                get_id_and_binding (&binding_h);

                printf ("Enter amount of deposit: ");
                scanf ("%d", &amount);

                /*
                 * Call remote procedure to execute this transaction.
                 */
                transaction (binding_h, DEPOSIT, amount, &balance, 
                    &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "transaction:", ABORT);

                CHECK_BANK_STATUS (bank_status, "transaction:", ABORT);

                printf ("Your new balance is: $%d\n\n", balance);

                break;

            case 3:

                /*
                 * Get the id of the account to operate on, and then a
                 * binding for the server managing that account.
                 */
                get_id_and_binding (&binding_h);

                printf ("Enter amount to withdraw: ");
                scanf ("%d", &amount);

                /*
                 * Call remote procedure to execute this transaction.
                 */
                transaction (binding_h, WITHDRAWAL, amount, &balance, 
                    &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "transaction:", ABORT);

                switch (bank_status)
                {
                    case bank_s_ok:

                        printf ("Your new balance is: $%d\n\n", balance);

                        break;

                    case bank_s_insuf_funds:

                        CHECK_BANK_STATUS (bank_status, "transaction:",
                            RESUME);

                        printf ("Your current balance is: $%d\n\n", balance);

                        break;

                    default:

                        CHECK_BANK_STATUS (bank_status, "transaction:", ABORT);

                        break;
                }

                break;

            case 4:

                /*
                 * Get the id of the account to operate on, and then a
                 * binding for the server managing that account.
                 */
                get_id_and_binding (&binding_h);

                /*
                 * Call remote procedure to execute this transaction.
                 */
                transaction (binding_h, BALANCE, amount, &balance, 
                    &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "transaction:", ABORT);

                CHECK_BANK_STATUS (bank_status, "transaction:", ABORT);

                printf ("Your balance is: $%d\n\n", balance);

                break;

            case 5:

                /*
                 * Get the id of the account to operate on, and then a
                 * binding for the server managing that account.
                 */
                get_id_and_binding (&binding_h);

                /*
                 * Call remote procedure to get the account balance before
                 * closing the account.
                 */
                transaction (binding_h, BALANCE, amount, &balance, 
                    &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "transaction:", ABORT);

                CHECK_BANK_STATUS (bank_status, "transaction:", ABORT);

                printf ("Amount due to you is: $%d\n", balance);

                /*
                 * Call remote procedure to close an account.
                 */
                delete_account (binding_h, &bank_status, &dce_status);

                CHECK_DCE_STATUS (dce_status, "delete_account:", ABORT);

                CHECK_BANK_STATUS (bank_status, "delete_account:", ABORT);

                printf ("Account closed.\n\n");

                /*
                 * Since the account is now closed, remove the object uuid
                 * from the binding, so we don't try to access an account 
                 * the server no longer knows about.
                 */
                rpc_binding_set_object (binding_h, NULL, &dce_status);

                CHECK_DCE_STATUS (dce_status, "rpc_binding_set_object failed:", 
                        ABORT);

                break;

            case 6:

                /*
                 * If we're not already in contact with a particular server,
                 * we'll shutdown all available servers.
                 */
                if (binding_h == NULL)
                {
                    do 
                    {
                        import_interface ("banking", banking_v1_0_c_ifspec, 
                            &binding_h, &dce_status);

                        if (dce_status != rpc_s_no_more_bindings)
                        {
                            CHECK_DCE_STATUS (dce_status, 
                                "shutdown import_interface failed:", ABORT);

                            shutdown(binding_h, &bank_status, &dce_status);

                            CHECK_DCE_STATUS (dce_status, "shutdown failed:", 
                                ABORT);

                            CHECK_BANK_STATUS (bank_status, "shutdown failed:", 
                                ABORT);

                            rpc_binding_free (&binding_h, &dce_status);

                            CHECK_DCE_STATUS (dce_status, 
                                "rpc_binding_free failed:", ABORT);
                        }
                    } while (dce_status == rpc_s_ok);

                    printf ("All servers have been shutdown.\n\n");
                }
                /*
                 * Otherwise, shutdown the one we're dealing with.
                 */
                else
                {
                    shutdown(binding_h, &bank_status, &dce_status);

                    CHECK_DCE_STATUS (dce_status, "shutdown failed:", ABORT);

                    CHECK_BANK_STATUS (bank_status, "shutdown failed:", ABORT);

                    printf (
                        "The server for your account has been shutdown.\n\n");
                }

                break;

            case 7:

                break;

            default:

                fflush (stdin);
                printf ("Invalid selection. Try again.\n\n");
                break;
        }

    } while (selection != 7);
					/* Newly added call to reclaim   */
					/* context from DCETaskInit()    */
    DCETaskDestroy();
}

void get_id_and_binding (binding_h)
rpc_binding_handle_t  *binding_h;
{
    uuid_t           account_id;
    unsigned_char_t  string_account_id[UUID_STRING_LEN];
    int              retry_count;
    unsigned32       status;

    /*
     * If we don't already have an object UUID (the account ID) in the 
     * binding handle, prompt for one until we get a valid uuid and 
     * until we find a server for that account.
     */
    if (*binding_h != NULL)
    {    
        rpc_binding_inq_object (*binding_h, &account_id, &status);

        CHECK_DCE_STATUS (status, "rpc_binding_inq_object failed:", ABORT);
    }
    else
    {
        uuid_create_nil (&account_id, &status);

        CHECK_DCE_STATUS (status, "uuid_create_nil failed:", ABORT);
    }
        
    if (uuid_is_nil (&account_id, &status))
    {
        retry_count = 0;

        do
        {
            do 
            {
                printf ("\nEnter account ID: ");
                scanf ("%s", string_account_id);

                uuid_from_string (string_account_id, &account_id, &status);

                CHECK_DCE_STATUS (status, "uuid_from_string failed:", RESUME);
            } while (status != uuid_s_ok);

            /* 
             * Import by resource to get to the server for this 
             * account.
             */
            import_resource ("banking", banking_v1_0_c_ifspec, 
                &account_id, binding_h, &status);

            CHECK_DCE_STATUS (status, 
                "No server for account.\nimport_resource failed", RESUME);

            ++retry_count;

            if (retry_count > 2)
            {
                fprintf (stderr, "Too many bad account ids - bye.\n");
    
                exit(1);
            }
        } while (status != rpc_s_ok);
    }
}
