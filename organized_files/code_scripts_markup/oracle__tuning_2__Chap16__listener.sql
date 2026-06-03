## SQL*Net 2 "listener.ora" example.

##############
# listener.ora
##############
listener =
  (address_list =
     (address =
        (protocol = IPC)
        (key = FIN)
     )
     (address =
        (protocol = TCP)
        (host = 157.155.84.57)
        (port = 1521)
     )
  )
log_directory_listener = /opt/oracle/NET2/log
log_file_listener = listener.log
trace_level_listener = OFF
sid_list_listener =
  (sid_list =
     (sid_desc =
        (sid_name = FIN)
        (oracle_home = /opt/oracle/product/v7.1.6)
     )
  )

