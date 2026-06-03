/*
** File:    DCEPORT.H
**
** Purpose: A list of macros to aid in porting of DCE RPC applications
**          to the Microsoft RPC environment.
**
** Date     6-22-93
**
** Version: 0.7
**
*/
#ifndef DCEPORT_H
#define DCEPORT_H
/*
** Define various idl types
*/
#define idl_char        unsigned char
#define idl_boolean     unsigned char
#define idl_byte        unsigned char
#define idl_usmall_int  unsigned char
#define idl_small_int   char
#define idl_short_int   signed short
#define idl_ushort_int  unsigned short
#define idl_long_int    long
#define idl_ulong_int   unsigned long
#define unsigned32      unsigned long
#define idl_true        1
#define idl_false       0
typedef unsigned char   *unsigned_char_p_t;
typedef unsigned char   unsigned_char_t;
typedef void * idl_void_p_t;
#ifndef _ERROR_STATUS_T_DEFINED
typedef unsigned long error_status_t;
#define _ERROR_STATUS_T_DEFINED
#endif
/*
** Undefine and redefine some vectors in a DCE-portable
**    way
*/
#undef rpc_binding_vector_t
#undef rpc_binding_vector_p_t
typedef struct
{
     unsigned long           count;
     handle_t                binding_h[1];
} rpc_binding_vector_t, *rpc_binding_vector_p_t;
#define rpc_endpoint_vector_elt_t   RPC_PROTSEQ_ENDPOINT
#define rpc_endpoint_vector_elt_p_t PRPC_PROTSEQ_ENDPOINT
#define rpc_endpoint_vector_t       RPC_IF_ID_VECTOR
#undef uuid_vector_t
#undef uuid_vector_p_t
typedef uuid_t *uuid_p_t;
typedef struct
{
     unsigned long           count;
     uuid_p_t                uuid[1];
} uuid_vector_t, *uuid_vector_p_t;
#define rpc_if_id_vector_t RPC_IF_ID_VECTOR
#define rpc_if_id_t        RPC_IF_ID
#define rpc_ns_handle_t RPC_NS_HANDLE
#define rpc_if_handle_t RPC_IF_HANDLE
/*
** Define various default constants
*/
#define rpc_c_ns_syntax_default RPC_C_NS_SYNTAX_DEFAULT
#define rpc_c_protseq_max_reqs_default RPC_C_PROTSEQ_MAX_REQS_DEFAULT
#define rpc_c_protseq_max_calls_default RPC_C_PROTSEQ_MAX_REQS_DEFAULT
#define rpc_c_listen_max_calls_default RPC_C_LISTEN_MAX_CALLS_DEFAULT
/*
** Define version matching options
*/
#define rpc_c_vers_all        1
#define rpc_c_vers_compatible 2
#define rpc_c_vers_exact      3
#define rpc_c_vers_major_only 4
#define rpc_c_vers_upto       5
/*
** Define profile element options
*/
#define rpc_c_profile_default_elt   1
#define rpc_c_profile_all_elts      2
#define rpc_c_profile_match_by_if   3
#define rpc_c_profile_match_by_mbr  4
#define rpc_c_profile_match_by_both 5
/*
** Define DCE API equivalents
*/
#define rpc_binding_copy(source,dest,status) \
		*status = RpcBindingCopy(source,dest)
#define rpc_binding_free(binding,status) \
		*status = RpcBindingFree(binding)
#define rpc_binding_from_string_binding(string_binding,binding,status)\
		*status = RpcBindingFromStringBinding(string_binding,binding)
#define rpc_binding_inq_auth_client(binding,privs,princ_name,\
		protect_level,authn_svc,authz_svc,status) \
		*status = RpcBindingInqAuthClient(binding,privs,princ_name,\
		protect_level,authn_svc,authz_svc)
#define rpc_binding_inq_auth_info(binding,princ_name,protect_level,\
		authn_svc,auth_identity,authz_svc,status) \
		*status = RpcBindingInqAuthInfo(binding,princ_name, \
		protect_level,authn_svc,auth_identity,authz_svc)
#define rpc_binding_inq_object(binding,object_uuid,status) \
		*status = RpcBindingInqObject(binding,object_uuid)
#define rpc_binding_reset(binding,status) \
		*status = RpcBindingReset(binding)
