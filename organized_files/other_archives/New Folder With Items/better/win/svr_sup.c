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
 * File name:  svr_support.c
 *
 * Banking server support routines.
 */

#include <stdio.h>
#include <stdlib.h>
#include "bank.h"
#include "win.h"		/* replaced check_status.h	*/
#include "svr_sup.h"

extern res_map_list_t        *res_map_list;    /* resource/UUID map     */

void gethostname (name, len)
unsigned_char_t  *name;
unsigned32       len;
{
/*
    printf ("Host name: ");
    gets (name);
*/
    strcpy(name, "gnomad");
}

void read_resources_map (res_map_file, _res_map_list)
char           *res_map_file;
res_map_list_t *_res_map_list;
{
    FILE             *res_map;
    unsigned_char_t  buffer[80];
    int              i;
    unsigned32       status;

    /*
     * Open the resource map file.
     */
    res_map = fopen (res_map_file, "r");

    /*
     * If the file doesn't exist, we don't currently manage any resources.
     */
    if (res_map == NULL)
    {
        /*
         * Set the resource count to zero.
         */
        _res_map_list->count = 0;

        return;
    }

    /*
     * The map file exists, so let's read it.
     */

    /*
     * Get the number of managed resources.
     */
    fgets ((char *) buffer, 80, res_map);

    _res_map_list->count = atoi ((char *) buffer);

    for (i = 0; i < _res_map_list->count; ++i)
    {
        /*
         * Get the resource id stored as a string uuid and the associated
         * resource filename.
         */
        fscanf (res_map, "%s%s", buffer, 
            _res_map_list->map_element[i].resource_file);

        /*
         * Convert the uuid from string representation to binary 
         * representation.
         */
        uuid_from_string (buffer, &_res_map_list->map_element[i].resource_id, 
            &status);

        ERROR_CHECK (status, "uuid_from_string failed\n");
    }

    return;
}

void write_resources_map(res_map_file, res_map_list)
char            *res_map_file;
res_map_list_t  *res_map_list;
{
    FILE          *res_map;
    unsigned char *uuid_string;
    int           i;
    unsigned32    status;

    /*
     * Open the resource map file.
     */
    res_map = fopen (res_map_file, "w");

    /*
     * Record the number of managed resources.
     */
    fprintf (res_map, "%d\n", res_map_list->count);

    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * Convert the uuid from string representation to binary representation.
         */
        uuid_to_string (&res_map_list->map_element[i].resource_id, 
            &uuid_string, &status);

        ERROR_CHECK (status, "uuid_to_string failed\n");

        /*
         * Write the resource id as a string uuid and the associated
         * resource filename.
         */
        fprintf (res_map, "%s %s\n", uuid_string, 
            res_map_list->map_element[i].resource_file);

        rpc_string_free (&uuid_string, &status);
        ERROR_CHECK (status, "rpc_string_free failed\n");
    }

    fclose (res_map);

    return;
}

void add_to_resource_map (res_map_list, uuid, filename)
res_map_list_t  *res_map_list;
uuid_t          uuid;
char            *filename;
{
    int i;

    i = res_map_list->count;

    /*
     * Copy the new resource ID into the next map element
     */
    res_map_list->map_element[i].resource_id = uuid;

    /*
     * Copy the associated filename into the next map element
     */
    strcpy (res_map_list->map_element[i].resource_file, filename);

    ++res_map_list->count;
}

void remove_from_resource_map (res_map_list, uuid)
res_map_list_t  *res_map_list;
uuid_t          *uuid;
{
    int         i,j;
    unsigned32  status;

    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * If we find the provided uuid in the resource map...
         */
        if (uuid_equal (&res_map_list->map_element[i].resource_id, uuid, 
                &status) == true)
        {
            /*
             * Remove the entry by moving each element remaining in the map 
             * up one entry.
             */
            for (j = i + 1; j < res_map_list->count; ++j)
            {
                res_map_list->map_element[j-1].resource_id =
                    res_map_list->map_element[j].resource_id;

                strcpy (res_map_list->map_element[j-1].resource_file,
                    res_map_list->map_element[j].resource_file);
            }

            --res_map_list->count;

            break;
        }
    }
}

