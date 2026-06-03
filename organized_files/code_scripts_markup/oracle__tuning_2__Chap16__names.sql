## SQL*Net 2 "names.ora" example.

##############
# names.ora
##############

names.server_name = NameServer1.world
names.admin_region = (region =
                        (name = LOCAL_REGION.world)
                        (type = ROSFILE)
                        (file = /opt/oracle/NET/{xxx}.net)
                        (docname = PROTO)
                        (version = 34619392)
                        (retry = 600)
                     )
names.config_checkpoint_file = cfg00467
names.log_directory = /opt/oracle/NET
names.log_file = names.log
names.trace_level = OFF
names.trace_unique = FALSE