#define rpc_binding_server_from_client(client,server,status) \
		*status = RpcBindingServerFromClient(client,server)
#define rpc_binding_set_auth_info(binding,princ_name,protect_level,\
		authn_svc,auth_identity,authz_svc,status) \
		*status = RpcBindingSetAuthInfo(binding,princ_name,\
		protect_level,authn_svc,auth_identity,authz_svc)
#define rpc_binding_set_object(binding,object_uuid,status) \
		*status = RpcBindingSetObject(binding,object_uuid)
#define rpc_binding_to_string_binding(binding,string_binding,status) \
		*status = RpcBindingToStringBinding(binding,string_binding)
#define rpc_binding_vector_free(binding_vector,status) \
		*status = RpcBindingVectorFree((RPC_BINDING_VECTOR **)\
		binding_vector)
#define rpc_ep_register(if_spec,binding_vec,object_uuid_vec,\
		annotation,status) \
		*status = RpcEpRegister(if_spec,\
		(RPC_BINDING_VECTOR *)binding_vec,object_uuid_vec,\
		annotation)
#define rpc_ep_register_no_replace(if_spec,binding_vec,\
		object_uuid_vec,annotation,status) \
		*status = RpcEpRegisterNoReplace(if_spec,\
		(RPC_BINDING_VECTOR *)binding_vec,\
		object_uuid_vec,annotation)
#define rpc_ep_resolve_binding(binding_h,if_spec,status) \
		*status = RpcEpResolveBinding(binding_h,if_spec)
#define rpc_ep_unregister(if_spec,binding_vec,object_uuid_vec,status) \
		*status = RpcEpUnregister(if_spec,\
		(RPC_BINDING_VECTOR *)binding_vec,object_uuid_vec)
#define rpc_if_id_vector_free(if_id_vector,status) \
		*status = RpcIfIdVectorFree(if_id_vector)
#define rpc_if_inq_id(if_spec,if_id,status) \
		*status = RpcIfInqId(if_spec,if_id)
#define rpc_if_register_auth_info(if_spec,princ_name,protect_level,\
		authn_svc,auth_identity,authz_svc,status) \
		*status = RpcIfRegisterAuthInfo(if_spec,princ_name,\
		protect_level,authn_svc,auth_identity,authz_svc)
#define rpc_mgmt_ep_elt_inq_begin(ep_binding,inquiry_type,if_id,\
		vers_option,object_uuid,inquiry_context,status) \
		*status = RpcMgmtEpEltInqBegin(ep_binding,inquiry_type,\
		if_id,vers_option,object_uuid,inquiry_context)
#define rpc_mgmt_ep_elt_inq_done(inquiry_context,status) \
		*status = RpcMgmtEpEltInqDone(inquiry_context)
#define rpc_mgmt_ep_elt_inq_next(inquiry_context,if_id,binding,\
		object_uuid,annotation,status) \
		*status = RpcMgmtEpEltInqNext(inquiry_context,if_id,binding,\
		object_uuid,annotation)
#define rpc_mgmt_ep_unregister(ep_binding,if_id,binding,object_uuid,\
		status) \
		*status = RpcMgmtEpUnregister(ep_binding,if_id,binding,\
		object_uuid)
#define rpc_mgmt_inq_com_timeout(binding,timeout,status) \
		*status = RpcMgmtInqComTimeout(binding,timeout)
#define rpc_mgmt_inq_dflt_protect_level(authn_svc,protect_level,\
		status) \
		*status = RpcMgmtInqDfltProtectLevel(authn_svc,protect_level)
#define rpc_mgmt_inq_if_ids(binding,if_id_vector,status) \
		*status = RpcMgmtInqIfIds(binding,if_id_vector)
#define rpc_mgmt_inq_server_princ_name(binding_h,authn_svc,princ_name,\
		status)\ *status = \
		RpcMgmtInqServerPrincName(binding_h,authn_svc,princ_name)
#define rpc_mgmt_inq_stats(binding,statistics,status) \
		*status = RpcMgmtInqStats(binding,statistics)
#define rpc_mgmt_is_server_listening(binding,status) \
		*status = RpcMgmtIsServerListening(binding)
#define rpc_mgmt_set_authorization_fn(authorization,status) \
		*status = RpcMgmtSetAuthorizationFn(authorization)
