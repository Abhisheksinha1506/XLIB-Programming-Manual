## SQL*Net 2 "tnsnames.ora" example.

##############
# tnsnames.ora
##############

FIN =
  (description =
     (address_list = 
        (address =
           (protocol = TCP)
           (host = 157.155.84.57)
           (port = 1521)
        )
     )
     (connect_date = (sid = FIN))
  )

# A SQL*Net1 alias can be optionally included as a migration interim

FIN_N1 = T:157.155.84.57/1525:FIN