void resource_to_filename (res_map_list, resource_id, filename, status)
res_map_list_t  *res_map_list;
uuid_t          *resource_id;
char            *filename;
unsigned32      *status;
{
    int         i;
    unsigned32  temp_status;
    /*
     * Assume no match found.
     */
    *filename = '\0';
    *status = bank_s_not_found;
   
    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * If we find the provided uuid in the resource map...
         */
        if (uuid_equal (&res_map_list->map_element[i].resource_id, resource_id, 
                &temp_status) == true)
        {
            strcpy (filename, res_map_list->map_element[i].resource_file);    

            *status = bank_s_ok;

            break;
        }
    }

    return;
}

read_account (resource_id, filename, name, balance, status)
uuid_t        *resource_id;
char          *filename;
account_name  name;
unsigned32    *balance;
unsigned32    *status;
{
    FILE             *account_fp;
    unsigned_char_t  string_uuid[64];
    uuid_t           account_id;

    /* 
     * See if we can find this resource.
     */
    resource_to_filename (res_map_list, resource_id, filename, status);

    /*
     * If we found the account, read it. Otherwise, we'll return with the
     * error status set.
     */
    if (*status == bank_s_ok)
    {
        account_fp = fopen (filename, "r");

        if (account_fp != NULL)
        {
            fscanf (account_fp, "%s%s", string_uuid, name);

            uuid_from_string (string_uuid, &account_id, status);
            ERROR_CHECK (*status, "uuid_from_string failed: ");

            /*
             * If the object UUID in the binding handle (the resource ID) 
             * doesn't match the stored account number, we have an unexpected 
             * error.
             */
            if (uuid_equal (resource_id, &account_id, status) != true)
            {
                *status = bank_s_bug;
                return;
            }

            fscanf (account_fp, "%d", balance);

            fclose (account_fp);

            *status = bank_s_ok;
        }
        else
        {
            *status = bank_s_file_open_fail;
        }
    }

    return;
}

write_account (filename, resource_id, name, balance, status)
char          *filename;
uuid_t        *resource_id;
account_name  name;
unsigned32    *balance;
unsigned32    *status;
{
    FILE             *account_fp;
    unsigned_char_t  *string_uuid;

    /*
     * Convert the uuid to a string for storage in the account file.
     */
    uuid_to_string (resource_id, &string_uuid, status);
    ERROR_CHECK (*status, "uuid_to_string failed: ");

    account_fp = fopen (filename, "w");

    if (account_fp != NULL)
    {
        /*
         * Store the account's resource ID and name in the file
         */
        fprintf (account_fp, "%s %s\n", string_uuid, name);

        /*
         * Store the account balance
         */
        fprintf (account_fp, "%d", *balance);
        
        fclose (account_fp);

        rpc_string_free (&string_uuid, status);
        ERROR_CHECK (*status, "rpc_string_free failed:");

        *status = bank_s_ok;
    }
    else
    {
        *status = bank_s_file_open_fail;
    }

    return;
}

void create_uuid_list (res_map_list, uuid_list)
res_map_list_t  *res_map_list;
uuid_vector_t   **uuid_list;
{
    unsigned32     status;
    int            i;

    /*
     * Allocate enough memory to hold all of the resource IDs.
     */
    *uuid_list = (uuid_vector_t *) malloc (sizeof(uuid_vector_t) + 
        (res_map_list->count - 1) * sizeof(uuid_t *) );

    /*
     * Save the number of UUIDs in the list.
     */
    (*uuid_list)->count = res_map_list->count;

    /*
     * For each element in the map...
     */
    for (i = 0; i < res_map_list->count; ++i)
    {
        /*
         * Place a pointer to the resource ID in the UUID list.
         */
        (*uuid_list)->uuid[i] = &res_map_list->map_element[i].resource_id;
    }
}

void print_uuids (uuid_list)
uuid_vector_t *uuid_list;
{
    int i;
    unsigned_char_t  *string_uuid;
    unsigned32 status;

    for (i=0; i < uuid_list->count; ++i)
    {
        uuid_to_string (uuid_list->uuid[i], &string_uuid, &status);

        ERROR_CHECK (status, "uuid_to_string failed: ");

        printf ("\t%s\n", string_uuid);

        rpc_string_free (&string_uuid, &status);
    }

    printf ("\n");
}