#define rpc_mgmt_set_cancel_timeout(seconds,status) \
		*status = RpcMgmtSetCancelTimeout(seconds)
#define rpc_mgmt_set_com_timeout(binding,timeout,status) \
		*status = RpcMgmtSetComTimeout(binding,timeout)
#define rpc_mgmt_set_server_stack_size(thread,status) \
		*status = RpcMgmtSetServerStackSize(thread)
#define rpc_mgmt_stats_vector_free(statistics,status) \
		*status = RpcMgmtStatsVectorFree(statistics)
#define rpc_mgmt_stop_server_listening(binding,status) \
		*status = RpcMgmtStopServerListening(binding)
#define rpc_network_inq_protseqs(protseq_vector,status) \
		*status = RpcNetworkInqProtseqs(protseq_vector)
#define rpc_network_is_protseq_valid(protseq,status) \
		*status = RpcNetworkIsProtseqValid(protseq)
/*
** Define NSI equivalents
*/
#define rpc_ns_binding_export(name_syntax,entry_name,if_spec,\
		binding_vector,uuid_vector,status) \
		*status = RpcNsBindingExport(name_syntax,entry_name,if_spec,\
		(RPC_BINDING_VECTOR *)binding_vector,uuid_vector)
#define rpc_ns_binding_import_begin(name_syntax,entry_name,if_spec,\
		object_uuid,import_context,status) \
		*status = RpcNsBindingImportBegin(name_syntax,entry_name,\
		if_spec,object_uuid,import_context)
#define rpc_ns_binding_import_done(import_context,status) \
		*status = RpcNsBindingImportDone(import_context)
#define rpc_ns_binding_import_next(import_context,binding,status) \
		*status = RpcNsBindingImportNext(import_context,binding)
#define rpc_ns_binding_inq_entry_name(binding,name_syntax,entry_name,\
		status) \
		*status = RpcNsBindingInqEntryName(binding,name_syntax,\
		entry_name)
#define rpc_ns_binding_lookup_begin(name_syntax,entry_name,if_spec,\
		object_uuid,max_count,lookup_context,status) \
		*status = RpcNsBindingLookupBegin(name_syntax,entry_name,\
		if_spec,object_uuid,max_count,lookup_context)
#define rpc_ns_binding_lookup_done(lookup_context,status) \
		*status = RpcNsBindingLookupDone(lookup_context)
#define rpc_ns_binding_lookup_next(lookup_context,binding_vector,\
		status) \
		*status = RpcNsBindingLookupNext(lookup_context, \
		(RPC_BINDING_VECTOR **)binding_vector)
#define rpc_ns_binding_select(binding_vector,binding,status) \
		*status = RpcNsBindingSelect((RPC_BINDING_VECTOR *)\
		binding_vector,binding)
#define rpc_ns_binding_unexport(name_syntax,entry_name,if_spec,\
		uuid_vector,status) \
		*status = RpcNsBindingUnexport(name_syntax,entry_name,\
		if_spec,uuid_vector)
#define rpc_ns_entry_expand_name(name_syntax,entry_name,expanded_name,\
		status)\
		*status = RpcNsEntryExpandName(name_syntax,entry_name,\
		expanded_name)
#define rpc_ns_entry_object_inq_begin(name_syntax,entry_name,\
		inquiry_context,status) \
		*status = RpcNsEntryObjectInqBegin(name_syntax,\
		entry_name,inquiry_context)
#define rpc_ns_entry_object_inq_done(inquiry_context,status) \
		*status = RpcNsEntryObjectInqDone(inquiry_context)
#define rpc_ns_entry_object_inq_next(inquiry_context,object_uuid,\
		status) \
		*status = RpcNsEntryObjectInqNext(inquiry_context,\
		object_uuid)
#define rpc_ns_group_delete(name_syntax,group_name,status) \
		*status = RpcNsGroupDelete(name_syntax,group_name)
#define rpc_ns_group_mbr_add(name_syntax,group_name,\
		member_name_syntax,member_name,status) \
		*status = RpcNsGroupMbrAdd(name_syntax,group_name,\
		member_name_syntax,member_name)
