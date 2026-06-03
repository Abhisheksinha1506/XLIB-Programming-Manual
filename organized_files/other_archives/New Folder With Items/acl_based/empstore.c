/*
 * emp_store.c
 *
 * Backing store for the employee database.
 */
#include <dce/aclbase.h>
#include "emp_db.h"
#include "aclstore.h"
#include "empstore.h"
#include "chk_stat.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define EMP_DB_FILE "/usr/people/emp_db_server/emp_db_file"

static int emp_db_fd;

/*
 * Initialize the emp_db database from the backing store
 */
void
emp_store_init (emp_store_record_t	emp_database[],
		int			*initial_db)
{
	int	n, db_size, fd;

	db_size = DATABASE_SIZE*sizeof(emp_store_record_t);

	/*
	 * If the file exists, read it in. Otherwise, create one.
	 */
	fd = open (EMP_DB_FILE, O_RDWR|O_SYNC);
	if (fd != -1) {
		/*
		 * File exists, read it in.
		 */
		n = read (fd, emp_database, db_size);
		if ((n == -1) || (n < db_size)) 
			PERROR_EXIT ("emp_store_init, open failed");
		*initial_db = 0;
	}
	else if (errno == ENOENT) {
		/*
		 * File does not exist; create it.
		 */
		if ((fd = creat (EMP_DB_FILE, S_IRUSR|S_IWUSR)) == -1) 
			PERROR_EXIT ("emp_store_init, create failed");

		memset (emp_database, 0, db_size);
		n = write (fd, emp_database, db_size);
		if ((n == -1) || (n < db_size)) 
			PERROR_EXIT ("emp_store_init, write failed");
		*initial_db = 1;
	}
	else {
		PERROR_EXIT ("emp_store_init, open failed");
	}

	/*
	 * Save the file descriptor to the backing store for later use.
	 */
	emp_db_fd = fd;
}

/*
 * Write an emp_db record to the backing store.
 */
void
emp_store_write (unsigned       emp_index)
{
	int	offset, n;

	offset = emp_index * sizeof(emp_store_record_t);
	if (lseek (emp_db_fd, offset, SEEK_SET) == -1) 
		PERROR_EXIT ("emp_store_write, seek failed");

	n = write (emp_db_fd, &emp_database[emp_index],
		   sizeof(emp_store_record_t));
	if ((n == -1) || (n < sizeof(emp_store_record_t)))
		PERROR_EXIT ("emp_store_write, write failed");

}

/*
 * Delete an emp_db record from the backing store.
 */
extern void
emp_store_delete (unsigned      emp_index)
{
	/*
	 * We assume that the incore entry has already been cleared.
	 */
	emp_store_write (emp_index);
}
