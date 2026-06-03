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
 * File name:  check_status.h
 *
 * Check status macros
 */
#include <stdio.h>
#include <dce/dceerror.h>
#define RESUME 0
#define ABORT  1

#define CHECK_DCE_STATUS(input_status, comment, action) \
{ \
    if (input_status != rpc_s_ok) \
    { \
        dce_error_inq_text (input_status, error_string, &error_stat); \
        fprintf (stderr, "%s %s\n", comment, error_string); \
        if (action == ABORT) \
        { \
            exit(1); \
        } \
    } \
}

static int error_stat;
static unsigned char error_string[dce_c_error_string_len];

#define CHECK_BANK_STATUS(input_status, comment, action) \
{ \
    if (input_status != bank_s_ok) \
    { \
        switch (input_status) \
        { \
            case bank_s_not_found: \
                strcpy (error_string, "Account not found\n"); \
                break; \
 \
            case bank_s_bug: \
                strcpy (error_string, "Unexpected error\n"); \
                break; \
 \
            case bank_s_insuf_funds: \
                strcpy (error_string, "Insufficient funds for transaction\n"); \
                break; \
 \
            case bank_s_file_open_fail: \
                strcpy (error_string,  "Unable to open the file\n"); \
                break; \
 \
            default: \
                strcpy (error_string, "Unknown error\n"); \
                break; \
        } \
 \
        fprintf (stderr, "%s %s\n", comment, error_string); \
 \
        if (action == ABORT) \
        { \
            exit(1); \
        } \
    } \
}