#define rpc_ns_group_mbr_inq_begin(name_syntax,group_name,\
		member_name_syntax,inquiry_context,status) \
		*status = RpcNsGroupMbrInqBegin(name_syntax,group_name,\
		member_name_syntax,inquiry_context)
#define rpc_ns_group_mbr_inq_done(inquiry_context,status) \
		*status = RpcNsGroupMbrInqDone(inquiry_context)
#define rpc_ns_group_mbr_inq_next(inquiry_context,member_name,status) \
		*status = RpcNsGroupMbrInqNext(inquiry_context,member_name)
#define rpc_ns_group_mbr_remove(name_syntax,group_name,\
		member_name_syntax,member_name,status) \
		*status = RpcNsGroupMbrRemove(name_syntax,group_name,\
		member_name_syntax,member_name)
#define rpc_ns_mgmt_binding_unexport(name_syntax,entry_name,if_id,\
		vers_option,uuid_vector,status) \
		*status = RpcNsMgmtBindingUnexport(name_syntax,entry_name,\
		if_id,vers_option,uuid_vector)
#define rpc_ns_mgmt_entry_create(name_syntax,entry_name,status) \
		*status = RpcNsMgmtEntryCreate(name_syntax,entry_name)
#define rpc_ns_mgmt_entry_delete(name_syntax,entry_name,status) \
		*status = RpcNsMgmtEntryDelete(name_syntax,entry_name)
#define rpc_ns_mgmt_entry_inq_if_ids(name_syntax,entry_name,\
		if_id_vector,status) \
		*status = RpcNsMgmtEntryInqIfIds(name_syntax,entry_name,\
		if_id_vector)
#define rpc_ns_mgmt_handle_set_exp_age(ns_handle,expiration_age,\
		status) \
		*status = RpcNsMgmtHandleSetExpAge(ns_handle,expiration_age)
#define rpc_ns_mgmt_inq_exp_age(expiration_age,status) \
		*status = RpcNsMgmtInqExpAge(expiration_age)
#define rpc_ns_mgmt_set_exp_age(expiration_age,status) \
		*status = RpcNsMgmtSetExpAge(expiration_age)
#define rpc_ns_profile_delete(name_syntax,profile_name,status) \
		*status = RpcNsProfileDelete(name_syntax,profile_name)
#define rpc_ns_profile_elt_add(name_syntax,profile_name,if_id,\
		member_name_syntax,member_name,priority,annotation,status) \
		*status = RpcNsProfileEltAdd(name_syntax,profile_name,if_id,\
		member_name_syntax,member_name,priority,annotation)
#define rpc_ns_profile_elt_inq_begin(name_syntax,profile_name,\
		inquiry_type,if_id,if_vers_option,member_name_syntax,\
		member_name,inquiry_context,status) \
		*status = RpcNsProfileEltInqBegin(name_syntax,profile_name,\
		inquiry_type,if_id,if_vers_option,\
		member_name_syntax,member_name,inquiry_context)
#define rpc_ns_profile_elt_inq_done(inquiry_context,status) \
		*status = RpcNsProfileEltInqDone(inquiry_context)
#define rpc_ns_profile_elt_inq_next(inquiry_context,if_id,member_name,\
		priority,annotation,status) \
		*status = RpcNsProfileEltInqNext(inquiry_context,if_id,\
		member_name,priority,annotation)
#define rpc_ns_profile_elt_remove(name_syntax,profile_name,if_id,\
		member_name_syntax,member_name,status) \
		*status = RpcNsProfileEltRemove(name_syntax,profile_name,\
		if_id,member_name_syntax,member_name)
#define rpc_object_inq_type(object_uuid,type_uuid,status) \
		*status = RpcObjectInqType(object_uuid,type_uuid)
#define rpc_object_set_inq_fn(inq_fn,status) \
		*status = RpcObjectSetInqFn(inq_fn)
#define rpc_object_set_type(object_uuid,type_uuid,status) \
		*status = RpcObjectSetType(object_uuid,type_uuid)
#define rpc_protseq_vector_free(protseq_vector,status) \
		*status = RpcProtseqVectorFree(protseq_vector)
#define rpc_server_inq_bindings(binding_vector,status) \
		*status = RpcServerInqBindings((RPC_BINDING_VECTOR **)\
		binding_vector)
