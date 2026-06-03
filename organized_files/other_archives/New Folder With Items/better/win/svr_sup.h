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
 * File name:  svr_support.h
 *
 * Header file for server support routines.
 */

/*
 * Max namespace entry name size.
 */
#define  STRINGLEN  50

/*
 * Resource map array element
 */
typedef struct 
    {
    uuid_t   resource_id;          /* Resource ID     */
    char     resource_file[128];   /* Associated file */
    } res_map_element_t;

typedef struct
    {
    int     count;
    res_map_element_t  map_element[1];
    } res_map_list_t;
