/* FILE NAME: init_identity.c
 *
 * Initialize server identity.
 */

#include <pthread.h>
#include <stdio.h>
#include <dce/rpc.h>
#include "chk_stat.h"

#define SERVER_PRINC_NAME "emp_db_server"
#define KEYTAB "/usr/people/emp_db_server/emp_db_keytab"


/*
 * establish_identity.
 *
 * Establish this server as a principal.
 */
#include <dce/sec_login.h>	
#include <dce/keymgmt.h>

void establish_identity (error_status_t *o_status)
{
	sec_login_handle_t  login_context;
	sec_login_auth_src_t auth_src;
	void		    *server_key;
	error_status_t	    status;
	boolean32	    identity_valid;
	boolean32           reset_passwd;
	pthread_t		refresh_login_context_thread;
	pthread_t           key_mgmt_thread;
	void		    refresh_login_context_rtn ();
	void                key_mgmt_rtn ();

	/*
	 * Set up the network identity for this server principal.
	 * The network credentials obtained are seald and must be
	 * unsealed with the server's secret key before they can
	 * be used.
	 */
	sec_login_setup_identity(SERVER_PRINC_NAME,
	                         sec_login_no_flags,
	                         &login_context, &status);
	CHECK_STATUS (status,"unable to set up identity",ABORT);

	/* 
	 * Retrieve the server's secret key from the private keytab
	 * file. 
	 */
	sec_key_mgmt_get_key(rpc_c_authn_dce_secret, KEYTAB,
	                    SERVER_PRINC_NAME, 
	                    0,  /* return most recent version */
	                    &server_key, &status);
	CHECK_STATUS (status,"unable to retrieve key",ABORT);

	/* 
	 * Unseal the network identity using the server's secret key. 
	 */
	identity_valid = sec_login_validate_identity(login_context, 
		     server_key, &reset_passwd, &auth_src, &status);

	/*
	 * Free the secret key as soon as we are done with it.
	 */
	sec_key_mgmt_free_key (&server_key, &status);
	CHECK_STATUS (status,"unable to free key",ABORT);

	if (identity_valid) {
		/* 
		 * Make sure that the server identity was validated by 
		 * the network -
		 * i.e., the security server, instead of local data. 
		 */
		if (auth_src != sec_login_auth_src_network) {
			fprintf (stderr, "Server has no network credentials\n");
			exit (1);
		}

		/* 
		 * We make this login context the default for this process. 
		 */
		sec_login_set_context(login_context, &status);
		CHECK_STATUS (status,"unable to set login context",ABORT);

		/*
		 * Start up a thread to refresh the login context when it
		 * expires.
		 */
		if (( pthread_create (&refresh_login_context_thread, 
			pthread_attr_default,
			(pthread_startroutine_t) refresh_login_context_rtn,
			(pthread_addr_t)login_context) ) == -1)
			exit (1);

		/*
		 * Start up a thread to manage our secret key.
		 */
		if (( pthread_create (&key_mgmt_thread, pthread_attr_default,
			(pthread_startroutine_t) key_mgmt_rtn,
			(pthread_addr_t)NULL) ) == -1)
			exit (1);


		*o_status = status;
	}
	else {
		error_status_t temp_status;

		CHECK_STATUS (status,"unable to validate network identity",
				RESUME);

		/* Reclaim the storage */
		sec_login_purge_context (&login_context, &temp_status);
		CHECK_STATUS (temp_status, "unable to purge login context",
				ABORT);

		*o_status = status;
		return;
	}
}

/*
 * A thread to periodically change the server's secret key.
 */
void key_mgmt_rtn ()
{
	error_status_t  status;

	fprintf (stderr, "key mgmt thread started up\n");

	sec_key_mgmt_manage_key (rpc_c_authn_dce_secret,
			KEYTAB, SERVER_PRINC_NAME, &status);
	CHECK_STATUS (status,"key mgmt failure",ABORT);   
}

/*
 * A thread to periodically refresh the credentials contained in a 
 * login context.
 */
#include <sys/time.h>

void refresh_login_context_rtn (sec_login_handle_t  login_context)
{
	struct timeval	current_time;
	struct timezone	tz;
	struct timespec	delay;
	signed32		expiration;
	signed32		delay_time;
	unsigned32		used_kvno;
	boolean32		reset_passwd;
	boolean32		identity_valid;
	void		*server_key;
	sec_login_auth_src_t auth_src;
	error_status_t	status;

#define MINUTE 60

	fprintf (stderr, "refresh login context thread started up\n");

	while (1) {
	
		/* 
		 * Wait until shortly before the login context expires... 
		 */

#ifdef _BSD_COMPAT
		/* BSD version of gettimeofday has a timezone parameter. */
		gettimeofday (&current_time, &tz);
#else
		gettimeofday (&current_time);
#endif

		sec_login_get_expiration (login_context, &expiration, &status);
		if ((status != rpc_s_ok) &&
		    (status != sec_login_s_not_certified)) {
			fprintf (stderr,
				"Cannot get login context expiration time\n");
			exit (1);
		}

		delay_time = expiration - current_time.tv_sec - (10*MINUTE);

		if (delay_time > 0) {
			delay.tv_sec = delay_time;
			delay.tv_nsec = 0;
			pthread_delay_np (&delay);
		}

		/*
		 * Refresh the login context.
		 */
		sec_login_refresh_identity (login_context, &status);
		CHECK_STATUS (status, "cannot refresh identity", ABORT);

		/*
		 * Retrieve the server's secret key from the private keytab
		 * file.
		 */
		sec_key_mgmt_get_key(rpc_c_authn_dce_secret, KEYTAB,
	                    SERVER_PRINC_NAME,
	                    0,  /* return most recent version */
	                    &server_key, &status);
		CHECK_STATUS (status,"unable to retrieve key",ABORT);

		/*
		 * The refreshed login context still needs to be validated.
		 */
		identity_valid = sec_login_validate_identity(login_context,
	                 server_key, &reset_passwd, &auth_src, &status);

		/*
		 * Free the secret key as soon as we are done with it.
		 */
		sec_key_mgmt_free_key (&server_key, &status);
		CHECK_STATUS (status,"unable to free key",ABORT);

		if (! identity_valid) {
			error_status_t temp_status;

			/* Reclaim the storage */
			sec_login_purge_context (&login_context, &temp_status);
			CHECK_STATUS (temp_status,
				"unable to purge login context",ABORT);

			/* Report original error. */
			CHECK_STATUS (status,
				"unable to validate network identity",ABORT);
		}

	}
}