#define rpc_server_inq_if(if_spec,type_uuid,mgr_epv,status) \
		*status = RpcServerInqIf(if_spec,type_uuid,mgr_epv)
#define rpc_server_listen(max_calls,status) \
		*status = RpcServerListen(2,max_calls,0)
#define rpc_server_register_auth_info(princ_name,auth_svc,\
		get_key_func,arg,status) \
		*status = RpcServerRegisterAuthInfo(princ_name,auth_svc,\
		get_key_func,arg)
#define rpc_server_register_if(if_spec,type_uuid,mgr_epv,status) \
		*status = RpcServerRegisterIf(if_spec,type_uuid,mgr_epv)
#define rpc_server_unregister_if(if_spec,type_uuid,status) \
		*status = RpcServerUnregisterIf(if_spec,type_uuid,0)
#define rpc_server_use_all_protseqs(max_call_requests,status) \
		*status = RpcServerUseAllProtseqs(max_call_requests,NULL)
#define rpc_server_use_all_protseqs_if(max_call_requests,if_spec,\
		status) \
		*status = RpcServerUseAllProtseqsIf(max_call_requests,\
		if_spec,NULL)
#define rpc_server_use_protseq(protseq,max_call_requests,status) \
		*status = RpcServerUseProtseq(protseq,max_call_requests,NULL)
#define rpc_server_use_protseq_ep(protseq,max_call_requests,endpoint,\
		status) \
		*status = RpcServerUseProtseqEp(protseq,max_call_requests,\
		endpoint,NULL)
#define rpc_server_use_protseq_if(protseq,max_call_requests,if_spec,\
		status) \
		*status = RpcServerUseProtseqIf(protseq,max_call_requests,\
		if_spec,NULL)
#define rpc_string_binding_compose(object_uuid,protseq,netaddr,\
		endpoint,options,binding,status) \
		*status = RpcStringBindingCompose(object_uuid,protseq,\
		netaddr,endpoint,options,binding)
#define rpc_string_binding_parse(string_binding,object_uuid,protseq,\
		netaddr,endpoint,options,status) \
		*status = RpcStringBindingParse(string_binding,object_uuid,\
		protseq,netaddr,endpoint,options)
#define rpc_string_free(string,status) *status = RpcStringFree(string)
#define uuid_create(uuid,status) *status = UuidCreate(uuid)
#define uuid_to_string(uuid,string,status) \
		*status = UuidToString(uuid,string)
#define uuid_from_string(string,uuid,status) \
*status = UuidFromString(string,uuid)
#define true 1
#define false 0
/*
** Define exception handling equivalents
*/
#if defined (__RPC_WIN16__) || defined (__RPC_DOS__)
#define TRY \
    {       \
    int _mODE_fINALLY_; \ 
    int _exception_code; \ 
    ExceptionBuff exception; \
    _exception_code = RpcSetException(&exception); \
    if (!_exception_code) \
    {
#define CATCH_ALL \
	_mODE_fINALLY_ = false; \
	RpcLeaveException(); \
	} \
	else \
	{
/*
 * #define CATCH(X) \
 *   }else if ((unsigned long)RpcExceptionCode()==(unsigned long)X) {
 */
#define FINALLY \
	_mODE_fINALLY_ = true; \
	RpcLeaveException(); \
	} {
#define ENDTRY \
	  } \
	if (_mODE_fINALLY_ && _exception_code) \
	    RpcRaiseException(_exception_code); \
	}
#endif /* WIN16 or DOS */
#if defined (__RPC_WIN32__)
#define TRY             try {
/* #define CATCH(X) \
 *                      } except (GetExceptionCode() == X ? \
 *                        EXCEPTION_EXECUTE_HANDLER : \
 *                        EXCEPTION_CONTINUE_SEARCH) {
 */
