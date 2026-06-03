# FILE NAME: config.sh
# Script for setting up the environment. (accounts, etc.)
#
# Run rgy_edit to:
#   create the grade_server and teacher groups.
#   create the grade_server_1, student_1, and teacher_1 principals.
#   create accounts for the principals, setting their passwords to -dce-.
#      note: this script assumes that the cell admininstrator's password
#            is also -dce-.
#   create a keytab file for the grade_server_1 principal.
#
# Create an entry in the CDS namespace for the grade server's bindings
#   and modify the CDS entry's ACLs to allow the grade_server to write
#   (i.e., export) to it. By default, entries are created with read-only
#   access.
#
#
rgy_edit <<EOF
domain group
add grade_server
add teacher
domain principal
add grade_server_1
add student_1
add teacher_1
domain account
add grade_server_1 -g grade_server -o none -pw -dce- -mp -dce-
add student_1 -g none -o none -pw -dce- -mp -dce-
add teacher_1 -g teacher -o none -pw -dce- -mp -dce-
ktadd -p grade_server_1 -pw -dce- -f /tmp/grade_server_tab
quit
EOF
cdscp create obj /.:/grade
acl_edit -e /.:/grade -m user:grade_server_1:rw
