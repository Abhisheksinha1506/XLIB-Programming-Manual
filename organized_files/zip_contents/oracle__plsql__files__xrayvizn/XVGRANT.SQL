rem
rem XRAY VISION Grant script
rem
spool xvgrant.log
grant select, update on xv_config to &&1;
grant all on xv_globals to &&1;
grant all on xv_breakpoints to &&1;
grant all on xv_forms to &&1;
spool off
rem
exit