#define CATCH_ALL       } except (EXCEPTION_EXECUTE_HANDLER) {
#define FINALLY         } finally {
#define ENDTRY          }
#endif /* WIN32 */
/*
** DCE Status code mappings
*/
#ifndef rpc_s_ok
#define rpc_s_ok                        RPC_S_OK
#endif
#define rpc_s_no_more_bindings          RPC_S_NO_MORE_BINDINGS
#ifndef error_status_ok
#define error_status_ok                 RPC_S_OK
#endif
#define rpc_s_invalid_arg               RPC_S_INVALID_ARG
#define rpc_s_invalid_string_binding    RPC_S_INVALID_STRING_BINDING
#define rpc_s_no_memory                 RPC_S_OUT_OF_MEMORY
#define rpc_s_wrong_kind_of_binding     RPC_S_WRONG_KIND_OF_BINDING
#define rpc_s_invalid_binding           RPC_S_INVALID_BINDING
#define rpc_s_protseq_not_supported     RPC_S_PROTSEQ_NOT_SUPPORTED
#define rpc_s_invalid_rpc_protseq       RPC_S_INVALID_RPC_PROTSEQ
#define uuid_s_invalid_string_uuid      RPC_S_INVALID_STRING_UUID
#define rpc_s_invalid_endpoint_format   RPC_S_INVALID_ENDPOINT_FORMAT
#define rpc_s_inval_net_addr            RPC_S_INVALID_NET_ADDR
#define rpc_s_invalid_naf_id            RPC_S_INVALID_NAF_IF
#define rpc_s_endpoint_not_found        RPC_S_NO_ENDPOINT_FOUND
#define rpc_s_invalid_timeout           RPC_S_INVALID_TIMEOUT
#define rpc_s_object_not_found          RPC_S_OBJECT_NOT_FOUND
#define rpc_s_already_registered        RPC_S_ALREADY_REGISTERED
#define rpc_s_type_already_registered   RPC_S_TYPE_ALREADY_REGISTERED
#define rpc_s_already_listening         RPC_S_ALREADY_LISTENING
#define rpc_s_no_protseqs_registered    RPC_S_NO_PROTSEQS_REGISTERED
#define rpc_s_cthread_create_failed     RPC_S_OUT_OF_THREADS
#define rpc_s_unknown_mgr_type          RPC_S_UNKNOWN_MGR_TYPE
#define rpc_s_unknown_if                RPC_S_UNKNOWN_IF
#define rpc_s_no_bindings               RPC_S_NO_BINDINGS
#define rpc_s_no_protseqs               RPC_S_NO_PROTSEQS
#define rpc_s_cant_create_socket        RPC_S_CANT_CREATE_ENDPOINT
#define rpc_s_comm_failure              RPC_S_SERVER_UNAVAILABLE
#define rpc_s_server_too_busy           RPC_S_SERVER_TOO_BUSY
#define rpc_s_connect_no_resources      RPC_S_OUT_OF_RESOURCES
#define rpc_s_not_supported             RPC_S_CANNOT_SUPPORT
#define rpc_s_call_failed               RPC_S_CALL_FAILED
#define rpc_s_protocol_error            RPC_S_PROTOCOL_ERROR
#define rpc_s_cant_bind_socket          RPC_S_CANNOT_BIND
#define rpc_s_fault_remote_no_memory    RPC_S_SERVER_OUT_OF_MEMORY
#define rpc_s_unsupported_type          RPC_S_UNSUPPORTED_TYPE
#define rpc_s_fault_int_div_by_zero     RPC_S_ZERO_DIVIDE
#define rpc_s_fault_addr_error          RPC_S_ADDRESS_ERROR
#define rpc_s_fault_fp_div_by_zero      RPC_S_FP_DIV_ZERO
#define rpc_s_fault_fp_underflow        RPC_S_FP_UNDERFLOW
#define rpc_s_fault_fp_overflow         RPC_S_FP_OVERFLOW
#define rpc_s_fault_invalid_tag         RPC_S_INVALID_TAG
#define rpc_s_fault_invalid_bound       RPC_S_INVALID_BOUND
#define rpc_s_no_entry_name             RPC_S_NO_ENTRY_NAME
#define rpc_s_invalid_name_syntax       RPC_S_INVALID_NAME_SYNTAX
#define rpc_s_unsupported_name_syntax   RPC_S_UNSUPPORTED_NAME_SYNTAX
#define uuid_s_no_address               RPC_S_UUID_NO_ADDRESS
#define rpc_s_max_calls_too_small       RPC_S_MAX_CALLS_TOO_SMALL
#define rpc_s_string_too_long           RPC_S_STRING_TOO_LONG
#define rpc_s_binding_has_no_auth       RPC_S_BINDING_HAS_NO_AUTH
#define rpc_s_unknown_authn_service     RPC_S_UNKNOWN_AUTHN_SERVICE
#define ept_s_invalid_entry             EPT_S_INVALID_ENTRY
#define ept_s_cant_perform_op           EPT_S_CANT_PERFORM_OP
#define ept_s_not_registered            EPT_S_NOT_REGISTERED
#define rpc_s_no_interfaces_exported    RPC_S_NO_INTERFACES_EXPORTED
#define rpc_s_incomplete_name           RPC_S_INCOMPLETE_NAME
#define rpc_s_invalid_vers_option       RPC_S_INVALID_VERS_OPTION
#define rpc_s_no_more_members           RPC_S_NO_MORE_MEMBERS
#define rpc_s_nothing_to_unexport       RPC_S_NOTHING_TO_UNEXPORT
#define rpc_s_interface_not_found       RPC_S_INTERFACE_NOT_FOUND
#define rpc_s_entry_already_exists      RPC_S_ENTRY_ALREADY_EXISTS
#define rpc_s_entry_not_found           RPC_S_ENTRY_NOT_FOUND
#define rpc_s_name_service_unavailable  RPC_S_NAME_SERVICE_UNAVAILABLE
#define uuid_s_internal_error           RPC_S_INTERNAL_ERROR
#define rpc_s_internal_error            RPC_S_INTERNAL_ERROR
#define rpc_s_not_rpc_tower             RPC_S_CANNOT_SUPPORT
/*
** DCE Exception mappings
*/
#define rpc_x_ss_char_trans_open_fail   RPC_X_SS_CHAR_TRANS_OPEN_FAIL
#define rpc_x_ss_char_trans_short_file  RPC_X_SS_CHAR_TRANS_SHORT_FILE
#define rpc_x_ss_in_null_context        RPC_X_SS_IN_NULL_CONTEXT
#define rpc_x_ss_context_mismatch       RPC_X_SS_CONTEXT_MISMATCH
#define rpc_x_ss_context_damaged        RPC_X_SS_CONTEXT_DAMAGED
#define rpc_x_invalid_bound             RPC_X_INVALID_BOUND
#define rpc_x_invalid_tag               RPC_X_INVALID_TAG
#define rpc_x_no_memory                 RPC_X_NO_MEMORY
#define rpc_x_comm_failure              RPC_S_SERVER_UNAVAILABLE
#define rpc_x_invalid_binding           RPC_S_INVALID_BINDING
#define rpc_x_invalid_naf_id            RPC_S_INVALID_NAF_IF
#define rpc_x_invalid_rpc_protseq       RPC_S_INVALID_RPC_PROTSEQ
#define rpc_x_invalid_timeout           RPC_S_INVALID_TIMEOUT
#define rpc_x_object_not_found          RPC_S_OBJECT_NOT_FOUND
#define rpc_x_protocol_error            RPC_S_PROTOCOL_ERROR
#define rpc_x_protseq_not_supported     RPC_S_PROTSEQ_NOT_SUPPORTED
#define rpc_x_server_too_busy           RPC_S_SERVER_TOO_BUSY
#define rpc_x_unknown_if                RPC_S_UNKNOWN_IF
#define rpc_x_unknown_mgr_type          RPC_S_UNKNOWN_MGR_TYPE
#define rpc_x_unsupported_type          RPC_S_UNSUPPORTED_TYPE
#define rpc_x_wrong_kind_of_binding     RPC_S_WRONG_KIND_OF_BINDING
#define uuid_x_internal_error           RPC_S_INTERNAL_ERROR
#define rpc_x_connect_no_resources      RPC_S_OUT_OF_RESOURCES
#define rpc_x_invalid_endpoint_format   RPC_S_INVALID_ENDPOINT_FORMAT
#define rpc_x_string_too_long           RPC_S_STRING_TOO_LONG
#define rpc_x_incomplete_name           RPC_S_INCOMPLETE_NAME
#define rpc_x_invalid_arg               RPC_S_INVALID_ARG
#define rpc_x_invalid_name_syntax       RPC_S_INVALID_NAME_SYNTAX
#define rpc_x_entry_not_found           RPC_S_ENTRY_NOT_FOUND
#define rpc_x_unsupported_name_syntax   RPC_S_UNSUPPORTED_NAME_SYNTAX
#endif
