rem
rem XRAY VISION Synonym Install Script
rem
rem Run this script from a DBA account IF you want XRay Vision
rem tables accessible from more than the account owning the
rem XRay Vision tables.
rem
spool xraysyn.log
rem
drop &&2 synonym xv_config;
create &&2 synonym xv_config for &&1.xv_config;
desc xv_config
rem
drop &&2 synonym xv_globals;
create &&2 synonym xv_globals for &&1.xv_globals;
desc xv_globals
rem
drop &&2 synonym xv_breakpoints;
create &&2 synonym xv_breakpoints for &&1.xv_breakpoints;
desc xv_breakpoints
rem
drop &&2 synonym xv_forms;
create &&2 synonym xv_forms for &&1.xv_forms;
desc xv_forms
rem
spool off 
exit
