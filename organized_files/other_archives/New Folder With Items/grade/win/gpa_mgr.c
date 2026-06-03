/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: gpa_mgr.c
 *
 * Example G-5 Remote Procedure for the Grade Server
 *
 * Copyright (c) 1993, Wei Hu 
 *
 */

/*
#include <stdio.h>
                                */
#include <dce/binding.h>        /* binding to registry */
#include <dce/pgo.h>            /* registry i/f */
#include <dce/secidmap.h>       /* translate global name -> princ name */

#include <dce/id_base.h>

#include "gpa.h"
#include "win.h"		/*   Needed for ERROR_CHECK   */

void lookup_gpa ();             /* forward declaration */


void get_GPA(
        rpc_binding_handle_t    handle,
        char                    *student_name,
        gpa_t                   *gpa)  
{
    sec_id_pac_t        *pac;
    unsigned_char_t     *server_principal_name;
    sec_rgy_name_t      client_principal_name;
    unsigned32          protection_level;
    unsigned32          authn_svc;
    unsigned32          authz_svc;
    sec_rgy_handle_t    rgy_handle;
    boolean32           is_teacher;
    error_status_t      status;

    /*
     * Check the authentication parameters that the client
     * selected for this call.
     */
    rpc_binding_inq_auth_client (handle, (rpc_authz_handle_t *) &pac,
        &server_principal_name, &protection_level, &authn_svc,
        &authz_svc, &status);
    ERROR_CHECK (status, "inq_auth_client failed\n");

    /*
     * Make sure that the caller has specified the required
     * level of protection, authentication, and authorization.
     */
    if (! ((protection_level == rpc_c_protect_level_pkt_integ)
           &&
           (authn_svc == rpc_c_authn_dce_secret)
           &&
           (authz_svc == rpc_c_authz_dce) 
          ))
    {
        *gpa = -1.0;            /* signal failure */
        return;
    }

    /*
     * Establish a binding to the registry interface of the
     * Security Server.
     */
    sec_rgy_site_open_query(NULL, &rgy_handle, &status);
    ERROR_CHECK (status, "rgy_site_open failed\n");

    /*
     * Convert the UUID in the PAC into a name.
     */
    sec_rgy_pgo_id_to_name (rgy_handle,
                            sec_rgy_domain_person,
                            &(pac->principal.uuid),
                            client_principal_name,
                            &status);
    ERROR_CHECK (status, "pgo_id_to_name failed\n");

    /*
     * Check to see if the client principal is a member of
     * the teacher group.
     */
    is_teacher = sec_rgy_pgo_is_member (rgy_handle,
                sec_rgy_domain_group, "teacher",
                client_principal_name, &status);
    ERROR_CHECK (status, "is_member failed\n");

    /*
     * We are done with the Security registry; free the handle
     * now.
     */
    sec_rgy_site_close(rgy_handle,&status);
    ERROR_CHECK (status, "rgy_site_close failed\n");


    /*
     * Security Policy:
     *
     * If you are a teacher, then you can lookup anyone's
     * gpa.
     * else if you are looking up your own gpa, it's ok.
     * else, just return -1.0.
     */
    if (is_teacher)
        lookup_gpa (student_name, gpa);
    else if ((! strcmp (student_name, client_principal_name)) ||
             (student_name[0] == '\0'))
        lookup_gpa (client_principal_name, gpa);
    else
        *gpa = -1.0;

}


/*
 * Internal routine that maintains a fixed table of some
 * student GPA data.
 */
typedef struct {
    char *gpa_name;
    gpa_t gpa_value;
    } gpa_entry_t;

gpa_entry_t gpa_table [] = {
    {"Peter", 4.0},
    {"Ruth", 3.8},
    {"Howard", 2.0},
    {"Fran", 2.7},
    {"student_1", 3.2},
    {NULL, -1.0}
};


/*
 * Returns the student's gpa.  If the student is not found,
 * return -1.0.
 */
void lookup_gpa (student_name, gpa)
char *student_name;
gpa_t *gpa;
{
    gpa_entry_t *gpa_entry_p;
    printf ("Client is calling in now...");
    for (gpa_entry_p = gpa_table; 
         gpa_entry_p->gpa_name != NULL;
         gpa_entry_p++) {
        if (! strcmp (student_name, gpa_entry_p->gpa_name)) {
                *gpa = gpa_entry_p->gpa_value;
                return;
        }
    }

    /* Query for student not in our database. */
    *gpa = -1.0;
}



