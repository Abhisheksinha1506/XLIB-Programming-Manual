#ifndef _CHK_STAT_H
#define _CHK_STAT_H

/*
 * FILE NAME: chk_stat.h"
 *
 * Check return status.
 */
#include <stdio.h>
#include <dce/dce_error.h>

#define RESUME 0
#define ABORT 1

#define CHECK_STATUS(input_status,comment,action) \
{ \
	if(input_status != rpc_s_ok) { \
		dce_error_inq_text(input_status,error_string,&error_stat); \
		fprintf(stderr, "%s %s\n", comment, error_string); \
		if (action == ABORT) \
			exit(1); \
	} \
}

static int error_stat;
static unsigned char error_string[dce_c_error_string_len];

#include <errno.h>
#define PERROR_EXIT(comment) \
{ \
	perror (comment); \
	exit (1); \
}

#endif /* _CHK_STAT_H */
