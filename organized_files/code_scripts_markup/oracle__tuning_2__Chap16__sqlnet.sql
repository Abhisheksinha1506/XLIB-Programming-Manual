## SQL*Net 2 "sqlnet.ora" example.

##############
# sqlnet.ora
##############

automatic_ipc = ON
sqlnet.expire_time = 10
trace_level_client = OFF
names.preferred_servers =
  (address_list =
     (address =
        (protocol = TCP)
        (host = 157.155.84.57)
        (port = 1526)
     )
     (address =
        (protocol = TCP)
        (host = 157.155.84.58)
        (port = 1526)
     )
  )
