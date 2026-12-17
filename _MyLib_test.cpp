/**
 * @file    Tests for MyLib
 * @brief
 * @ref
 * @author  Yonhgwhan, Roh (fixbrain@gmail.com)
 * @date    2014/01/25 created.
 * @copyright All rights reserved by Yonghwan, Roh.
**/
#include "stdafx.h"
#include <regex>
#include <unordered_map>
#include <winioctl.h>
#include "libzippp/libzippp.h"
#include <boost/program_options.hpp>

#include "_MyLib/src/process_tree.h"
#include "_MyLib/src/base64.h"
#include "_MyLib/src/rc4.h"
#include "_MyLib/src/md5.h"
#include "_MyLib/src/sha2.h"
#include "_MyLib/src/Win32Utils.h"
#include "_MyLib/src/send_ping.h"
#include "_MyLib/src/wmi_client.h"
#include "_MyLib/src/nt_name_conv.h"
#include "_MyLib/src/crc64.h"
#include "_MyLib/src/StopWatch.h"
#include "_MyLib/src/GeneralHashFunctions.h"
#include "_MyLib/src/Singleton.h"
#include "_MyLib/src/account_info.h"
#include "_MyLib/src/CStream.h"
#include "_MyLib/src/sched_client.h"


// test_get_mbr_or_gpt_info.cpp
extern bool get_mbr_gpt_info();

extern bool ntp_client();

// test_unicode_string_wcsstr.cpp
extern bool test_uni_wcsstr();

// test_match.cpp
extern bool test_match();

// test_std_future_async.cpp
extern bool test_std_future_async();

// test_CStream.cpp
extern bool test_cstream();
extern bool test_cstream_read_only();
extern bool test_cstream_read_write_string();

// _test_log.cpp
extern bool test_log_rotate();

// _test_memory_leak.cpp
extern bool test_memory_leak();
extern bool test_aes256_crypt_buffer();

// _test_steady_timer.cpp
extern bool test_steady_timer();
extern bool test_steady_multiple_timer_in_single_thread();

// _test_dns_query.cpp
extern bool test_ip_to_dns();
extern bool test_ip_to_dns2();
extern bool test_dns_to_ip();

// _test_net_util.cpp
extern bool test_get_adapters();
extern bool test_get_addr_info();
extern bool test_is_reserved_ipv4();
extern bool test_is_valid_ipv4();

// test_iphelp_api.cpp
extern bool test_iphelp_api();

// _test_process_token.cpp
extern bool test_process_token();

// _test_monster_checksum_verifier.cpp
extern bool test_monster_checksum_verifier_main();

bool test_set_security_attributes();

bool test_GeneralHashFunctions();
bool test_GeneralHashFunctions2();

bool test_get_file_extension();
bool test_raii_xxx();
bool test_suspend_resume_process();
bool test_to_str();
bool test_convert_file_time();

// _test_ppl.cpp
extern bool test_ppl();

// _test_file_io_helper.cpp
bool test_file_io_helper();
bool test_file_io_helper2();

// _test_scm.cpp
extern bool test_scm_context();

bool test_alignment_error_test();
bool test_crc64();

bool test_NameConverter_iterate();
bool test_NameConverter_get_canon_name();
bool test_NameConverter_dosname_to_devicename();
bool test_NameConverter_table();
bool test_NameConverter_failed_reload_keeps_state();
bool test_NameConverter_globalroot_open();

extern bool test_NtCreateFile();
extern bool test_wmi_client();
bool test_ping();
bool test_regexp();
bool test_device_name_from_nt_name();
bool test_rstrnicmp();
bool test_get_drive_type();
bool test_os_version();
bool test_for_each();

bool test_find_and_replace();

// disk, volume stuffs.
bool read_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint8_t* buf, _In_ uint32_t size);
bool write_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint8_t* buf, _In_ uint32_t size);
void dump_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint32_t size);

bool test_enum_physical_drive();
bool test_get_disk_volume_info();
bool test_dump_xxx();
bool test_write_mbr_vbr();

// _test_asm.cpp
bool test_asm_func();

// _test_x64.cpp
bool test_x64_calling_convension();

bool test_2_complement();
bool test_print_64int();
bool test_std_string_find_and_substr();
bool test_to_lower_uppper_string();
//bool test_const_position();	// 컴파일 불가 테스트
bool test_initialize_string();
bool test_partial_copy_string();

bool test_base64();
bool test_random();
bool test_ip_mac();
bool test_ip_to_str();

bool test_strtok();
bool test_split_stringw();

// test_process_tree.cpp
extern bool test_process_tree();
extern bool test_iterate_process_tree();
extern bool test_image_path_by_pid();
extern bool test_get_process_creation_time();

// _test_cpp_test.cpp
bool test_cpp_class();


// win32utils.cpp
bool test_find_files();
bool test_get_filepath_by_handle();
bool test_nt_name_to_dos_name();
bool test_query_dos_device();
bool test_bin_to_hex();
bool test_str_to_xxx();
bool test_set_get_file_position();
bool test_get_module_path();
bool test_dump_memory();
bool test_bin_to_str();
bool test_get_environment_value();
bool test_get_account_infos();
bool test_get_installed_programs();
bool test_get_file_company_name();
bool test_get_file_original_name();
bool test_generate_random_string();
bool test_bit_check_set_clear();
bool test_file_time_stuff();

// rc4.cpp
bool test_rc4_encrypt();

// md5.cpp / sha2.cpp
bool test_md5_sha2();

// _test_boost_asio_timer.cpp
extern bool test_boost_asio_timer();

// _test_boost.cpp
extern bool boost_lexical_cast();
extern bool boost_shared_ptr_void();
extern bool boost_shared_ptr_handle_01();
extern bool boost_shared_ptr_handle_02();
extern bool boost_shared_ptr_handle_03();
extern bool boost_tuple();
extern bool boost_format();

// _test_boost_bind.cpp
extern bool boost_bind();
extern bool boost_bind2();
extern bool boost_bind3();
extern bool boost_bind4();
extern bool boost_bind5();

// _test_std_map_set.cpp
extern bool test_set_insert();
extern bool test_map_insert();
extern bool test_std_map();
extern bool test_map_plus_algorithm_1();
extern bool test_map_plus_algorithm_2();
extern bool test_map_plus_algorithm_3();
extern bool test_map_plus_algorithm_4();
extern bool test_std_unordered_map();
extern bool test_std_unordered_map_object();
extern bool test_unorded_map_test_move();
extern bool test_map_insert_swap();


// _test_regstry_util.cpp
extern bool test_registry_util();
extern bool test_read_mouted_device();
extern bool test_set_binary_data();
extern bool test_reg_multi_value();

// _test_curl.cpp
bool test_curl_https_down_with_auth();
bool test_curl_https();
bool test_curl_http();
bool test_curl_http_upload();
bool test_curl_http_post_with_response_header();
bool test_curl_http_patch();

// thread_pool.h
extern bool test_thread_pool();

// _test_boost_thread.cpp
extern bool test_boost_thread();

// _test_std_thread.cpp
extern bool test_std_thread_with_lambda();

//_test_aes256.cpp
extern bool test_aes256_encrypt_decrypt_file();

// _test_sched_client.cpp
extern bool test_sched_client();

// test_unique_ptr.cpp
extern bool test_unique_ptr();
extern bool test_unique_ptr_assign();
extern bool test_unique_ptr_list();
extern bool test_unique_ptr_list_remove();
extern bool test_make_unique_struct_allocate();
extern bool test_return_unique_ptr();

// _test_call_by_value_container.cpp
extern bool test_callby_value_container();

// _test_rvo_move.cpp
extern bool test_rvo_and_move();

// _test_cppjson.cpp
extern bool test_cpp_joson();

// _test_template.cpp
extern bool test_template();

bool test_create_guid();
bool test_is_executable_file_w();
bool test_singleton();
bool test_trivia();
bool test_alignment();
bool test_create_string_from_buffer();
bool test_stop_watch();
bool test_bit_field();
bool test_interlock_operation();
bool test_auto_manual_reset_event();
bool test_get_module_dirEx();
bool test_read_line();
bool test_zip_unzip();
bool test_clear_stringsstream();
bool test_print_percent();

// _test_machine_id.cpp
extern bool test_generate_machine_id();

bool test_get_sid();
bool test_std_string_find();


void run_test()
{
	UINT32 _pass_count = 0;
	UINT32 _fail_count = 0;
		
	bool ret = false;
	assert_bool(true, test_aes256_crypt_buffer);
	assert_bool(true, test_aes256_encrypt_decrypt_file)

	//assert_bool(true, get_mbr_gpt_info);
	//assert_bool(true, ntp_client);
	//assert_bool(true, test_uni_wcsstr);
	//assert_bool(true, test_match);
	//assert_bool(true, test_cstream);	
	//assert_bool(true, test_cstream_read_only);
	//assert_bool(true, test_cstream_read_write_string);
	//assert_bool(true, test_log_rotate);
	//assert_bool(true, test_steady_timer);
	//assert_bool(true, test_steady_multiple_timer_in_single_thread);
	//assert_bool(true, test_std_future_async);
	//assert_bool(true, test_get_adapters);
	//assert_bool(true, test_get_addr_info);
	//assert_bool(true, test_is_reserved_ipv4);
	//assert_bool(true, test_is_valid_ipv4);
	//assert_bool(true, test_ip_to_dns);
	//assert_bool(true, test_dns_to_ip);
	//assert_bool(true, test_ip_to_dns2);
	//assert_bool(true, test_iphelp_api);
	//assert_bool(true, test_create_guid);

	//assert_bool(true, test_process_token);
	//assert_bool(true, test_is_executable_file_w);
	//assert_bool(true, test_singleton);
	//assert_bool(true, test_set_security_attributes);
	//assert_bool(true, test_GeneralHashFunctions);
	//assert_bool(true, test_GeneralHashFunctions2);
	//assert_bool(true, test_get_file_extension);
	//assert_bool(true, test_raii_xxx);
	//assert_bool(true, test_suspend_resume_process);
	//assert_bool(true, test_convert_file_time);

	//assert_bool(true, test_ppl);

	//assert_bool(true, test_find_and_replace);
	//assert_bool(true, test_file_io_helper);
	//assert_bool(true, test_file_io_helper2);

	//assert_bool(true, test_scm_context);

	//assert_bool(true, test_regexp);
	//assert_bool(true, test_ping);
	//assert_bool(true, test_alignment_error_test);
	//assert_bool(true, test_crc64);


	//assert_bool(true, test_NameConverter_iterate);
	//assert_bool(true, test_NameConverter_get_canon_name);
	//assert_bool(true, test_NameConverter_dosname_to_devicename);

	//assert_bool(true, test_wmi_client);
	//assert_bool(true, test_NtCreateFile);
	//assert_bool(true, test_device_name_from_nt_name);
	//assert_bool(true, test_rstrnicmp);

	//assert_bool(true, test_get_drive_type);
	//assert_bool(true, test_os_version);

	//assert_bool(true, test_thread_pool);
	//assert_bool(true, test_boost_thread);
	//assert_bool(true, test_std_thread_with_lambda);
	
 	//assert_bool(true, test_boost_asio_timer);
	//assert_bool(true, test_for_each);
	//assert_bool(true, test_enum_physical_drive);
	//assert_bool(true, test_get_disk_volume_info);
	//assert_bool(true, test_dump_xxx);

	//assert_bool(true, test_asm_func);
	//assert_bool(true, test_x64_calling_convension);
	//assert_bool(true, test_2_complement);
	//assert_bool(true , test_print_64int);
	//assert_bool(true, test_std_string_find_and_substr);
	//assert_bool(true, test_to_lower_uppper_string);

	//assert_bool(true, test_initialize_string);
	//assert_bool(true, test_partial_copy_string);
	

	//assert_bool(true, test_process_tree);
	//assert_bool(true, test_iterate_process_tree);	
	//assert_bool(true, test_image_path_by_pid);
	//assert_bool(true, test_get_process_creation_time);

	//assert_bool(true, test_base64);
	//assert_bool(true, test_random);
	//assert_bool(true, test_ip_mac);
	//assert_bool(true, test_ip_to_str);

	//assert_bool(true, test_strtok);
	//assert_bool(true, test_split_stringw);
	//assert_bool(true, test_cpp_class);
	//assert_bool(true, test_nt_name_to_dos_name);

	//assert_bool(true, test_query_dos_device);
	//assert_bool(true, test_get_filepath_by_handle);
	//assert_bool(true, test_find_files);
	//assert_bool(true, test_bin_to_hex);
	//assert_bool(true, test_str_to_xxx);
	//assert_bool(true, test_set_get_file_position);
	//assert_bool(true, test_get_module_path);
	//assert_bool(true, test_dump_memory);
	//assert_bool(true, test_bin_to_str);
	//assert_bool(true, test_get_environment_value);
	//assert_bool(true, test_get_account_infos);
	//assert_bool(true, test_get_installed_programs);
	//assert_bool(true, test_get_file_company_name);
	//assert_bool(true, test_generate_random_string);
	//assert_bool(true, test_bit_check_set_clear);
	//assert_bool(true, test_file_time_stuff);
	//assert_bool(true, test_rc4_encrypt);
	//assert_bool(true, test_md5_sha2);

	//assert_bool(true, boost_lexical_cast);
	//assert_bool(true, boost_shared_ptr_void);
	//assert_bool(true, boost_shared_ptr_handle_01);
	//assert_bool(true, boost_shared_ptr_handle_02);
	//assert_bool(true, boost_shared_ptr_handle_03);
	//assert_bool(true, boost_tuple);
	//assert_bool(true, boost_format);
	//assert_bool(true, boost_bind);
	//assert_bool(true, boost_bind2);
	//assert_bool(true, boost_bind3);
	//assert_bool(true, boost_bind4);
	//assert_bool(true, boost_bind5);
	//assert_bool(true, test_boost_function);

	//assert_bool(true, test_set_insert);
	//assert_bool(true, test_map_insert);
		
	//assert_bool(true, test_std_map);
	//assert_bool(true, test_map_plus_algorithm_1);
	//assert_bool(true, test_map_plus_algorithm_2);
	//assert_bool(true, test_map_plus_algorithm_3);
	//assert_bool(true, test_map_plus_algorithm_4);
	//assert_bool(true, test_std_unordered_map);
	//assert_bool(true, test_std_unordered_map_object);
	//assert_bool(true, test_unorded_map_test_move);
	//assert_bool(true, test_map_insert_swap);


	//assert_bool(true, test_registry_util);
	//assert_bool(true, test_read_mouted_device);
	//assert_bool(true, test_set_binary_data);
	//assert_bool(true, test_reg_multi_value);
	//assert_bool(true, test_aes256_encrypt_decrypt_file);

	//assert_bool(true, test_curl_https_down_with_auth);
	//assert_bool(true, test_curl_https);
	//assert_bool(true, test_curl_http);
	//assert_bool(true, test_curl_http_upload);
	//assert_bool(true, test_curl_http_post_with_response_header);
	//assert_bool(true, test_curl_http_patch);
	
	//assert_bool(true, test_alignment);
	//assert_bool(true, test_create_string_from_buffer);
	//assert_bool(true, test_stop_watch);
	//assert_bool(true, test_bit_field);
	//assert_bool(true, test_sched_client);
	//assert_bool(true, test_interlock_operation);
	//assert_bool(true, test_auto_manual_reset_event);
	//assert_bool(true, test_get_module_dirEx);
	//assert_bool(true, test_read_line);
	//assert_bool(true, test_unique_ptr);
	//assert_bool(true, test_unique_ptr_assign);
	//assert_bool(true, test_unique_ptr_list);
	//assert_bool(true, test_unique_ptr_list_remove);
	//assert_bool(true, test_make_unique_struct_allocate);
	//assert_bool(true, test_return_unique_ptr);

	//assert_bool(true, test_zip_unzip);
	
	//assert_bool(true, test_callby_value_container);
	//assert_bool(true, test_clear_stringsstream);
	//assert_bool(true, test_print_percent);	
	//assert_bool(true, test_get_file_original_name);

	//assert_bool(true, test_rvo_and_move);
	//assert_bool(true, test_cpp_joson);

	//assert_bool(true, test_template);

	//assert_bool(true, test_generate_machine_id);
	//assert_bool(true, test_get_sid);

	//assert_bool(true, test_std_string_find);


//	유닛테스트에 포함되지 않는 그냥 테스트용 코드
//
	//assert_bool(true, test_write_mbr_vbr);		// 혹시라도 테스트 중 mbr 날릴 수 있으므로 빼자.
	//assert_bool(true, test_const_position);		// 컴파일 불가 테스트



	log_info
		"----------------------------------------------------"
		log_end;

	_pause;

	log_info
		"total test = %u, pass = %u, fail = %u",
		_pass_count + _fail_count,
		_pass_count,
		_fail_count
	log_end
}



/// @brief
bool test_get_drive_type()
{
    UINT drive_type = GetDriveTypeW(L"c:\\");
    drive_type = GetDriveTypeW(L"\\Device\\HarddiskVolume1");
    drive_type = GetDriveTypeW(L"c");
    drive_type = GetDriveTypeW(L"\\Device\\HarddiskVolume1\\");
    drive_type = GetDriveTypeW(L"d:\\");
    drive_type = GetDriveTypeW(L"e:\\");
    drive_type = GetDriveTypeW(L"f:\\");

    return true;
}

/// @brief
bool test_os_version()
{
    OSVER os = get_os_version();
    log_info "%ws", osver_to_str(os) log_end;
    return true;
}

/// @brief
bool test_find_and_replace()
{
    std::string src = "0123456789,Version=v4,5";
    std::string find = ",";
    std::string replace = " ";


    log_info "before find_and_replace, %s", src.c_str() log_end;
    std::string str_mod = find_and_replace_string_exa(src.c_str(), ",", "\\,");
    _ASSERTE(0 == str_mod.compare("0123456789\\,Version=v4\\,5"));
    log_info "after find_and_replace, %s", str_mod.c_str() log_end;

    std::wstring srcw = L"0123456789,Version=v4,5";
    log_info "before find_and_replace, %ws", srcw.c_str() log_end;
    std::wstring str_modw = find_and_replace_string_exw(srcw.c_str(), L",", L"\\,");
    _ASSERTE(0 == str_modw.compare(L"0123456789\\,Version=v4\\,5"));
    log_info "after find_and_replace, %ws", str_mod.c_str() log_end;

    return true;
}

/**
 * @brief	 std::for_each, lambda expression
**/

// functor that overrides () opeator.
struct Sum
{
    Sum() { sum = 0; }
    void operator()(int n) { sum += n; }

    int sum;
};

bool test_for_each()
{
	std::vector<int> nums;
	for(int i = 0; i < 11; ++i)
	{
		nums.push_back(i);
	}

	std::for_each(
		    nums.begin(),
		    nums.end(),
		    [](int& num)
		    {
			    printf("%d\n",num);
		    }
		    );

	Sum s = std::for_each(
		    nums.begin(),
		    nums.end(),
		    Sum()
		    );

	printf("sum of nums = %u\n", s.sum);

	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_std_string_find_and_substr()
{
	std::wstring nt_name(L"\\Device\\HarddiskVolume1\\Windows\\system32\\drivers");
	std::wstring dos_device_name(L"c:");
	std::wstring nt_device_name(L"\\Device\\HarddiskVolume1");
	std::wstring nt_device_name2(L"\\DEVICE\\HarddiskVolume1");		// 대문자


	//> 대소문자가 일치하는 경우 string::find 가 정상 동작 함
	size_t pos = nt_name.find(nt_device_name);
	if (std::wstring::npos == pos) return false;

	std::wstring out = dos_device_name +
						nt_name.substr(pos + nt_device_name.size(), nt_name.size());

	log_dbg
		"\nnt_name = %ws \ndos_device_name = %ws \nnt_device_name = %ws \nresult = %ws",
		nt_name.c_str(),
		dos_device_name.c_str(),
		nt_device_name.c_str(),
		out.c_str()
	log_end

	//> 대소문자 구분 없이 find 하려면 win32util::to_lower_string() 호출 후 비교해야 함
	pos = nt_name.find(nt_device_name2);
	if (std::wstring::npos == pos) return true;

	return true;
}

/**
 * @brief	2's complement
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_2_complement()
{
	int i = -1;

	// 결과: %d = -1, %x = ffffffff
	// 1 = 0000 0001
	//     1111 1110 + 1 (음수를 표현하기 위해 2의 보수를 취하면...)
	//     1111	1111		= -1 = 0xff
	//
	// 2 = 0000 0010
	//     1111 1101 + 1
	//     1111 1110		= -2 = 0xfe
	//
	// 3 = 0000 0011
	//     1111 1100 + 1
	//     1111 1101		= -3 = 0xfd
	log_dbg "%%d = %d, %%x = %x", i, i log_end

	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_print_64int()
{
	uint64_t val = 0xffffffffffffffff;
	log_dbg "%%I64d = %I64d, %%I64u = %I64u, %%I64x = %I64x", val, val, val log_end

	// %I64d = -1, %I64u = 18446744073709551615, %I64x = ffffffffffffffff

	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_to_lower_uppper_string()
{
	std::wstring str = L"ABCDEFGh1234";
	log_dbg "str = %s", WcsToMbsEx(str.c_str()).c_str() log_end
	str = to_lower_string(str);
	log_dbg "after to_lower, str = %s", WcsToMbsEx(str.c_str()).c_str() log_end

	str = to_upper_string(str);
	log_dbg "after to_upper, str = %s", WcsToMbsEx(str.c_str()).c_str() log_end

	return true;
}

/**
 * @brief	const 위치 / 의미
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
/*
class ConstPositionTest
{
public:
	//> (const char*) msg : char* 가 const, 즉 msg 가 가리키는 데이터 변경 불가
    char* Function1(const char* msg)
    {
        msg[0] = 't'; // error
        return m_msg;
    }

	//> char* (const msg) : msg 변수가 const, 즉 msg 포인터 변수 변경 불가
    char* Function2(char* const msg)
    {
        msg = m_msg; //error
        return m_msg;
    }

	//> 메소드 상수화, 이 메소드는 클래스 멤버를 읽을 수는 있으나 변경 할 수는 없음
    char* Function3(char* msg) const
    {
        m_msg = msg; //error
        return m_msg;
    }

	//> (const char*) : 리턴 값이 const char* 이므로 리턴 받는 변수도 const char* 이어야 함
	//> 따라서 리턴되는 포인터가 가리키는 데이터 변경 불가
    const char* Function4(char* msg)
    {
        m_msg = msg;
        return m_msg; //반환 받는 타입이 const가 아닐 경우 error
    }
private:
    char* m_msg;
};

bool test_const_position()
{
	ConstPositionTest test;
	char msg[] = "hello, const!";

	 test.Function1(msg);
	 test.Function2(msg);
	 test.Function3(msg);

	 const char* pMessage = test.Function4(msg);
	 pMessage[0] = 0; // error
}
*/

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_initialize_string()
{
	std::wstring str = L"";
	log_dbg "str = %ws", str.c_str() log_end

	//> invalid null point exception 발생
	//> try-except 로 못 잡음...
	//> 초기화시 NULL 이면 "" 로 바꿔서 초기화 해야 함
/*
	try
	{
		std::wstring str2 = NULL;
		log_dbg "str2 = %s", str2.c_str() log_end
	}
	catch (...)
	{
		log_err "oops" log_end
	}
*/

	return true;
}

bool test_partial_copy_string()
{
	size_t cc_copied = 0;
	
	{
		std::string src = "01234567890123456789012345678901234567890123456789";

		// buf 가 src 보다 작은 경우
		char bufa[0xa] = { 0 };
		cc_copied = copy_string_to_buf_with_null(src, bufa, sizeof(bufa));
		_ASSERTE(cc_copied == sizeof(bufa)/sizeof(char) - sizeof(char));
		log_info "%s", bufa log_end;
		
		// buf 가 src 보다 큰 경우
		char bufx[1024] = { 0x0 };
		cc_copied = copy_string_to_buf_with_null(src, bufx, sizeof(bufx));			
		_ASSERTE(cc_copied == src.size());
		log_info "%s", bufx log_end;
	}

	{
		std::wstring src = L"01234567890123456789012345678901234567890123456789";

		// buf 가 src 보다 작은 경우
		wchar_t bufa[0xa] = { 0xcc };
		cc_copied = copy_wstring_to_buf_with_null(src, bufa, sizeof(bufa));
		_ASSERTE(cc_copied == sizeof(bufa)/sizeof(wchar_t) - sizeof(wchar_t));
		log_info "%ws", bufa log_end;
		
		// buf 가 src 보다 큰 경우
		wchar_t bufx[1024] = { 0xcc };
		cc_copied = copy_wstring_to_buf_with_null(src, bufx, sizeof(bufx));
		_ASSERTE(cc_copied == src.size());
		log_info "%ws", bufx log_end;
	}
	return true;
}



/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_base64()
{
// http://www.opinionatedgeek.com/dotnet/tools/base64encode/
#define _base64_encoded	"64yA7ZWc66+86rWt"

	std::wstring string_to_encodeW = L"대한민국";
	std::string string_to_encodeA = "대한민국";

	std::wstring wide_str;
	std::string utf8_str;
	std::string base64_str;

	// base 64 encode
	//
	// #1) multibyte -> ucs16 -> utf8 -> base64 순서로...
	// #2) ucs16 -> utf8 -> base64
	wide_str = MbsToWcsEx(string_to_encodeA.c_str());
	utf8_str = WcsToMbsUTF8Ex(wide_str.c_str());
	base64_str = base64_encode((unsigned char*)utf8_str.c_str(), (int)utf8_str.size());
	if (0 != base64_str.compare(_base64_encoded)) return false;

	wide_str = string_to_encodeW;
	utf8_str = WcsToMbsUTF8Ex(wide_str.c_str());
	base64_str = base64_encode((unsigned char*)utf8_str.c_str(), (int)utf8_str.size());
	if (0 != base64_str.compare(_base64_encoded)) return false;

	// base64 decode
	std::string f = base64_decode(_base64_encoded);
	wide_str = Utf8MbsToWcsEx(f.c_str());
	if (0 != wide_str.compare(string_to_encodeW.c_str())) return false;

	return true;
}

/**
 * @brief
**/
bool test_random()
{
	int var = rand() % 1000 + 1;
    log_info "var = %d", var log_end;
	return true;
}

/**
 * @brief
**/
bool test_ip_mac()
{
	std::wstring host_name;
	std::list<std::string> ip_list;

	log_info "representative ip v4=%s",
		get_representative_ip_v4().c_str()
		log_end;

	_ASSERTE(true == get_host_name(host_name));
	_ASSERTE(true == get_ip_list_v4(ip_list));

	log_info "host_name = %ws", host_name.c_str() log_end
	std::for_each(
        ip_list.begin(),
        ip_list.end(),
		[](std::string& ip)
		{
			log_info "ip=%s, mac=%s",
				ip.c_str(),
				get_mac_by_ip_v4(ip.c_str()).c_str()
				log_end
		});


	return true;
}

/// @brief
bool test_ip_to_str()
{
	const wchar_t* ip_str = L"1.2.3.4";

    uint32_t addr = { 0 };
    if (true != str_to_ipv4(ip_str, addr)) return false;
    log_info "ip = %ws -> %lu", ip_str, addr log_end;
    log_info "ip = %lu -> %s", addr, ipv4_to_str(addr).c_str() log_end;
	
	in_addr inaddr;
    inaddr.S_un.S_addr = 0x0100007f;
    log_info "ip = %lu -> %s", inaddr.S_un.S_addr, ipv4_to_str(inaddr).c_str() log_end;

	const wchar_t* str_LLMSR = L"224.0.0.252";
	uint32_t ip_llmnr = 0;
	_ASSERTE(true == str_to_ipv4(str_LLMSR, ip_llmnr));
	uint16_t port_llmnr = 5355;
	log_info "ip=%ws -> 0x%08x, port=%u(0x%04x) -> 0x%04x", 
		str_LLMSR,
		ip_llmnr,
		port_llmnr, port_llmnr, 
		swap_endian_16(port_llmnr) 
		log_end;
    return true;
}

/// @brief
bool
split_string(
	_In_ const char* str,
	_In_ const char* seps,
	_Out_ std::vector<std::string>& tokens
	)
{
#define max_str_len     2048

    _ASSERTE(NULL != str);
    if (NULL == str) return false;

    tokens.clear();

    // strtok_s() modifies the `str` buffer.
    // so we should make copy.
    size_t len = strlen(str);
    if (max_str_len <= len + sizeof(char))
    {
        return false;
    }

    char_ptr buf((char*)malloc(len + sizeof(char)), [](char* p) {
		if (nullptr != p)
		{
			free(p);
		}
	});
    if (NULL == buf.get())
    {
        return false;
    }

    RtlCopyMemory(buf.get(), str, len);
    buf.get()[len] = 0x00;

    char* next_token = NULL;
    char* token = strtok_s(buf.get(), seps, &next_token);
    while (NULL != token)
    {
        tokens.push_back(token);
        token = strtok_s(NULL, seps, &next_token);
    }

    return true;
}

bool test_strtok()
{
    char string1[] = "A string\tof ,,tokens\nand some  more tokens";
    char string2[] = "Another string\n\tparsed at the same time.";
    char seps[] = " ,\t\n";

    std::vector<std::string> tokens1;
    std::vector<std::string> tokens2;

	//
    //	Establish string and get the first token:
	//
    if (false == split_string(string1, seps, tokens1) ||
        false == split_string(string2, seps, tokens2))
    {
        return false;
    }

	log_info "tokens1 : %s\n", string1 log_end;
    for (auto& token: tokens1)
    {
		log_info "\t%s", token.c_str() log_end;
    }
	log_info "\n" log_end;


	log_info "tokens2 : %s\n", string2 log_end;
    for (auto& token : tokens2)
    {
		log_info "\t%s", token.c_str() log_end;
    }
	log_info "\n" log_end;

    return true;
}

bool test_split_stringw()
{
#define _str_aa "AhnLab, Inc."
#define _str_ba "Somma, Inc."
#define _str_sepa "|"
#define _stra _str_aa#_str_sepa#_str_ba

#define _str_aw L"AhnLab, Inc."
#define _str_bw L"Somma, Inc."
#define _str_sepw L"|"
#define _strw _str_aw _str_sepw _str_bw 
	
	{
		std::list<std::wstring> ltokens = split_string_w(_strw, _str_sepw, true);
		_ASSERTE(!ltokens.empty());
		std::vector<std::wstring> tokens(ltokens.cbegin(), ltokens.cend());
		_ASSERTE(tokens[0] == _str_aw);
		_ASSERTE(tokens[1] == _str_bw);
	}
	
	{
		std::list<std::wstring> ltokens = split_string_w(_null_stringw, L"|", true);		
		_ASSERTE(ltokens.empty());
	}

	return true;
}

/// @brief	c:\temp\dbg			X
///			c:\temp\dbg\		O
///			c:\temp\dbg\*		O
///			c:\temp\dbg\*.*		O
///			c:\temp\dbg\*.exe	O
///			c:\temp\dbg\*.txt	O
bool WINAPI ffcb(_In_ DWORD_PTR tag, _In_ const wchar_t* path)
{
	std::list<std::wstring>* files = (std::list<std::wstring>*)tag;
	files->push_back(path);
	return true;
}

bool test_find_files()
{
	//
	//	테스트용 디렉토리/파일 생성
	//
	{
		if (true == is_file_existsW(L"c:\\temp\\dbg"))
		{
			if (!WUDeleteDirectoryW(L"c:\\temp\\dbg"))
			{
				return false;
			}
		}

		if (true != WUCreateDirectory(L"c:\\temp\\dbg"))
		{
			return false;
		}

		HANDLE h = open_file_to_write(L"c:\\temp\\dbg\\1111.txt");
		if (INVALID_HANDLE_VALUE == h)
			return false;
		else
			CloseHandle(h);

		h = open_file_to_write(L"c:\\temp\\dbg\\1112.txt");
		if (INVALID_HANDLE_VALUE == h)
			return false;
		else
			CloseHandle(h);


		h = open_file_to_write(L"c:\\temp\\dbg\\1111.exe");
		if (INVALID_HANDLE_VALUE == h)
			return false;
		else
			CloseHandle(h);

		h = open_file_to_write(L"c:\\temp\\dbg\\1111.dll");
		if (INVALID_HANDLE_VALUE == h)
			return false;
		else
			CloseHandle(h);

		h = open_file_to_write(L"c:\\temp\\dbg\\1111");
		if (INVALID_HANDLE_VALUE == h)
			return false;
		else
			CloseHandle(h);
	}


	typedef struct root_and_count
	{
		wchar_t* root_path;
		size_t count;
	} *proot_and_count;

	root_and_count roots[] = {
		{ L"c:\\temp\\dbg\\1112.txt", 1 },
		{ L"c:\\temp\\dbg\\1111.*", 4 },
		{ L"c:\\temp\\dbg\\1111", 1 },
		{L"c:\\temp\\dbg", 5},
		{ L"c:\\temp\\dbg\\", 5},
		{ L"c:\\temp\\dbg\\*", 5 },
		{ L"c:\\temp\\dbg\\*.*", 5},
		{ L"c:\\temp\\dbg\\*.exe", 1},
		{ L"c:\\temp\\dbg\\*.txt", 2}
	};

	for (int i = 0; i < sizeof(roots) / sizeof(root_and_count); ++i)
	{
		std::list<std::wstring> files;
		_ASSERTE(true == find_files(roots[i].root_path,
									reinterpret_cast<DWORD_PTR>(&files),
									false,
									ffcb));
		_ASSERTE(roots[i].count == files.size());

		std::wstringstream strm;
		for (const auto& file: files)
		{
			strm << file << std::endl;
		}
		log_info "root=%ws\n%ws", roots[i].root_path, strm.str().c_str() log_end;
	}

	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_get_filepath_by_handle()
{
	typedef boost::shared_ptr< boost::remove_pointer<HANDLE>::type > shared_file_handle;
	shared_file_handle file_handle(
							open_file_to_read(L"c:\\windows\\system32\\drivers\\etc\\hosts"),
							CloseHandle
							);
	if(INVALID_HANDLE_VALUE == file_handle.get()) return false;
	std::wstring file_path;
	bool ret = get_filepath_by_handle(file_handle.get(), file_path);
	if (true == ret)
	{
		log_dbg "file path = %s", file_path.c_str() log_end
	}

	return ret;
}


/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_nt_name_to_dos_name()
{
	WCHAR*	nt_name = L"\\Device\\HarddiskVolume3\\Windows\\System32\\drivers\\etc\\hosts";
	std::wstring dos_name;

	bool ret = nt_name_to_dos_name(nt_name, dos_name);
	if (!ret || dos_name != L"C:\\Windows\\System32\\drivers\\etc\\hosts")
	{
		return false;
	}
		
	log_dbg
		"nt_name=%ws -> dos_name=%ws",
		nt_name,
		dos_name.c_str()
	log_end
	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_query_dos_device()
{
	wchar_t* dos_device = L"c:";
	std::wstring nt_device;

	bool ret = query_dos_device(dos_device, nt_device);
	if (true == ret)
	{
		log_dbg
			"dos_device( %S ) -> nt_device ( %S )",
			dos_device,
			nt_device.c_str()
		log_end
	}

	return ret;
}

/**
	* @brief
	* @param
	* @see
	* @remarks
	* @code
	* @endcode
	* @return
**/
bool test_bin_to_hex()
{
	/*
	01003689 > $ E8 C5F9FFFF    CALL notepad.01003053
	0100368E   . 6A 58          PUSH 58
	01003690   . 68 A0370001    PUSH notepad.010037A0
	01003695   . E8 72040000    CALL notepad.01003B0C
	0100369A   . 33DB           XOR EBX,EBX
	0100369C   . 895D E4        MOV DWORD PTR SS:[EBP-1C],EBX
	0100369F   . 895D FC        MOV DWORD PTR SS:[EBP-4],EBX
	010036A2   . 8D45 98        LEA EAX,DWORD PTR SS:[EBP-68]
	010036A5   . 50             PUSH EAX                                 ; /pStartupinfo
	010036A6   . FF15 FC100001  CALL DWORD PTR DS:[<&KERNEL32.GetStartup>; \GetStartupInfoA
	=>
	E8C5F9FFFF6A5868A0370001E87204000033DB895DE4895DFC8D459850FF15FC100001
	*/
	const char* orgau = "E8C5F9FFFF6A5868A0370001E87204000033DB895DE4895DFC8D459850FF15FC100001";
	const char* orgal = "e8c5f9ffff6a5868a0370001e87204000033db895de4895dfc8d459850ff15fc100001";
	const wchar_t* orgwu = L"E8C5F9FFFF6A5868A0370001E87204000033DB895DE4895DFC8D459850FF15FC100001";
	const wchar_t* orgwl = L"e8c5f9ffff6a5868a0370001e87204000033db895de4895dfc8d459850ff15fc100001";

	UINT8 code[] = {
					0xE8, 0xC5, 0xF9, 0xFF,
					0xFF, 0x6A, 0x58, 0x68,
					0xA0, 0x37, 0x00, 0x01,
					0xE8, 0x72, 0x04, 0x00,
					0x00, 0x33, 0xDB, 0x89,
					0x5D, 0xE4, 0x89, 0x5D,
					0xFC, 0x8D, 0x45, 0x98,
					0x50, 0xFF, 0x15, 0xFC,
					0x10, 0x00, 0x01
					};

	/*std::string hexa;
	if (true != bin_to_hexa(sizeof(code), code, true, hexa)) return false;
	if (0 != hexa.compare(orgau)) return false;

	if (true != bin_to_hexa(sizeof(code), code, false, hexa)) return false;
	if (0 != hexa.compare(orgal)) return false;

	std::wstring hexw;
	if (true != bin_to_hexw(sizeof(code), code, true, hexw)) return false;
	if (0 != hexw.compare(orgwu)) return false;

	if (true != bin_to_hexw(sizeof(code), code, false, hexw)) return false;
	if (0 != hexw.compare(orgwl)) return false;

	*/
	std::string hexa;
	std::string hexa_fast;
	StopWatch sw; sw.Start();
	if (true != bin_to_hexa(sizeof(code), code, true, hexa)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexa()", sw.GetDurationMilliSecond() log_end;

	sw.Start();
	if (true != bin_to_hexa_fast(sizeof(code), code, true, hexa_fast)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexa_fast()", sw.GetDurationMilliSecond() log_end;

	if (0 != hexa.compare(orgau)) return false;
	if (0 != hexa_fast.compare(orgau)) return false;

	sw.Start();
	if (true != bin_to_hexa(sizeof(code), code, false, hexa)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexa()", sw.GetDurationMilliSecond() log_end;

	sw.Start();
	if (true != bin_to_hexa_fast(sizeof(code), code, false, hexa_fast)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexa_fast()", sw.GetDurationMilliSecond() log_end;

	if (0 != hexa.compare(orgal)) return false;
	if (0 != hexa_fast.compare(orgal)) return false;





	std::wstring hexw;
	std::wstring hexw_fast;
	sw.Start();
	if (true != bin_to_hexw(sizeof(code), code, true, hexw)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexw()", sw.GetDurationMilliSecond() log_end;

	sw.Start();
	if (true != bin_to_hexw_fast(sizeof(code), code, true, hexw_fast)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexw_fast()", sw.GetDurationMilliSecond() log_end;

	if (0 != hexw.compare(orgwu)) return false;
	if (0 != hexw_fast.compare(orgwu)) return false;

	sw.Start();
	if (true != bin_to_hexw(sizeof(code), code, false, hexw)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexw()", sw.GetDurationMilliSecond() log_end;

	sw.Start();
	if (true != bin_to_hexw_fast(sizeof(code), code, false, hexw_fast)) return false;
	sw.Stop();
	log_info "%f, bin_to_hexw_fast()", sw.GetDurationMilliSecond() log_end;

	if (0 != hexw.compare(orgwl)) return false;
	if (0 != hexw_fast.compare(orgwl)) return false;




	return true;
}

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
// The str_to_xxx functions are deprecated; this test still checks them.
#pragma warning(push)
#pragma warning(disable: 4996)
bool test_str_to_xxx()
{
	INT32	int32 = 0;
	UINT32	uint32 = 0;
	INT64	int64 = 0;
	UINT64	uint64 = 0;


	//>
	//> str_to_int32()
	//>
	if (true != str_to_int32("-1", int32)) return false;
	if (-1 != int32) return false;

	// NULL
	if (false != str_to_int32(NULL, int32)) return false;

	// invalid str = return true & 0
	if (true != str_to_int32("invalid str", int32)) return false;
	if (0 != int32) return false;

	// -0
	if (true != str_to_int32("-0", int32)) return false;
	if (0 != int32) return false;

	// INT_MAX + 1
	if (false != str_to_int32("2147483648", int32)) return false;

	// INT_MIN -1 => (-2147483647 - 1) -1 = -2147483649
	if (false != str_to_int32("-2147483649", int32)) return false;



	//>
	//> str_to_uint32()
	//>

	if (true != str_to_uint32("101010", uint32)) return false;
	if (101010 != uint32) return false;

	// -1
	if (false != str_to_uint32("-1", uint32)) return false;

	// NULL
	if (false != str_to_uint32(NULL, uint32)) return false;

	// invalid str = return true & 0
	if (true != str_to_uint32("invalid str", uint32)) return false;
	if (0 != uint32) return false;

	// UINT_MAX + 1
	if (false != str_to_uint32("4294967296", uint32)) return false;




	//>
	//> str_to_int64()
	//>

	if (true != str_to_int64("-1", int64)) return false;
	if (-1 != int64) return false;

	// NULL
	if (false != str_to_int64(NULL, int64)) return false;

	// invalid str = return true & 0
	if (true != str_to_int64("invalid str", int64)) return false;
	if (0 != int64) return false;

	// -0
	if (true != str_to_int64("-0", int64)) return false;
	if (0 != int64) return false;

	//INT64_MAX (9223372036854775807) + 1 = ffffffff`ffffffff
	if (false != str_to_int64("9223372036854775808", int64)) return false;

	//INT64_MIN (-9223372036854775807 -1) -1 = 9223372036854775809
	if (false != str_to_int64("-9223372036854775809", int64)) return false;



	//>
	//> str_to_uint64()
	//>

	if (false != str_to_uint64("-1", uint64)) return false;

	// NULL
	if (false != str_to_uint64(NULL, uint64)) return false;

	// invalid str = return true & 0
	if (true != str_to_uint64("invalid str", uint64)) return false;
	if (0 != uint64) return false;

	// UINT64_MAX (0xffffffff`ffffffff) + X
	if (false != str_to_uint64("9999999223372036854775807", uint64)) return false;


	return true;
}
#pragma warning(pop)

/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
bool test_set_get_file_position()
{
	std::wstringstream test_file;
	test_file << get_current_module_dirEx() << L"\\testfile.dat";
	HANDLE file_handle = open_file_to_write(test_file.str().c_str());
	if (INVALID_HANDLE_VALUE == file_handle) return false;

	do
	{
		DWORD bytes_written = 0;
		for (int i = 0; i < 254; ++i)
		{
			if (!WriteFile(file_handle,
						   &i,
						   1,
						   &bytes_written,
						   NULL))
			{
				break;
			}
		}

		int64_t pos = 0;
		int64_t new_pos = 0;

		// get file position
		if (true != get_file_position(file_handle, pos)) break;
		if (254 != pos) break;

		// set file position
		pos = 128;
		if (true != set_file_position(file_handle, pos, &new_pos)) break;
		if (true != get_file_position(file_handle, pos)) break;

		if (128 != pos) break;

	} while (false);

	CloseHandle(file_handle);
	_ASSERTE(DeleteFileW(test_file.str().c_str()));

	return true;

}

/**
 * @brief
**/
bool test_get_module_path()
{
	std::wstring module_path;
	if (true != get_module_path(L"ntdll.dll", module_path)) return false;

	to_lower_string(module_path);
	if (0 != module_path.compare(L"c:\\windows\\system32\\ntdll.dll")) return false;
	return true;
}

/**
 * @brief
**/
bool test_dump_memory()
{
	unsigned char buf[512] = {0};
	RtlCopyMemory(buf, GetModuleHandle(NULL), 128);

	auto dump = dump_memory(0, buf, 6);
	for (const auto& its: dump)
	{
		log_info "%s", its.c_str() log_end
	}

	dump.clear();
	dump = dump_memory(0, buf, 132);
	for (const auto& its : dump)
	{
		log_info "%s", its.c_str() log_end

	}
	return true;
}

/// bin_to_str() 과 달리 strm 을 통해서 문자열을 변환
std::string bin_to_str2(_In_ size_t size, _In_ const char* buf)
{
	_ASSERTE(size > 0);
	_ASSERTE(nullptr != buf);
	if (nullptr == buf || !(size > 0)) return _null_stringa;

	bool crlf_seen = false;
	std::stringstream strm;
	for (size_t pos = 0; pos < size; ++pos)
	{
		uint8_t v = (uint8_t)(buf[pos]);
		if (v >= 0x20 && v < 0x7F)
		{
			strm << buf[pos];
			crlf_seen = false;
		}
		else if (v == 0x0a || v == 0x0d)  // LF, CR
		{
			if (!crlf_seen)
			{
				strm << '\n';
				crlf_seen = true;	// LF, CR 쪼개서 \n 이 두번들어가지 않도록 
			}
		}
		else
		{
			strm << '.';
			crlf_seen = false;
		}
	}

	return strm.str();
}

/// @brief	bin_to_stra() 나 bin_to_str2() 나 크게 성능차이는 거의 없다. 쓸떼없는 짓했음
bool test_bin_to_str()
{
	//
	//	Test 1 : 출력가능한 문자열이 많은 경우
	//
	//std::wstringstream strmw;
	//strmw << L"c:\\work.monster\\_MyLib\\src\\win32Utils.cpp";
	//handle_ptr handle(open_file_to_read(strmw.str().c_str()),
	//				  [](HANDLE h) 
	//{

	//	if (INVALID_HANDLE_VALUE != h) 
	//		CloseHandle(h);
	//});
	//if (INVALID_HANDLE_VALUE == handle.get()) return false;

	//DWORD cb_read;
	//char* text[40960];
	//if (!ReadFile(handle.get(), text, sizeof(text), &cb_read, nullptr)) return false;

	//
	//	Test 2 : 비교적 출력하기 어려운 프로세스 메모리 영역 변환
	//
	char* text = (char*)GetModuleHandleW(nullptr);


	//
	//	bin_to_str()
	//
	size_t len = 40960, itcount=120;
	std::stringstream strm;
	std::string str;
	StopWatch sw;
	float t1 = 0, t2 = 0, delta = 0;

	for (int i = 0; i < itcount; ++i)
	{
		sw.Start();
		str = bin_to_str2(len, (char*)text);
		sw.Stop();
		t2 += sw.GetDurationMilliSecond();

		sw.Start();
		str = bin_to_stra(len, (char*)text);
		sw.Stop();
		t1 += sw.GetDurationMilliSecond();
	}

	delta = (t1 / itcount) - (t2 / itcount);
	log_info
		"bin_to_stra() %s bin_to_str2(), delta=%f (%f -- %f)",
		delta > 0 ? ">" : "<",
		delta, 
		t1, 
		t2
		log_end;

	return true;
}

/**
 * @brief
**/
bool test_get_environment_value()
{
	wchar_t* env_variables[] =
	{
		L"%homepath%",
		L"%temp%",
		L"%username%",
		L"invalid_variable"
	};

	std::wstring env_value;
	for(int i = 0; i < sizeof(env_variables) / sizeof(wchar_t*); ++i)
	{
		if (true != get_environment_value(env_variables[i], env_value))
			return false;
		else
			log_dbg "%ws = %ws", env_variables[i], env_value.c_str() log_end
	}

	return true;
}
/**
 * @brief 시스템의 계정 정보를 읽어 오는 테스트
**/
bool test_get_account_infos()
{
	std::list<paccount> accounts;
	_ASSERTE(true == get_account_infos(accounts));

	_ASSERTE(1 < accounts.size());

	for (auto& account : accounts)
	{
		FILETIME logon_filetime = unixtime_to_filetime(account->last_logon_timestamp());
		std::wstring last_logon_kst = MbsToWcsEx(file_time_to_str(&logon_filetime, true, false).c_str());
		log_info
			"name(%ws) : sid(%ws) priv(%ws) attrib(%d) last_logon(%ws) log_on_count(%u) last_password_change(%u)",
			account->name().c_str(),
			account->sid().c_str(),
			account->privilege(),
			account->flags(),
			last_logon_kst.c_str(),
			account->num_logons(),
			account->password_age()
			log_end;

		delete account; account = nullptr;
	}

	accounts.clear();

	return true;
}

/**
 * @brief
**/
bool test_get_installed_programs()
{
	std::list<pprogram> softwares;
	_ASSERTE(true == get_installed_programs(softwares));

	for (auto& software : softwares)
	{
		log_info
			"product code: %ws, name(%ws)-vender(%ws)-version(%ws)",
			software->id(),
			software->name(),
			software->vendor(),
			software->version()
			log_end;
		delete software;
	}

	return true;
}

/**
 * @brief
 **/
bool test_get_file_company_name()
{
	std::wstring company_name;
	_ASSERTE(true == get_file_company_name(L"C:\\Windows\\System32\\notepad.exe", company_name));
	log_info
		"notepad publisher=%ws",
		company_name.c_str()
		log_end;

	return true;
}

/**
 * @brief
 **/
bool test_get_file_original_name()
{
	std::wstring original_name;
	_ASSERTE(true == get_file_original_name(L"C:\\Windows\\System32\\notepad.exe", original_name));
	log_info
		"notepad original_name=%ws",
		original_name.c_str()
		log_end;

	return true;
}

/// @brief	
bool test_generate_random_string()
{
	_mem_check_begin
	{
		{
			for (int i = 0; i < 12; ++i)
			{
				size_t len = (size_t)get_random_int(4, 64);
				std::string rs = generate_random_string(len);
				_ASSERTE(rs.size() == len);
				log_info "random string=%s", rs.c_str() log_end;
			}
		}
		
		{
			for (int i = 0; i < 12; ++i)
			{
				size_t len = (size_t)get_random_int(4, 64);
				std::wstring wrs = generate_random_stringw(len);
				_ASSERTE(wrs.size() == len);
				log_info "random string=%ws", wrs.c_str() log_end;
			}
		}

	}
	_mem_check_end;

	return true;
}

/// @brief	
bool test_bit_check_set_clear()
{
	// hex: AF7
	// bin: 0000 0000 0000 0000 0000 1010 1111 0111
	const uint32_t cv = 0xaf7;

	uint32_t v = cv;

	// 최 하위 비트 Clear
	// hex: AF6
	// bin: 0000 0000 0000 0000 0000 1010 1111 0110
	//                                            ^
	_clear_bit(v, 0);
	_ASSERTE(!_check_bit(v, 0));
	_ASSERTE(v == 0xaf6);


	// 최 상위 비트 Set
	// hex: 80000AF6
	// dec: 35574
	// bin: 1000 0000 0000 0000 0000 1010 1111 0110
	//      ^
	_set_bit(v, 31);
	_ASSERTE(_check_bit(v, 31));
	_ASSERTE(v == 0x80000AF6);

	// 16 번째 비트 Set
	// hex: 80010AF6
	// bin: 1000 0000 0000 0001 0000 1010 1111 0110
	//                        ^        
	_set_bit(v, 16);
	_ASSERTE(_check_bit(v, 16));
	_ASSERTE(v == 0x80010AF6);

	// 16 번째 비트 Clear
	// hex: 80000AF6
	// bin: 1000 0000 0000 0000 0000 1010 1111 0110
	//                        ^        
	_clear_bit(v, 16);
	_ASSERTE(!_check_bit(v, 16));
	_ASSERTE(v == 0x80000AF6);


	// 최 상위 비트 Clear
	// hex: AF6
	// bin: 0000 0000 0000 0000 0000 1010 1111 0110
	//      ^        
	_clear_bit(v, 31);
	_ASSERTE(!_check_bit(v, 31));
	_ASSERTE(v == 0xAF6);

	return true;
}

/// @brief	
bool test_file_time_stuff()
{
	//
	//	UTC 00:00 에서 몇시간 지났는지 알아내기
	//
	SYSTEMTIME utc_now;
	GetSystemTime(&utc_now);
	uint16_t hours_passed = utc_now.wHour;

	// YYYYMMDD hh:mm:ss 문자열 생성
	std::wstringstream wss;
	wss << std::setfill(L'0')
		<< std::setw(4) << utc_now.wYear
		<< std::setw(2) << utc_now.wMonth
		<< std::setw(2) << utc_now.wDay
		<< L"  "
		<< std::setw(2) << utc_now.wHour << L":"
		<< std::setw(2) << utc_now.wMinute << L":"
		<< std::setw(2) << utc_now.wSecond;

	log_info 
		"%u hours passed from 00:00(UTC), str=%ws", 
		hours_passed,
		wss.str().c_str() 
		log_end;
	return true;
}

/**
 * @brief
**/
bool test_rc4_encrypt()
{
	const char* key = "coresecurity";
	const char plain[] = "abcdefghijklmnop1234567890!@#$%^&*()가나다라마바사아자차카타파하";
	uint8_t enc[1024] = {0};
	uint8_t dec[1024] = {0};
	rc4_state ctx={0};

	// encrypt
	rc4_init(&ctx, (uint8_t*)key, (int)strlen(key));
	rc4_crypt(&ctx, (uint8_t*)plain, enc, (int)sizeof(enc));

	// decrypt
	rc4_init(&ctx, (uint8_t*)key, (int)strlen(key));
	rc4_crypt(&ctx, enc, dec, (int)sizeof(dec));

	// compare
	if (0 != memcmp(dec, plain, (int)strlen(plain))) return false;

	return true;
}

// md5.cpp
bool test_md5_sha2()
{
    MD5_CTX ctx_md5 = { 0 };
    sha256_ctx ctx_sha2 = { 0 };

    uint8_t md5[16] = { 0 };
    uint8_t sha2[32] = { 0 };

    const uint32_t read_buffer_size = 4096;
    uint8_t read_buffer[read_buffer_size];


    wchar_t* file_path = L"c:\\windows\\system32\\notepad.exe";

    HANDLE file_handle = CreateFileW(
                            file_path,
                            GENERIC_READ,
                            NULL,
                            NULL,
                            OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL,
                            NULL
                            );
    if (INVALID_HANDLE_VALUE == file_handle)
    {
        return false;
    }

    DWORD ret = SetFilePointer(file_handle, 0, NULL, FILE_BEGIN);
    if (INVALID_SET_FILE_POINTER == ret)
    {
        CloseHandle(file_handle);
        return false;
    }

    MD5Init(&ctx_md5, 0);
    sha256_begin(&ctx_sha2);

    DWORD read = 4096;
    while (read_buffer_size == read)
    {
        if (FALSE == ::ReadFile(
                            file_handle,
                            read_buffer,
                            read_buffer_size,
                            &read,
                            NULL))
        {
            log_err
                "ReadFile( %ws ) failed. gle = %u",
                file_path,
                GetLastError()
            log_end;
            break;
        }

        if (0 != read)
        {
            MD5Update(&ctx_md5, read_buffer, read);
            sha256_hash(read_buffer, read, &ctx_sha2);
        }
    }

    MD5Final(&ctx_md5);

    sha256_end(sha2, &ctx_sha2);
    RtlCopyMemory(md5, ctx_md5.digest, sizeof(md5));

    // hash byte buffer to string...


    CloseHandle(file_handle);
    return true;
}


bool test_enum_physical_drive()
{
    std::vector<uint32_t> disk_numbers;
    bool ret = get_disk_numbers(disk_numbers);
    if (true != ret)
        return false;

    DWORD bytes_returned = 0;

    for (auto& disk_number : disk_numbers)
    {
        std::wstringstream path;
        path << L"\\\\.\\PhysicalDrive" << disk_number;
        //path << L"\\\\.\\PhysicalDrive0"
        HANDLE disk = CreateFileW(
                        path.str().c_str(),
                        GENERIC_READ,
                        FILE_SHARE_READ | FILE_SHARE_WRITE,
                        NULL,
                        OPEN_EXISTING,  // for device or file, only if exists.
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);
        if (INVALID_HANDLE_VALUE != disk)
        {
            uint8_t buf[512] = { 0x00 };
            if (!ReadFile(disk, buf, sizeof(buf), &bytes_returned, NULL))
            {
                log_err "ReadFile( ) failed. gle = %u", GetLastError() log_end;
            }
            else
            {
                auto dumps = dump_memory(0, buf, sizeof(buf));
                for (auto line : dumps)
                {
                    log_info "%s", line.c_str() log_end;
                }
            }
        }
        else
        {
            log_err
                "CreateFile( %ws ) failed. gle = %u",
                path.str().c_str(),
                GetLastError()
            log_end;
        }

    }

    return true;
}


bool test_get_disk_volume_info()
{
    std::vector<uint32_t> disk_numbers;
    bool ret = get_disk_numbers(disk_numbers);
    if (true != ret)
        return false;


    for (auto& disk_number : disk_numbers)
    {
        uint8_t buf[512] = { 0x00 };
        DWORD bytes_returned = 0;
        LARGE_INTEGER li_new_pos = { 0 };
        LARGE_INTEGER li_distance = { 0 };
        disk_volume_info dvi(disk_number);

        if (true != get_disk_volume_info(dvi))
        {
            log_err "get_vbr_offset( disk_number = %u ) failed.", disk_number);
            return false;
        }

        // dump mbr and vbr
        std::wstringstream path;
        path << L"\\\\.\\PhysicalDrive" << dvi._disk_number;
        HANDLE disk = CreateFileW(
                            path.str().c_str(),
                            GENERIC_READ,
                            FILE_SHARE_READ | FILE_SHARE_WRITE,
                            NULL,
                            OPEN_EXISTING,  // for device or file, only if exists.
                            FILE_ATTRIBUTE_NORMAL,
                            NULL);
        if (INVALID_HANDLE_VALUE == disk)
        {
            log_err
                "CreateFile( %ws ) failed. gle = %u",
                path.str().c_str(),
                GetLastError());
            return false;
        }
		handle_ptr handle_guard(disk, [](HANDLE h) {CloseHandle(h);});

        // dump MBR
        li_distance.QuadPart = 0;
        if (!SetFilePointerEx(disk, li_distance, &li_new_pos, FILE_BEGIN))
        {
            log_err
                "SetFilePointerEx() failed, gle = %u", GetLastError()
                log_end;
            break;
        }

        if (!ReadFile(disk, buf, sizeof(buf), &bytes_returned, NULL))
        {
            log_err "ReadFile( ) failed. gle = %u", GetLastError() log_end;
        }
        else
        {
            auto dump = dump_memory(0, buf, sizeof(buf));
            log_info "[*] MBR" log_end
            for (auto& line : dump)
            {
                log_info "%s", line.c_str() log_end
            }
        }

        // dump VBRs
        for (auto& vbr_info : dvi._vbrs)
        {
            if (true != vbr_info.recognized) { continue; }

            li_distance = vbr_info.offset;
            if (!SetFilePointerEx(disk, li_distance, &li_new_pos, FILE_BEGIN))
            {
                log_err
                    "SetFilePointerEx() failed, gle = %u", GetLastError()
                    log_end;
                break;
            }

            if (!ReadFile(disk, buf, sizeof(buf), &bytes_returned, NULL))
            {
                log_err "ReadFile( ) failed. gle = %u", GetLastError() log_end;
            }
            else
            {
                log_info "[*] VBR" log_end
                auto dump = dump_memory(0, buf, sizeof(buf));
                for (auto& line : dump)
                {
                    log_info "%s", line.c_str() log_end
                }
            }
        }
    }

    return true;
}

/// @brief
bool test_dump_xxx()
{
    dump_all_disk_drive_layout();
    //dump_boot_area();
    return true;
}

/// @brief
bool test_write_mbr_vbr()
{
    log_err
        "This test writes MBR and VBR, may cause serious system damage. really want to do this? ok~"
        log_end
    _pause;

    ///
    /// buf 와 offset 이 512 (섹터 사이즈)로 align 되어있지 않으면
    /// Read/WriteFile 함수에서 에러 (87) 발생함
    /// 나중에 한번 확인해봐
    ///
    uint8_t buf_read[512] = { 0x00 };
    uint8_t buf_write[512] = { 0x41 };

    std::vector<uint32_t> disk_numbers;
    bool ret = get_disk_numbers(disk_numbers);
    if (true != ret)
    {
        log_err "get_disk_numbers() failed." log_end;
        return false;
    }

    for (auto& disk_number : disk_numbers)
    {
        disk_volume_info dvi(disk_number);

        if (true != get_disk_volume_info(dvi))
        {
            log_err "get_vbr_offset( disk_number = %u ) failed.", disk_number);
            return false;
        }

        // writes mbr and vbr
        std::wstringstream path;
        path << L"\\\\.\\PhysicalDrive" << dvi._disk_number;
        HANDLE disk = CreateFileW(
                            path.str().c_str(),
                            GENERIC_READ | GENERIC_WRITE,
                            FILE_SHARE_READ | FILE_SHARE_WRITE,
                            NULL,
                            OPEN_EXISTING,  // for device or file, only if exists.
                            FILE_ATTRIBUTE_NORMAL,
                            NULL);
        if (INVALID_HANDLE_VALUE == disk)
        {
            log_err
                "CreateFile( %ws ) failed. gle = %u",
                path.str().c_str(),
                GetLastError());
            return false;
        }
        handle_ptr handle_guard(disk, [](HANDLE h) {CloseHandle(h);});

        // #1 write mbr - backup
        if (true != read_file_offset(disk, 0, buf_read, sizeof(buf_read)))
        {
            log_err "read_file_offset() failed" log_end;
        }

        log_info "[*] %uth disk MBR - before write", disk_number log_end;
        dump_file_offset(disk, 0, sizeof(buf_read));

        // #2 write mbr - write
        if (true != write_file_offset(disk, 0, buf_write, sizeof(buf_write)))
        {
            log_err "write_file_offset(mbr) failed." log_end;
            return false;
        }
        log_info "[*] %uth disk MBR - after write", disk_number log_end;
        dump_file_offset(disk, 0, sizeof(buf_read));

        // #3 write mbr - restore
        if (true != write_file_offset(disk, 0, buf_read, sizeof(buf_read)))
        {
            log_err "write_file_offset(mbr) failed. (restore failed)" log_end;
            return false;
        }

        // dump VBRs
        uint32_t ix = 0;
        for (auto& vbr_info : dvi._vbrs)
        {
            if (true != vbr_info.recognized) { continue; }

            // #1 write vbr - backup
            if (true != read_file_offset(disk, vbr_info.offset.QuadPart, buf_read, sizeof(buf_read)))
            {
                log_err "read_file_offset() failed" log_end;
            }

            log_info "[*] %uth disk, %uth VBR - before write", disk_number, ix log_end;
            dump_file_offset(disk, vbr_info.offset.QuadPart, sizeof(buf_read));

            // #2 write vbr - write
            if (true != write_file_offset(disk, vbr_info.offset.QuadPart, buf_write, sizeof(buf_write)))
            {
                log_err "write_file_offset(mbr) failed." log_end;
                return false;
            }
            log_info "[*] %uth disk, %uth VBR - after write", disk_number, ix log_end;
            dump_file_offset(disk, vbr_info.offset.QuadPart, sizeof(buf_read));

            // #3 write vbr - restore
            if (true != write_file_offset(disk, vbr_info.offset.QuadPart, buf_read, sizeof(buf_read)))
            {
                log_err "write_file_offset(mbr) failed. (restore failed)" log_end;
                return false;
            }

            ++ix;
        }
    }

    return true;
}


bool read_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint8_t* buf, _In_ uint32_t size)
{
    _ASSERTE(0 == offset % 512);
    _ASSERTE(0 == size % 512);

    DWORD bytes_rw = 0;
    LARGE_INTEGER li_new_pos = { 0 };
    LARGE_INTEGER li_distance = { 0 };
    li_distance.QuadPart = offset;

    if (!SetFilePointerEx(file_handle, li_distance, &li_new_pos, FILE_BEGIN))
    {
        log_err
            "SetFilePointerEx() failed, gle = %u", GetLastError()
            log_end;
        return false;
    }

    RtlZeroMemory(buf, size);
    if (!ReadFile(file_handle, buf, size, &bytes_rw, NULL))
    {
        log_err "ReadFile( ) failed. gle = %u", GetLastError() log_end;
        return false;
    }

    return true;
}

bool write_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint8_t* buf, _In_ uint32_t size)
{
    _ASSERTE(0 == offset % 512);
    _ASSERTE(0 == size % 512);

    DWORD bytes_rw = 0;
    LARGE_INTEGER li_new_pos = { 0 };
    LARGE_INTEGER li_distance = { 0 };
    li_distance.QuadPart = offset;

    if (!SetFilePointerEx(file_handle, li_distance, &li_new_pos, FILE_BEGIN))
    {
        log_err
            "SetFilePointerEx() failed, gle = %u", GetLastError()
            log_end;
        return false;
    }

    if (!WriteFile(file_handle, buf, size, &bytes_rw, NULL))
    {
        log_err
            "WriteFile() failed. gle = %u", GetLastError()
            );
        return false;
    }

    return true;
}

void dump_file_offset(_In_ HANDLE file_handle, _In_ uint64_t offset, _In_ uint32_t size)
{
    uint8_t buf[512] = { 0 };

    _ASSERTE(size <= sizeof(buf));

    if (true != read_file_offset(file_handle, offset, buf, size))
    {
        log_err "read_file_offset() failed." log_end;
        return;
    }

	auto dump = dump_memory(0, buf, size);
    for (const auto& line : dump)
    {
        log_info "%s", line.c_str() log_end
    }
}

bool test_rstrnicmp()
{
    if (!rstrnicmp(L"abcdef.123", L"123")) return false;
    if (rstrnicmp(L"aaa.def", L"xx")) return false;
    if (rstrnicmp(L"aaa.def", L"xx")) return false;
    if (rstrnicmp(L"aaa.def", L"xxwwwwwwwwwwwww")) return false;
    return true;
}

bool test_device_name_from_nt_name()
{
    std::wstring r = device_name_from_nt_name(L"\\Device\\HarddiskVolume4\\Windows");
    if (r.compare(L"\\Device\\HarddiskVolume4\\") != 0) return false;
    r = device_name_from_nt_name(L"\\Device\\HarddiskVolume4");
    if (r.compare(L"\\Device\\HarddiskVolume4") != 0) return false;
    r = device_name_from_nt_name(L"\\Device\\HarddiskVolume455\\xyz");
    if (r.compare(L"\\Device\\HarddiskVolume455\\") != 0) return false;

    return true;
}

bool test_regexp()
{
    try
    {

        // std::regexp 가 `\` 를 특수문자로 인식, 한번더 escape 하기 때문에
        // `\device` 문자열을 매칭하기 위해서는
        // `\\device` 패턴을 사용해야 한다.
        //
        // c++ 에서도 `\` 를 escape 하므로 결국 `\` 문자를 매칭하기 위해서는
        // `\\\\device` 패턴을 사용해야 한다.
        //
        // c++11 raw string, `LR"( )"` 을 사용하면 c++ 의 escape 를 막을 수 있으니까
        // LR"(\\device)" 패턴을 사용해서 매칭할 수 있다.
        //
        std::wstring str(L"\\device");
        std::wregex exp(L"\\\\device");   // wregex 가 `\` 를 한번씩 더 escape 하므로 `\\` 와 동일
        std::wregex expr(LR"(\\device)");

        std::wsmatch wsm;
        _ASSERTE(true == std::regex_match(str, wsm, exp));  // 정확히 일치하면 매칭
        _ASSERTE(true == std::regex_match(str, wsm, expr)); // 정확히 일치하면 매칭



        //wchar_t* r = LR"(\\device\\mup\\(\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}))";
        //std::wregex exp(r, std::regex_constants::ECMAScript | std::regex_constants::icase);

        //for (auto& s : strs)
        //{
        //    std::wstring ws(s);
        //    std::wsmatch wsm;
        //    if (std::regex_search(ws, wsm, exp))        // sub string 매칭
        //    {
        //        for (size_t i = 0; i < wsm.size(); i++)
        //        {
        //            std::wcout << i << "번째 : " << wsm[i] << std::endl;
        //        }
        //    }
        //}

        //std::wstring str(L"\\device");
        //std::wregex exp(L"\\\\de");   // wregex 가 `\` 를 한번씩 더 escape 하므로 `\\` 와 동일
        //std::wregex expr(LR"(\\de)");
        //
        //std::wsmatch wsm;
        //if (std::regex_search(str, wsm, exp))
        //{
        //    for (size_t i = 0; i < wsm.size(); i++)
        //    {
        //        std::wcout << wsm[i] << std::endl;
        //    }
        //}
    }
    catch (const std::regex_error& e)
    {
        log_err "regex_error caught: %s", e.what() log_end;

        if (e.code() == std::regex_constants::error_brack)
        {
            log_err "The code was error_brack" log_end;
        }
    }

    const wchar_t* strs[] = {
        L"1122",
        L"\\d",
        L"device",
        L"\\device\\mup",
        L"\\Device\\Mup\\192.168.0.197\\sfr002_share\\agent.exe",
        L"\\Device\\Mup\\1.1.1.1\\sfr002_share\\agent.exe",
        L"\\DevicE\\MUP\\192.168.0.197",
        L"\\Device\\Mup\\192.168.0.197\\"
    };




    try
    {
        wchar_t* r = LR"(\\device\\mup\\(\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}))";
        std::wregex exp(r, std::regex_constants::ECMAScript | std::regex_constants::icase);
        for (auto& str : strs)
        {
            std::wcmatch wcm;
            if (std::regex_search(str, wcm, exp))        // sub string 매칭
            {
                _ASSERTE(2 == wcm.size());
                log_info "str=%ws, match=%ws, ip=%ws", str, wcm[0].str().c_str(), wcm[1].str().c_str() log_end;
            }
        }

    }
    catch (const std::regex_error& e)
    {
        log_err "regex_error caught: %s", e.what() log_end;

        if (e.code() == std::regex_constants::error_brack)
        {
            log_err "The code was error_brack" log_end;
        }
    }

    return true;
}


/// @brief  IcmpSendEcho
bool test_ping()
{
    for (int i = 0; i < 10; ++i)
    {
        send_ping(L"8.8.8.8");
    }

    return true;
}

bool test_NameConverter_iterate()
{
	NameConverter nc;
	_ASSERTE(true == nc.load(false));

	uint32_t count = 0;
	_ASSERTE(true == nc.iterate_dos_devices(
		[](_In_ const DosDeviceInfo* ddi, _In_ ULONG_PTR tag)
		{
			if (nullptr == ddi) { return false; }

			uint32_t* count = (uint32_t*)tag;
			++(*count);

			log_info "dos device, %ws (%ws)",
				ddi->_logical_drive.c_str(),
				ddi->_device_name.c_str()
				log_end;
			return true;
		},
		(ULONG_PTR)&count));
	_ASSERTE(count > 0);	// logical driver 가 1개 이상은 반드시 있으므로

	// callback 이 false 를 리턴하면 iterate 를 중지하고, true 를 리턴한다.
	count = 0;
	_ASSERTE(true == nc.iterate_dos_devices(
		[](_In_ const DosDeviceInfo* ddi, _In_ ULONG_PTR tag)
		{
			UNREFERENCED_PARAMETER(ddi);
			UNREFERENCED_PARAMETER(tag);
			return false;
		},
		(ULONG_PTR)&count));
	_ASSERTE(count == 0);

	//_ASSERTE(false == nc.iterate_dos_devices(nullptr, 0));

	return true;
}

bool test_NameConverter_get_canon_name()
{
    //[INFO] \ ? ? \c : \windows\system32\abc.exe->c:\windows\system32\abc.exe
    //[INFO] \Systemroot\abc.exe->C:\WINDOWS\abc.exe
    //[INFO] system32\abc.exe->C:\WINDOWS\system32\abc.exe
    //[INFO] \windows\system32\abc.exe->C:\WINDOWS\system32\abc.exe
    //[INFO] \Device\Mup\1.1.1.1\abc.exe -> \\1.1.1.1\abc.exe
    //[INFO] \Device\Unknown\aaaa.exe -> \Device\Unknown\aaaa.exe
    //[INFO] \device\lanmanredirector\;x:000000000008112d\192.168.153.144\sfr022\ -> \\192.168.153.144\sfr022\
    //[INFO] x:\->x:\
    //[INFO] \Device\Mup\192.168.153.144\sfr022\ -> \\192.168.153.144\sfr022\

	//[INFO] \Device\WebDavRedirector\192.168.0.1\DavWWWRoot\ -> \\192.168.0.1\davwwwroot\
	//[INFO] \Device\Mup\192.168.0.1\ -> \\192.168.0.1\
	//[INFO] \Device\Mup\192.168.0.1\temp.*\ -> \\192.168.0.1\temp.*\
	//[INFO] \Device\Mup\192.168.59.134\ADMIN$\PSEXESVC.EXE -> \\192.168.59.134\admin$\psexesvc.exe
	//[INFO] \Device\Mup\; Csc\.\.\ -> \Device\csc\.\.\
	//[INFO] \Device\Mup\;          WebDavRedirector\ -> \Device\webdavredirector\
	//[INFO] \Device\Mup\; WebDavRedirector\192.168.0.1\DavWWWRoot\ -> \Device\webdavredirector\192.168.0.1\davwwwroot\
	//[INFO] \Device\Mup\; RdpDr\; :1\192.168.59.134\IPC$\ -> \\192.168.59.134\ipc$\
	//[INFO] \Device\Floppy0\temp\123.txt -> \Device\Floppy0\temp\123.txt
	//[INFO] \Device\CdRom0\temp\123.txt -> \Device\CdRom0\temp\123.txt

	struct path_in_out_pair
	{
		bool ret;
		const wchar_t* in;
		const wchar_t* out;
	}
	file_names[] =
	{
		{ true, L"\\??\\c:\\windows\\system32\\abc.exe", L"c:\\windows\\system32\\abc.exe"},
		{ true, L"\\Systemroot\\abc.exe", L"c:\\Windows\\abc.exe"},
		{ true, L"system32\\abc.exe", L"c:\\windows\\system32\\abc.exe"},
		{ true, L"\\Device\\Mup\\1.1.1.1\\abc.exe", L"\\\\1.1.1.1\\abc.exe"},
		{ false, L"\\Device\\Unknown\\aaaa.exe", nullptr },

        // net use x: \\10.10.10.10\\dbg\\ /user:vmuser * 명령으로 x 드라이브 매핑해 두어야 정상적으로 테스트 가능
        //
		{ true, L"\\Device\\Mup\\; lanmanredirector\\; x:000000000008112d\\10.10.10.10\\dbg\\", L"\\\\10.10.10.10\\dbg\\"},
		{ false, L"x:\\", nullptr},
		{ true, L"\\Device\\Mup\\10.10.10.10\\dbg\\", L"\\\\10.10.10.10\\dbg\\"},
		{ true, L"\\Device\\WebDavRedirector\\192.168.0.1\\DavWWWRoot\\", L"\\\\192.168.0.1\\DavWWWRoot\\"},
		{ true, L"\\Device\\Mup\\192.168.0.1\\", L"\\\\192.168.0.1\\"},
		{ true, L"\\Device\\Mup\\192.168.0.1\\temp.*\\", L"\\\\192.168.0.1\\temp.*\\"},
		{ true, L"\\Device\\Mup\\192.168.59.134\\ADMIN$\\PSEXESVC.EXE", L"\\\\192.168.59.134\\ADMIN$\\PSEXESVC.EXE"},
		{ true, L"\\Device\\Mup\\; Csc\\.\\.\\", L"\\Device\\Csc\\.\\.\\"},
		{ true, L"\\Device\\Mup\\;          WebDavRedirector\\", L"\\Device\\WebDavRedirector\\"},
		{ true, L"\\Device\\Mup\\; WebDavRedirector\\192.168.0.1\\DavWWWRoot\\", L"\\Device\\WebDavRedirector\\192.168.0.1\\DavWWWRoot\\"},
		{ true, L"\\Device\\Mup\\; RdpDr\\; :1\\192.168.59.134\\IPC$\\", L"\\\\192.168.59.134\\IPC$\\"},
		{ false, L"\\Device\\Floppy0\\temp\\123.txt", nullptr },// 시스템에 부탁되지 않은 디바이스
		{ false, L"\\Device\\CdRom0\\temp\\123.txt", nullptr },// 시스템에 부탁되지 않은 디바이스
		{ false, L"\\Device\\HarddiskVolume100\\boot", nullptr },// 시스템에 부탁되지 않은 디바이스

		{ true, L"\\windows\\system32\\abc.exe", L"c:\\windows\\system32\\abc.exe"},
		{ true, L"\\Program Files\\", L"c:\\Program Files\\"},
		{ true, L"\\Program Files (x86)", L"c:\\Program Files (x86)"},
		{ true, L"\\Users\\Unsor", L"c:\\Users\\Unsor"}
    };

    NameConverter nc;
	_ASSERTE(true == nc.load(false));

	for (int i = 0; i < sizeof(file_names) / sizeof(path_in_out_pair); ++i)
	{
		std::wstring name;
		bool ret = nc.get_canon_name(file_names[i].in, name);
		bool is_natwork = nc.is_network_path(file_names[i].in);
		bool is_removable = nc.is_removable_drive(file_names[i].in);
		log_info "[ret=%d][net=%d][removable=%d] %ws -> %ws",
			ret,
			is_natwork,
			is_removable,
			file_names[i].in,
			name.c_str()
			log_end;

		_ASSERTE(ret == file_names[i].ret);
		if (file_names[i].ret == true)
		{
			_ASSERTE(0 == _wcsnicmp(file_names[i].out,
									name.c_str(),
									wcslen(file_names[i].out)));
		}
	}

    return true;
}

bool test_NameConverter_dosname_to_devicename()
{
	typedef struct in_out_str
	{
		wchar_t* in;
		wchar_t* out;
	}*pin_out_str;

	//
	//	c: 드라이브(심볼릭링크)의 디바이스 이름을 얻어온다.
	//
	wchar_t device_name[MAX_PATH];
	_ASSERTE(QueryDosDeviceW(L"C:", device_name, MAX_PATH));

	{
		//
		//	get_nt_path_by_dos_path test
		//
		in_out_str in_out_pair[] = {
			{ L"c:\\windows\\system32\\abc.exe",	L"%ws\\windows\\system32\\abc.exe" },
			{ L"c:\\", L"%ws\\" }
		};

		NameConverter nc;
		_ASSERTE(true == nc.load(false));
		for (int i = 0; i < sizeof(in_out_pair) / sizeof(in_out_str); ++i)
		{
			std::wstring nt_path;
			_ASSERTE(true == nc.get_nt_path_by_dos_path(in_out_pair[i].in,
														nt_path));

			wchar_t buf[128];
			StringCbPrintfW(buf, sizeof(buf), in_out_pair[i].out, device_name);
			_ASSERTE(0 == nt_path.compare(buf));
			log_info "%ws -> %ws", in_out_pair[i].in, nt_path.c_str() log_end;
		}
	}

	{
		//
		//	get_device_name_by_drive_letter test
		//
		NameConverter nc;
		_ASSERTE(true == nc.load(false));

		std::wstring device_name_str;
		_ASSERTE(true == nc.get_device_name_by_drive_letter(L"c:", device_name_str));
		_ASSERTE(0 == device_name_str.compare(device_name));

		// 잘못된 drive letter 형식
		_ASSERTE(true != nc.get_device_name_by_drive_letter(L"c", device_name_str));
		_ASSERTE(true != nc.get_device_name_by_drive_letter(L"c:\\", device_name_str));

	}

	{
		//
		//	get_drive_letter_by_device_name test
		//
		NameConverter nc;
		_ASSERTE(true == nc.load(false));

		// \Device\HarddiskVolume1 포맷 입력
		std::wstring drive_letter;
		_ASSERTE(true == nc.get_drive_letter_by_device_name(device_name, drive_letter));
		_ASSERTE(0 == _wcsnicmp(L"c:", drive_letter.c_str(), 2));

		// \Device\HarddiskVolume1\ 포맷 입력
		std::wstringstream strm;
		strm << device_name << L"\\";
		_ASSERTE(true == nc.get_drive_letter_by_device_name(strm.str().c_str(), drive_letter));
		_ASSERTE(0 == _wcsnicmp(L"c:", drive_letter.c_str(), 2));

		// \Device\HarddiskVolume1\windows\... 포맷 입력
		clear_sstream<std::wstringstream>(strm);
		strm << device_name << L"\\windows\\system32\\aaa.txt";
		_ASSERTE(true == nc.get_drive_letter_by_device_name(strm.str().c_str(), drive_letter));
		_ASSERTE(0 == _wcsnicmp(L"c:", drive_letter.c_str(), 2));

		// 없는 디바이스 (볼륨)
		clear_sstream<std::wstringstream>(strm);
		strm << L"\\Device\\not_exist\\";
		_ASSERTE(true != nc.get_drive_letter_by_device_name(strm.str().c_str(), drive_letter));

		// 잘못된 device name 형식
		_ASSERTE(true != nc.get_drive_letter_by_device_name(L"\\invalid_device", drive_letter));
		_ASSERTE(true != nc.get_drive_letter_by_device_name(L"invalid_device", drive_letter));

	}

    return true;
}

/// @brief  Load a NameConverter with a fixed machine state for the table tests.
static void load_test_name_converter(_Inout_ NameConverter& nc)
{
	std::vector<DosDeviceInfo> dos_devices;
	dos_devices.emplace_back(L"c:", L"\\Device\\HarddiskVolume3\\", DRIVE_FIXED, nullptr);
	dos_devices.emplace_back(L"e:", L"\\Device\\HarddiskVolume4\\", DRIVE_REMOVABLE, nullptr);
	dos_devices.emplace_back(L"f:", L"\\Device\\HarddiskVolume44", DRIVE_FIXED, nullptr);
	dos_devices.emplace_back(L"g:", L"\\Device\\HarddiskVolume77\\", DRIVE_REMOVABLE, nullptr);

	std::vector<std::wstring> mup_devices;
	mup_devices.push_back(L"\\Device\\Mup");
	mup_devices.push_back(L"\\Device\\LanmanRedirector");
	mup_devices.push_back(L"\\Device\\WebDavRedirector");
	mup_devices.push_back(L"\\Device\\RdpDr\\");	// a trailing `\` is removed on load

	nc.load_with(L"c:", L"c:\\windows", dos_devices, mup_devices);
}

/// @brief  get_canon_name, is_network_path, is_removable_drive 를 고정된 장치 목록으로
///         검사한다. 기계 상태에 기대지 않는다.
///         실행: mylib.exe /test_name_converter
bool test_NameConverter_table()
{
	struct name_case
	{
		const wchar_t* in;
		bool ret;				// get_canon_name() 의 리턴값
		const wchar_t* out;		// ret 가 true 일 때 기대값 (대소문자 무시)
		bool network;			// is_network_path()
		bool removable;			// is_removable_drive()
	}
	cases[] =
	{
		// dos devices
		{ L"\\Device\\HarddiskVolume3\\x", true, L"c:\\x", false, false },
		{ L"\\Device\\HarddiskVolume4\\x", true, L"e:\\x", false, true },
		{ L"\\Device\\HarddiskVolume4", true, L"e:\\", false, true },
		{ L"\\Device\\HarddiskVolume4\\", true, L"e:\\", false, true },
		{ L"\\Device\\HarddiskVolume44\\x", true, L"f:\\x", false, false },
		{ L"\\Device\\HarddiskVolume44", true, L"f:\\", false, false },
		{ L"\\Device\\HarddiskVolume45\\x", false, nullptr, false, false },
		{ L"\\Device\\HarddiskVolume77\\x", true, L"g:\\x", false, true },
		{ L"\\Device\\HarddiskVolume7", false, nullptr, false, false },		// not Volume77
		{ L"\\Device\\HarddiskVolume7\\x", false, nullptr, false, false },
		{ L"\\Device\\HarddiskVolume", false, nullptr, false, false },

		// shadow copies become \\?\GLOBALROOT paths that CreateFileW opens;
		// a bare `\Device\...` would be read as a path on the current drive
		{ L"\\Device\\HarddiskVolumeShadowCopy2\\x", true, L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolumeShadowCopy2\\x", false, false },
		{ L"\\Device\\HarddiskVolumeShadowCopy222", true, L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolumeShadowCopy222", false, false },
		{ L"\\device\\harddiskvolumeshadowcopy3\\Windows\\X.exe", true, L"\\\\?\\GLOBALROOT\\device\\harddiskvolumeshadowcopy3\\Windows\\X.exe", false, false },

		// \SystemRoot, \??\, system32\, root-relative paths
		{ L"\\SystemRoot\\x", true, L"c:\\windows\\x", false, false },
		{ L"\\??\\c:\\x", true, L"c:\\x", false, false },
		{ L"\\??\\UNC\\srv\\share\\x", true, L"\\\\srv\\share\\x", true, false },
		{ L"\\??\\unc\\srv\\share\\x", true, L"\\\\srv\\share\\x", true, false },
		{ L"system32\\x", true, L"c:\\windows\\system32\\x", false, false },
		{ L"\\Users\\x", true, L"c:\\Users\\x", false, false },
		{ L"\\windows", true, L"c:\\windows", false, false },
		{ L"x:\\", false, nullptr, false, false },

		// Win32 forms that start with `\\` are returned as they are
		{ L"\\\\srv\\share\\x", true, L"\\\\srv\\share\\x", true, false },
		{ L"\\\\192.168.1.1\\share\\x", true, L"\\\\192.168.1.1\\share\\x", true, false },
		{ L"\\\\?\\C:\\x", true, L"\\\\?\\C:\\x", false, false },
		{ L"\\\\?\\UNC\\srv\\share\\x", true, L"\\\\?\\UNC\\srv\\share\\x", true, false },
		{ L"\\\\.\\UNC\\srv\\share\\x", true, L"\\\\.\\UNC\\srv\\share\\x", true, false },
		{ L"\\\\.\\PhysicalDrive0", true, L"\\\\.\\PhysicalDrive0", false, false },
		{ L"\\\\?\\Volume{01234567-89ab-cdef-0123-456789abcdef}\\x", true, L"\\\\?\\Volume{01234567-89ab-cdef-0123-456789abcdef}\\x", false, false },
		{ L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolume3\\x", true, L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolume3\\x", false, false },
		{ L"\\\\?\\GLOBALROOT\\Device\\Mup\\srv\\share\\x", true, L"\\\\?\\GLOBALROOT\\Device\\Mup\\srv\\share\\x", true, false },
		{ L"\\\\.\\GLOBALROOT\\Device\\Mup\\s\\x", true, L"\\\\.\\GLOBALROOT\\Device\\Mup\\s\\x", true, false },
		{ L"\\\\?\\GLOBALROOT\\??\\UNC\\s\\x", true, L"\\\\?\\GLOBALROOT\\??\\UNC\\s\\x", true, false },
		{ L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolumeShadowCopy2\\x", true, L"\\\\?\\GLOBALROOT\\Device\\HarddiskVolumeShadowCopy2\\x", false, false },
		{ L"\\\\", true, L"\\\\", false, false },
		{ L"\\\\?", true, L"\\\\?", false, false },
		{ L"\\\\.", true, L"\\\\.", false, false },

		// mup and network provider devices
		{ L"\\Device\\Mup\\192.168.0.1\\x", true, L"\\\\192.168.0.1\\x", true, false },
		{ L"\\Device\\MUP\\192.168.0.1\\x", true, L"\\\\192.168.0.1\\x", true, false },
		{ L"\\device\\mup\\192.168.0.1\\x", true, L"\\\\192.168.0.1\\x", true, false },
		{ L"\\Device\\Mup", false, nullptr, true, false },		// no server: not a file path
		{ L"\\Device\\Mup\\", false, nullptr, true, false },
		{ L"\\Device\\MupX\\a", false, nullptr, false, false },
		{ L"\\Device\\LanmanRedirectorFoo\\a", false, nullptr, false, false },
		{ L"\\Device\\LanmanRedirector\\;Z:0000000000012345\\srv\\share\\x", true, L"\\\\srv\\share\\x", true, false },
		{ L"\\device\\lanmanredirector\\;z:0000000000012345\\srv\\share\\x", true, L"\\\\srv\\share\\x", true, false },
		{ L"\\Device\\LanmanRedirector\\;Z:0000000000012345", false, nullptr, true, false },
		// mup output is lowercased (existing behaviour); results that are still
		// NT device paths are returned in the \\?\GLOBALROOT form
		{ L"\\Device\\WebDavRedirector\\192.168.0.1\\DavWWWRoot\\", true, L"\\\\192.168.0.1\\davwwwroot\\", true, false },
		{ L"\\Device\\RdpDr\\;:1\\192.168.59.134\\IPC$\\", true, L"\\\\192.168.59.134\\ipc$\\", true, false },
		{ L"\\Device\\Mup\\; Csc\\.\\.\\", true, L"\\\\?\\GLOBALROOT\\Device\\csc\\.\\.\\", true, false },
		{ L"\\Device\\Mup\\;          WebDavRedirector\\", true, L"\\\\?\\GLOBALROOT\\Device\\webdavredirector\\", true, false },
		{ L"\\Device\\Mup\\; RdpDr\\; :1\\192.168.59.134\\IPC$\\", true, L"\\\\192.168.59.134\\ipc$\\", true, false },
		{ L"\\Device\\Mup\\; LanmanRedirector\\; z:000000000008112d\\10.10.10.10\\dbg\\", true, L"\\\\10.10.10.10\\dbg\\", true, false },

		// truncated mup paths fail instead of throwing
		{ L"\\Device\\Mup\\;RdpDr\\;:1", false, nullptr, true, false },
		{ L"\\Device\\Mup\\;   ", false, nullptr, true, false },
		{ L"\\Device\\Mup\\;", false, nullptr, true, false },
		{ L"\\Device\\Mup\\;\\", false, nullptr, true, false },
		{ L"\\Device\\LanmanRedirector\\;Z:123\\", false, nullptr, true, false },

		// unknown devices
		{ L"\\Device\\Unknown\\aaaa.exe", false, nullptr, false, false },
		{ L"\\Device\\Floppy0\\temp\\123.txt", false, nullptr, false, false },
	};

	NameConverter nc;
	load_test_name_converter(nc);

	uint32_t fail_count = 0;
	for (const auto& c : cases)
	{
		std::wstring out;
		bool ret = false;
		try
		{
			ret = nc.get_canon_name(c.in, out);
		}
		catch (const std::exception& e)
		{
			log_err "[FAIL] get_canon_name() threw. in=%ws, what=%s", c.in, e.what() log_end;
			++fail_count;
			continue;
		}

		bool network = nc.is_network_path(c.in);
		bool removable = nc.is_removable_drive(c.in);

		// A successful result must never be root-relative (`\x`): CreateFileW
		// would resolve it against the current drive.
		bool root_relative = (true == ret && out.size() >= 1 && L'\\' == out[0] &&
							  (out.size() < 2 || L'\\' != out[1]));

		bool ok = (ret == c.ret) &&
				  (true != root_relative) &&
				  (true != c.ret || 0 == wcscmp(c.out, out.c_str())) &&
				  (network == c.network) &&
				  (removable == c.removable);
		if (true != ok)
		{
			log_err
				"[FAIL] in=%ws: ret=%d (want %d), out=%ws (want %ws), "
				"network=%d (want %d), removable=%d (want %d)",
				c.in,
				ret, c.ret,
				out.c_str(), (nullptr != c.out) ? c.out : L"-",
				network, c.network,
				removable, c.removable
				log_end;
			++fail_count;
		}
		else
		{
			log_info "[pass] %ws -> %ws", c.in, out.c_str() log_end;
		}
	}

	log_info "test_NameConverter_table: %u cases, %u failed",
		(uint32_t)(sizeof(cases) / sizeof(cases[0])),
		fail_count
		log_end;
	return 0 == fail_count;
}

/// @brief  Checks on this machine that CreateFileW opens a path of the form
///         `\\?\GLOBALROOT\Device\<volume>\...`, the form get_canon_name returns
///         for NT device paths it cannot map to a drive letter.
///         Run with: mylib.exe /test_name_converter
/// @return true when CreateFileW succeeds
bool test_NameConverter_globalroot_open()
{
	wchar_t system_drive[MAX_PATH] = { 0 };
	DWORD cch = GetEnvironmentVariableW(L"SystemDrive", system_drive, MAX_PATH);
	if (0 == cch || cch >= MAX_PATH)
	{
		log_err "[FAIL] GetEnvironmentVariableW(SystemDrive) failed. gle=%u",
			GetLastError()
			log_end;
		return false;
	}

	wchar_t device_name[MAX_PATH] = { 0 };
	if (0 == QueryDosDeviceW(system_drive, device_name, MAX_PATH))
	{
		log_err "[FAIL] QueryDosDeviceW(%ws) failed. gle=%u",
			system_drive,
			GetLastError()
			log_end;
		return false;
	}

	std::wstring path = L"\\\\?\\GLOBALROOT";
	path += device_name;
	path += L"\\Windows\\System32\\kernel32.dll";

	HANDLE file = CreateFileW(path.c_str(),
							  FILE_READ_ATTRIBUTES,
							  FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
							  nullptr,
							  OPEN_EXISTING,
							  FILE_ATTRIBUTE_NORMAL,
							  nullptr);
	if (INVALID_HANDLE_VALUE == file)
	{
		log_err "[FAIL] CreateFileW(%ws) failed. gle=%u",
			path.c_str(),
			GetLastError()
			log_end;
		return false;
	}
	CloseHandle(file);

	log_info "[pass] CreateFileW(%ws) opened", path.c_str() log_end;
	return true;
}

/// @brief  A NameConverter whose load steps return fixed lists and may fail.
class FailingLoadNameConverter : public NameConverter
{
public:
	bool fail_dos = false;
	bool fail_mup = false;

protected:
	bool load_env_values(_Inout_ std::wstring& system_drive,
						 _Inout_ std::wstring& system_root) override
	{
		UNREFERENCED_PARAMETER(system_drive);
		UNREFERENCED_PARAMETER(system_root);
		return true;
	}

	bool update_dos_device_prefixes(
		_Out_ std::list<std::unique_ptr<DosDeviceInfo>>& dos_devices) override
	{
		dos_devices.clear();
		dos_devices.push_back(std::make_unique<DosDeviceInfo>(
			L"x:", L"\\Device\\HarddiskVolume9\\", DRIVE_FIXED, nullptr));
		return true != fail_dos;
	}

	bool update_mup_device_prefixes(_Out_ std::list<std::wstring>& mup_devices) override
	{
		mup_devices.clear();
		mup_devices.push_back(L"\\Device\\NewProvider");
		return true != fail_mup;
	}
};

/// @brief  A failed reload keeps the previous device lists and the loaded state.
///         실행: mylib.exe /test_name_converter
bool test_NameConverter_failed_reload_keeps_state()
{
	uint32_t fail_count = 0;
	for (int step = 0; step < 2; ++step)
	{
		FailingLoadNameConverter nc;
		load_test_name_converter(nc);
		nc.fail_dos = (0 == step);
		nc.fail_mup = (1 == step);

		std::wstring out;
		bool reloaded = nc.load(true);
		bool old_volume = nc.get_canon_name(L"\\Device\\HarddiskVolume3\\x", out) &&
						  0 == _wcsicmp(out.c_str(), L"c:\\x");
		bool new_volume = nc.get_canon_name(L"\\Device\\HarddiskVolume9\\x", out);
		bool old_mup = nc.is_network_path(L"\\Device\\Mup\\srv\\share");
		bool new_mup = nc.is_network_path(L"\\Device\\NewProvider\\srv\\share");
		bool still_loaded = nc.load(false);

		if (false != reloaded || true != old_volume || false != new_volume ||
			true != old_mup || false != new_mup || true != still_loaded)
		{
			log_err
				"[FAIL] failed reload (%ws step): reloaded=%d, old_volume=%d, "
				"new_volume=%d, old_mup=%d, new_mup=%d, still_loaded=%d",
				(0 == step) ? L"dos" : L"mup",
				reloaded, old_volume, new_volume, old_mup, new_mup, still_loaded
				log_end;
			++fail_count;
		}
	}

	// A reload that succeeds replaces the lists.
	{
		FailingLoadNameConverter nc;
		load_test_name_converter(nc);

		std::wstring out;
		bool reloaded = nc.load(true);
		bool new_volume = nc.get_canon_name(L"\\Device\\HarddiskVolume9\\x", out) &&
						  0 == _wcsicmp(out.c_str(), L"x:\\x");
		bool old_volume = nc.get_canon_name(L"\\Device\\HarddiskVolume3\\x", out);
		bool new_mup = nc.is_network_path(L"\\Device\\NewProvider\\srv\\share");
		if (true != reloaded || true != new_volume || false != old_volume || true != new_mup)
		{
			log_err
				"[FAIL] successful reload: reloaded=%d, new_volume=%d, old_volume=%d, new_mup=%d",
				reloaded, new_volume, old_volume, new_mup
				log_end;
			++fail_count;
		}
	}

	log_info "test_NameConverter_failed_reload_keeps_state: %u failed", fail_count log_end;
	return 0 == fail_count;
}


typedef struct WIN32_FIND_DATAW_ALIGNTEST
{
	DWORD dwFileAttributes;
	uint64_t ftCreationTime;
	uint64_t ftLastAccessTime;
	uint64_t ftLastWriteTime;
	DWORD nFileSizeHigh;
	DWORD nFileSizeLow;
	DWORD dwReserved0;
	DWORD dwReserved1;
	_Field_z_ WCHAR  cFileName[MAX_PATH];
	_Field_z_ WCHAR  cAlternateFileName[14];
}*PWIN32_FIND_DATAW_ALIGNTEST;

///	@brief	구조체 정렬 문제 테스트
///			https://msdn.microsoft.com/en-us/library/windows/desktop/ms724284(v=vs.85).aspx
///			https://blogs.msdn.microsoft.com/oldnewthing/20040825-00/?p=38053
///			https://msdn.microsoft.com/en-us/library/aa290049(v=vs.71).aspx
///			http://www.ibm.com/developerworks/library/pa-dalign/
bool test_alignment_error_test()
{
	const wchar_t* root = L"c:\\dbg";

	WIN32_FIND_DATAW wfd = { 0 };
	HANDLE hSrch = FindFirstFileW(root, &wfd);

	//	문제점 1
	//
	//	PWIN32_FIND_DATAW 구조체는 구성하는 데이터의 사이즈가 4바이트이므로
	//	4바이트 정렬된다. (FILE_TIME 구조체는 4바이트 두개이므로)
	//	PWIN32_FIND_DATAW_ALIGNTEST 구조체의 경우 uint64_t 가 있으므로 8바이트
	//	정렬이 된다.
	//
	//	따라서  PWIN32_FIND_DATAW 를 PWIN32_FIND_DATAW_ALIGNTEST 로 타입캐스팅하게
	//	되면 문제가 발생한다. DWORD dwFileAttributes 다음 4바이트가 패딩으로 인식되어
	//	4바이트씩 밀려나게 된다.
	//
	PWIN32_FIND_DATAW_ALIGNTEST at = (PWIN32_FIND_DATAW_ALIGNTEST)&wfd;
	at = at;

	//	문제점 2
	//
	//	wfd.ftCreationTime 의 주소를 uint64_t 로 캐스팅해서 사용하기 때문에
	//	패딩이나 정렬상의 문제는 없다. 하지만 8바이트 정렬을 사용하는 시스템의 경우(x64)
	//	ftCreationTime 주소는 4바이트 정렬된 주소이기 때문에 8바이트를 읽기 위해
	//	8바이트를 두번 읽어서 4바이트씩 쪼개서 합쳐야 하는경우가 발생할 수 있다.
	//
	//	0123 4567 | 789a bcde
	//       ----   ----
	//		  (1)   (2)
	//
	//	x86 처럼 4바이트 정렬을 하는 시스템이라면 문제가 없을 수 있겠지만
	//	x64 처럼 8바이트 정렬을 하는 시스템이라면 (1) 주소의 8바이트를 읽기 위해
	//	두번의 읽기 연산이 필요하다.
	//
	//	이걸 체크해 주는 매크로가 IS_ALIGNED() 매크로임.
	//	결국 FILE_TIME 을 uint64_t 로 캐스팅하는것은 매우 안좋은 생각이며
	//	그래서 타입 캐스팅 하지 말고, high/low part 를 LARGE_INTEGER 에 복사한담에
	//	LARGE_INTEGER.QuadPart 를 통해서 연산을 하라고 하는것이다.
	//
	uint64_t* p = (uint64_t*)&wfd.ftCreationTime;
	p = p;

	hSrch = hSrch;
	return true;
}

bool test_crc64()
{
    log_info "e9c6d914c4b8d9ca == %016llx",
        (unsigned long long) crc64(0, (unsigned char*)"123456789", 9)
        log_end;
    return true;
}

class TestClass
{
public:
	TestClass() {}
	uintptr_t addr() { return (uintptr_t)this; }
private:
	int _v1;
	int _v2;
};

#pragma warning(push)
#pragma warning(disable: 4996)

bool test_create_guid()
{
	GUID guid;
	GUID guid2;
	_ASSERTE(true == create_guid(guid));

	// guid -> string -> guid
	std::string guid_string = guid_to_string(guid);
	_ASSERTE(string_to_guid(guid_string.c_str(), guid2));
	_ASSERTE(IsEqualGUID(guid, guid2));

	log_info "guid=%s",
		guid_string.c_str()
		log_end;
	return true;
}

#pragma warning(pop)

bool test_is_executable_file_w()
{
	_ASSERTE(IT_UNKNOWN == get_image_type(L"c:\\work.mylib\\test_upx_invalid_lfanew.exe"));
	_ASSERTE(IT_EXE_GUI == get_image_type(L"c:\\windows\\system32\\notepad.exe"));
	return true;
}

TestClass* test_singleton_subcall()
{
	return Singleton<TestClass>::GetInstancePointer();
}

bool test_singleton()
{
	TestClass* o = Singleton<TestClass>::GetInstancePointer();
	TestClass* o2 = Singleton<TestClass>::GetInstancePointer();
	TestClass* o3 = test_singleton_subcall();
	_ASSERTE(o == o2);
	_ASSERTE(o == o3);
	log_info "o=0x%p, o2=0x%p, o3=0x%p",
		o->addr(),
		o2->addr(),
		o3->addr()
		log_end;

	Singleton<TestClass>::ReleaseInstance();
	Singleton<TestClass>::ReleaseInstance();
	Singleton<TestClass>::ReleaseInstance();
	return true;
}


bool test_set_security_attributes()
{
	//
	//	security_attributes.txt 파일을 생성한다.
	//
	//	생성된 파일은 local system 계정으로만 접근 가능하기 때문에 그냥 삭제할 수 없다.
	//	파일->속성->보안->고급->소유자변경 등을 통해 현재 사용자에게 필요한 권한을 주어야
	//	한다.
	//
	std::wstringstream file_path;
	file_path << get_current_module_dirEx() << L"\\security_attributes.txt";
	if (is_file_existsW(file_path.str().c_str()))
	{
		DeleteFileW(file_path.str().c_str());
	}

	SECURITY_ATTRIBUTES sa;
	_ASSERTE(true == set_security_attributes_type2(sa));

	HANDLE file_handle = CreateFileW(file_path.str().c_str(),
									 FILE_ALL_ACCESS,
									 FILE_SHARE_READ | FILE_SHARE_WRITE,
									 &sa,
									 CREATE_NEW,
									 FILE_ATTRIBUTE_NORMAL,
									 NULL);
	if (INVALID_HANDLE_VALUE == file_handle)
	{
		log_err "CreateFileW() failed. file=%ws, gle=%u",
			file_path.str().c_str(),
			GetLastError()
			log_end;
		return false;
	}

	CloseHandle(file_handle);
	return true;
}

bool test_GeneralHashFunctions()
{
	char* _known_exts[] = {
		"crt", "pptm", "ppt", "pdb",
		"p7c", "xps", "ptx", "js",
		"xls", "nrw", "pdd", "ini",
		"docm", "ogg", "tiff", "exe",
		"pyd", "png", "odt", "nc",
		"arw", "crw", "sys", "key",
		"class", "mkv", "accdb", "pptx",
		"eps", "xlsm", "gif", "mp4",
		"ai", "rc", "x3f", "psd",
		"py", "one", "pef", "nef",
		"dbf", "rtf", "config", "dng",
		"rdp", "cs", "cer", "lnk",
		"vmx", "css", "db3", "dl",
		"sqlite", "p7b", "db", "wma",
		"asp", "bay", "cdr", "rw2",
		"mdb", "doc", "rar", "cr2",
		"pst", "lic", "csv", "wps",
		"mdf", "tap", "p12", "xm",
		"xlsx", "mp3", "jpeg", "docx",
		"flac", "dxg", "dxf", "java",
		"dwg", "h", "ods", "asm",
		"pdf", "c", "kdc", "hwp",
		"mef", "cpp", "raw", "pyc",
		"vmdk", "dcr", "srw", "txt",
		"der", "7z", "lib", "flv",
		"inf", "pfx", "tif", "wb2",
		"odb", "def", "pem", "srf",
		"dat", "zip", "wmv", "ovf",
		"uti", "sq", "avi", "cat",
		"php", "xlsb", "odp", "bmp",
		"sln", "jpg"
	};

	//
	//	GernalHashFunctions 들의 충돌여부 확인
	//
	struct functions
	{
		hash_function func;
		char* name;
	} _functions[] = {
		{ RSHash, "RSHash" },
		{ JSHash, "JSHash" },
		{ PJWHash, "PJWHash" },
		{ ELFHash, "ELFHash" },
		{ BKDRHash, "BKDRHash" },
		{ SDBMHash, "SDBMHash" },
		{ DJBHash, "DJBHash" },
		{ DEKHash, "DEKHash" },
		{ BPHash, "BPHash" },
		{ FNVHash, "FNVHash" },
		{ APHash, "APHash" },
		{ [](char* str, unsigned int len)->unsigned int
			{
				UNREFERENCED_PARAMETER(len);
				return hash_string32(str);
			},
			"hash_string32" }
	};


	for (int i = 0; i < sizeof(_functions) / sizeof(functions); ++i)
	{
		uint32_t collision_count = 0;
		std::unordered_map<uint32_t, char*> _tbl;
		StopWatch sw;
		sw.Start();
		for (int j = 0; j < sizeof(_known_exts) / sizeof(char*); ++j)
		{
			uint32_t hash = _functions[i].func(_known_exts[j], (uint32_t)strlen(_known_exts[j]));
			auto entry = _tbl.find(hash);
			if (entry == _tbl.end())
			{
				_tbl.insert(std::make_pair<uint32_t, char*>(std::move(hash),
															std::move(_known_exts[j])));
			}
			else
			{
				// 충돌
				log_info "collision, prev=%s, curr=%s, hash=%u",
					entry->second,
					_known_exts[j],
					hash
					log_end;
				collision_count++;
			}
		}
		sw.Stop();
		log_info "func=%s, count=%u, collision=%u, time elapsed=%f msecs",
			_functions[i].name,
			sizeof(_known_exts) / sizeof(char*),
			collision_count,
			sw.GetDurationMilliSecond()
			log_end;
	}


	return true;
}

/*

### 결론 ###
std::unordered_map<std::string, std::string>  은 충분히 쓸만함


디버그 버전에서는 std::map 이 std::unordered_map 보다 빠르지만,
릴리즈 버전에서는 std::unordered_map 이 확실히 빠르다.

충돌문제는 BPHash 는 충돌이 너무 많다. 몹쓸...나머지는 고만고만함
hash_string32() 이 예상외로 쓸만함!

std::unordered_map<std::string, std::string> 를 사용하면 알아서
충돌처리를 해줌 (collision = 0). 속도차가 2배 정도 나긴하지만 테이블의
카운트가 약 14만개임을 감안하면 뭐 충분히 쓸만하다 (편하고!)




# 릴리즈 버전

[INFO] # std::map<uint32_t, std::string>, file=145718
[INFO] func=RSHash, collision=3, time elapsed=108.565140 msecs
[INFO] func=JSHash, collision=11, time elapsed=118.081841 msecs
[INFO] func=PJWHash, collision=254, time elapsed=122.064140 msecs
[INFO] func=ELFHash, collision=254, time elapsed=117.629372 msecs
[INFO] func=BKDRHash, collision=3, time elapsed=108.026054 msecs
[INFO] func=SDBMHash, collision=2, time elapsed=102.761192 msecs
[INFO] func=DJBHash, collision=2, time elapsed=106.163803 msecs
[INFO] func=DEKHash, collision=66, time elapsed=98.259743 msecs
[INFO] func=BPHash, collision=141966, time elapsed=30.714870 msecs
[INFO] func=FNVHash, collision=3, time elapsed=103.456375 msecs
[INFO] func=APHash, collision=4, time elapsed=120.516907 msecs
[INFO] func=hash_string32, collision=1, time elapsed=121.895775 msecs

[INFO] # std::unordered_map<uint32_t, std::string>, file=145718
[INFO] func=RSHash, collision=3, time elapsed=74.703918 msecs
[INFO] func=JSHash, collision=11, time elapsed=74.806114 msecs
[INFO] func=PJWHash, collision=254, time elapsed=83.417625 msecs
[INFO] func=ELFHash, collision=254, time elapsed=85.153160 msecs
[INFO] func=BKDRHash, collision=3, time elapsed=72.944366 msecs
[INFO] func=SDBMHash, collision=2, time elapsed=76.123161 msecs
[INFO] func=DJBHash, collision=2, time elapsed=72.482445 msecs
[INFO] func=DEKHash, collision=66, time elapsed=70.576500 msecs
[INFO] func=BPHash, collision=141966, time elapsed=27.657179 msecs
[INFO] func=FNVHash, collision=3, time elapsed=73.280594 msecs
[INFO] func=APHash, collision=4, time elapsed=82.607208 msecs
[INFO] func=hash_string32, collision=1, time elapsed=81.336922 msecs

[INFO] # std::unordered_map<std::string, std::string>, file=145718
[INFO] func=std::unordeded_map, collision=0, time elapsed=140.758255 msecs



# 디버그 버전
[INFO] # std::map<uint32_t, std::string>, file=145718
[INFO] func=RSHash, collision=3, time elapsed=2783.447021 msecs
[INFO] func=JSHash, collision=11, time elapsed=2711.636963 msecs
[INFO] func=PJWHash, collision=254, time elapsed=2768.272705 msecs
[INFO] func=ELFHash, collision=254, time elapsed=2814.179932 msecs
[INFO] func=BKDRHash, collision=3, time elapsed=2766.507324 msecs
[INFO] func=SDBMHash, collision=2, time elapsed=2753.156982 msecs
[INFO] func=DJBHash, collision=2, time elapsed=2693.644531 msecs
[INFO] func=DEKHash, collision=66, time elapsed=2767.681641 msecs
[INFO] func=BPHash, collision=141966, time elapsed=1065.056396 msecs
[INFO] func=FNVHash, collision=3, time elapsed=2765.506348 msecs
[INFO] func=APHash, collision=4, time elapsed=2695.671387 msecs
[INFO] func=hash_string32, collision=1, time elapsed=2740.690674 msecs

[INFO] # std::unordered_map<uint32_t, std::string>, file=145718
[INFO] func=RSHash, collision=3, time elapsed=2868.202393 msecs
[INFO] func=JSHash, collision=11, time elapsed=2942.227783 msecs
[INFO] func=PJWHash, collision=254, time elapsed=2929.952393 msecs
[INFO] func=ELFHash, collision=254, time elapsed=2964.694824 msecs
[INFO] func=BKDRHash, collision=3, time elapsed=2932.376709 msecs
[INFO] func=SDBMHash, collision=2, time elapsed=2912.048096 msecs
[INFO] func=DJBHash, collision=2, time elapsed=2880.731689 msecs
[INFO] func=DEKHash, collision=66, time elapsed=2923.981689 msecs
[INFO] func=BPHash, collision=141966, time elapsed=862.678833 msecs
[INFO] func=FNVHash, collision=3, time elapsed=2875.431152 msecs
[INFO] func=APHash, collision=4, time elapsed=2892.405273 msecs
[INFO] func=hash_string32, collision=1, time elapsed=2874.231689 msecs

[INFO] # std::unordered_map<std::string, std::string>, file=145718
[INFO] func=std::unordeded_map, collision=0, time elapsed=3553.741699 msecs

*/
bool test_GeneralHashFunctions2()
{
	std::list<std::string> _files;

	if (!find_files(L"c:\\windows",
					reinterpret_cast<DWORD_PTR>(&_files),
					true,
					[](_In_ DWORD_PTR tag, _In_ const wchar_t* path)
	{
		auto path_a = WcsToMbsEx(path);
		std::list<std::string>* files = (std::list<std::string>*)(tag);
		files->push_back(path_a);
		return true;
	}))
	{
		return false;
	}

	//
	//	GernalHashFunctions 들의 충돌여부 확인
	//
	struct functions
	{
		hash_function func;
		char* name;
	} _functions[] = {
		{ RSHash, "RSHash" },
		{ JSHash, "JSHash" },
		{ PJWHash, "PJWHash" },
		{ ELFHash, "ELFHash" },
		{ BKDRHash, "BKDRHash" },
		{ SDBMHash, "SDBMHash" },
		{ DJBHash, "DJBHash" },
		{ DEKHash, "DEKHash" },
		{ BPHash, "BPHash" },
		{ FNVHash, "FNVHash" },
		{ APHash, "APHash" },
		{ [](char* str, unsigned int len)->unsigned int
			{
				UNREFERENCED_PARAMETER(len);
				return hash_string32(str);
			},
			"hash_string32" }
	};


	//
	//	std::map 사용
	//
	log_info "# std::map<uint32_t, std::string>, file=%u", _files.size() log_end;
	for (int i = 0; i < sizeof(_functions) / sizeof(functions); ++i)
	{
		uint32_t collision_count = 0;
		std::map<uint32_t, std::string> _tbl;
		StopWatch sw;
		sw.Start();
		for (auto& file : _files)
		{
			uint32_t hash = _functions[i].func(const_cast<char*>(file.c_str()),
											   (uint32_t)strlen(file.c_str()));
			auto entry = _tbl.find(hash);
			if (entry == _tbl.end())
			{
				_tbl.insert(std::make_pair<uint32_t, std::string>(std::move(hash),
															std::move(file)));
			}
			else
			{
				// 충돌
				//if (0 == _strnicmp(_functions[i].name, "hash_string32", strlen("hash_string32")))
				//{
				//	log_info "collision, prev=%s, curr=%s, hash=%u",
				//		entry->second.c_str(),
				//		file.c_str(),
				//		hash
				//		log_end;
				//}
				collision_count++;
			}
		}
		sw.Stop();
		log_info "func=%s, collision=%u, time elapsed=%f msecs",
			_functions[i].name,
			collision_count,
			sw.GetDurationMilliSecond()
			log_end;
	}

	//
	//	std::unordered_map 사용
	//
	log_info "# std::unordered_map<uint32_t, std::string>, file=%u", _files.size() log_end;
	for (int i = 0; i < sizeof(_functions) / sizeof(functions); ++i)
	{
		uint32_t collision_count = 0;
		std::unordered_map<uint32_t, std::string> _tbl;
		StopWatch sw;
		sw.Start();
		for (auto& file : _files)
		{
			uint32_t hash = _functions[i].func(const_cast<char*>(file.c_str()),
				(uint32_t)strlen(file.c_str()));
			auto entry = _tbl.find(hash);
			if (entry == _tbl.end())
			{
				_tbl.insert(std::make_pair<uint32_t, std::string>(std::move(hash),
																  std::move(file)));
			}
			else
			{
				// 충돌
				//if (0 == _strnicmp(_functions[i].name, "hash_string32", strlen("hash_string32")))
				//{
				//	log_info "collision, prev=%s, curr=%s, hash=%u",
				//		entry->second.c_str(),
				//		file.c_str(),
				//		hash
				//		log_end;
				//}
				collision_count++;
			}
		}
		sw.Stop();
		log_info "func=%s, collision=%u, time elapsed=%f msecs",
			_functions[i].name,
			collision_count,
			sw.GetDurationMilliSecond()
			log_end;
	}

	//
	//	std::unordered_map<std::string, std::string> 사용
	//
	log_info "# std::unordered_map<std::string, std::string>, file=%u", _files.size() log_end;
	{
		uint32_t collision_count = 0;
		std::unordered_map<std::string, std::string> _tbl;
		StopWatch sw;
		sw.Start();
		for (auto& file : _files)
		{
			auto entry = _tbl.find(file);
			if (entry == _tbl.end())
			{
				_tbl.insert(std::make_pair<std::string, std::string>(std::move(file),
																	 std::move(file)));
			}
			else
			{
				// 충돌
				//if (0 == _strnicmp(_functions[i].name, "hash_string32", strlen("hash_string32")))
				//{
				//	log_info "collision, prev=%s, curr=%s, hash=%u",
				//		entry->second.c_str(),
				//		file.c_str(),
				//		hash
				//		log_end;
				//}
				collision_count++;
			}
		}
		sw.Stop();
		log_info "func=std::unordeded_map, collision=%u, time elapsed=%f msecs",
			collision_count,
			sw.GetDurationMilliSecond()
			log_end;
	}

	return true;
}

bool test_get_file_extension()
{
	//
	//	확장자를 가진 경로를 잘 처리하는지 확인
	//
	wchar_t* file_with_ext[] = {
		L"abc.txt",
		L"c:\\windows\\xbadsad\\aaaa.txt",
		L"aaaa.txt",
		L"aaaa.doc.txt",
		L"\\offsymxl.txt:WofCompressedData"		// ttf
	};

	for (int i = 0; i < sizeof(file_with_ext) / sizeof(wchar_t*); ++i)
	{
		std::wstring ext;
		_ASSERTE(true == get_file_extensionw(file_with_ext[i], ext));
		_ASSERTE(0 == ext.compare(L"txt"));
		log_info "file=%ws, ext=%ws", file_with_ext[i], ext.c_str() log_end;
	}

	//
	//	확장자가 없는 파일 처리 확인
	//
	wchar_t* file_without_ext[] = {
		L"c:\\windows\\xbadsad\\aaaa",
		L"aaaa",
		L"aaaadoc_txt"

	};

	for (int i = 0; i < sizeof(file_without_ext) / sizeof(wchar_t*); ++i)
	{
		std::wstring ext;
		_ASSERTE(false == get_file_extensionw(file_without_ext[i], ext));

		log_info "file=%ws, ext=no ext", file_without_ext[i] log_end;
	}

	return true;
}


bool test_raii_xxx()
{
	//
	//	char* 타입 lambda custom deleter
	//
	do
	{
		char_ptr pchar((char*)malloc(1024), [](char* p) {
			if (nullptr != p)
			{
				free(p);
			}
		});
		if (nullptr == pchar.get()) break;

		RtlFillMemory(pchar.get(), 1024, 0xcc);


		if (nullptr != pchar)
		{
			//
			//	pchar = nullptr 로 설정하는 순간 deleter 가 호출됨
			//
			pchar = nullptr;
		}

		//
		//	이미 deleter 가 호출되었으며, pchar == nullptr 임
		//
		if (pchar == nullptr)
		{
			break;
		}

	} while (false);


	//
	//	HANDLE 타입 lambda custom deleter
	//
	do
	{
		handle_ptr hptr(open_file_to_read(L"c:\\windows\\system32\\notepad.exe"), [](HANDLE h) {
			if (INVALID_HANDLE_VALUE == h) return;
			if (NULL == h) return;

			CloseHandle(h);
		});

		if (INVALID_HANDLE_VALUE == hptr.get())
		{
			break;
		}

		DWORD bytes_read = 0;
		uint8_t buf[128] = { 0 };
		if (!ReadFile(hptr.get(), buf, sizeof(buf), &bytes_read, NULL))
		{
			log_err "ReadFile() failed. gle=%u",
				GetLastError()
				log_end;
			break;
		}

		auto dumps = dump_memory(0, buf, sizeof(buf));
		for (auto& dump : dumps)
		{
			log_info "%s", dump.c_str() log_end;
		}

	} while (false);

	return true;

}

bool test_suspend_resume_process()
{
	//
	//	run notepad.exe
	//
	PROCESS_INFORMATION pi = { 0 };
	STARTUPINFOW si = { 0 }; si.cb = sizeof(si);
	if (!CreateProcessW(L"c:\\windows\\system32\\notepad.exe",
						nullptr,
						nullptr,
						nullptr,
						FALSE,
						0,
						nullptr,
						nullptr,
						&si,
						&pi))
	{
		log_err "CreateProcessW() failed. gle=%u",
			GetLastError()
			log_end;
		return false;
	}


	//
	//	suspend notepad
	//
	if (true != suspend_process_by_handle(pi.hProcess)) return false;
	log_info "suspended..." log_end;
	Sleep(1000);

	//
	//	resume notepad
	//
	if (true != resume_process_by_handle(pi.hProcess)) return false;
	log_info "resumed..." log_end;
	Sleep(1000);

	//
	//	terminate notepd
	//
	terminate_process_by_handle(pi.hProcess, 0);
	log_info "terminated..." log_end;
	Sleep(1000);

	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	return true;
}


bool test_to_str()
{
#define love 0
#define	you 1

	if (0 != _strnicmp(TO_STR(love), "love", 4)) return false;
	if (0 != _strnicmp(TO_STR(you), "you", 3)) return false;
	if (0 != _strnicmp(TO_STRS(love,you), "loveyou", 7)) return false;
	return true;
}

///
bool test_convert_file_time()
{
	//   FILETIME ft1, ft2, ft3;
	//   GetSystemTimeAsFileTime(&ft1);
	//   Sleep(1000);
	//   GetSystemTimeAsFileTime(&ft2);
	//   log_info "delta = %u", file_time_delta_sec(ft2, ft1) log_end;

	//uint64_t file_time_int = file_time_to_int(ft1);
	//int_to_file_time(file_time_int, &ft3);
	//_ASSERTE(file_time_int == file_time_to_int(ft3));



	//
	//	날짜를 월 계산해서 증가시키기 (SYSTEMTIME 을 직접 고치면 안됨)
	//
	SYSTEMTIME system_time_one;
	SYSTEMTIME system_time_two;

	GetSystemTime(&system_time_one);
	system_time_two = system_time_one;

	std::string st_one = sys_time_to_str(&system_time_one, false);
	log_info "st_one=%s", st_one.c_str() log_end;

	system_time_two.wDay++;
	std::string st_two = sys_time_to_str(&system_time_two, false);
	log_info "st_two=%s", st_two.c_str() log_end;

	system_time_two.wDay++;
	st_two = sys_time_to_str(&system_time_two, false);
	log_info "st_two=%s", st_two.c_str() log_end;

	system_time_two.wDay++;
	st_two = sys_time_to_str(&system_time_two, false);
	log_info "st_two=%s", st_two.c_str() log_end;

	system_time_two.wDay++;
	st_two = sys_time_to_str(&system_time_two, false);
	log_info "st_two=%s", st_two.c_str() log_end;

	log_info ".... " log_end;


	//
	//	날짜를 월 계산해서 증가시키기
	//
	//	FILETIME 으로 변환한 후 값을 더해, SYSTEMTIME 으로 변환해주면 됨
	//

	FILETIME file_time;
	FILETIME file_time_added;

	SystemTimeToFileTime(&system_time_one, &file_time);
	st_two = file_time_to_str(&file_time, false);
	log_info "ft_one=%s", st_two.c_str() log_end;

	file_time_added = add_day_to_file_time(&file_time, 1);
	st_two = file_time_to_str(&file_time_added, false);
	log_info "ft_one=%s", st_two.c_str() log_end;

	file_time_added = add_day_to_file_time(&file_time_added, 1);
	st_two = file_time_to_str(&file_time_added, false);
	log_info "ft_one=%s", st_two.c_str() log_end;

	file_time_added = add_day_to_file_time(&file_time_added, 1);
	st_two = file_time_to_str(&file_time_added, false);
	log_info "ft_one=%s", st_two.c_str() log_end;

	file_time_added = add_day_to_file_time(&file_time_added, 1);
	st_two = file_time_to_str(&file_time_added, false);
	log_info "ft_one=%s", st_two.c_str() log_end;

	_ASSERTE(4 == file_time_delta_day(&file_time_added, &file_time));


	return true;
}

bool test_trivia()
{
	class aaa
	{
	public:
	    aaa(bool value) : _value(value) { }
	    virtual ~aaa() { log_info "..." log_end }

	    void run() { log_info "%s", _value == true ? "Ture" : "False"  log_end;}
	protected:
	    bool _value;
	};

	class bbb : public aaa
	{
	public:
	    bbb(bool value): aaa(value) { }
	    virtual ~bbb() { }
	    void run() { log_info "%s", _value == true ? "Ture" : "False"  log_end;}
	};

	class ccc : public bbb
	{
	public:
	    ccc(bool value) : bbb(value) { }
	    virtual ~ccc() { }
	    void run() { log_info "%s", _value == true ? "Ture" : "False"  log_end;}
	};


	//
	//	std::string 관련
	//
	std::wstring wstr = L"12345";
	log_info "wstr.size() = %u, wcslen(wstr.c_str()) = %u  (same size)",
		wstr.size(), wcslen(wstr.c_str())
		log_end;
	_ASSERTE(wstr.size() == wcslen(wstr.c_str()));

	std::wstring s = L"";
	_ASSERTE(true == s.empty());

	std::string sy = WcsToMbsEx(s.c_str());
	sy = sy;



	// empty-string.c_str() 은 nullptr 이 아니다!
	const wchar_t* p = nullptr;
	p = s.c_str();
	_ASSERTE(nullptr != p);

	std::wstring ss = L" ";
	_ASSERTE(true != ss.empty());

	//
	//	64비트 정수 출력
	//
	uint64_t t = 0xffffffff00112233;
	log_info "0x%llx, 0x%016llx", t, t log_end;

	uint64_t y = 0x00112233;
	log_info "0x%llx, 0x%016llx", y, y log_end;

	//	list 순서
	std::list<int> li;
	li.push_back(1);
	li.push_back(2);
	li.push_back(3);
	for (auto& v : li)
	{
		log_info "%d", v log_end;
	}

	//
	//	생성자/소멸자 호출
	//
	ccc c(true);
	c.run();

	return true;
}

/// @brief	STATUS_DATATYPE_MISALIGNMENT related test
///			https://devblogs.microsoft.com/oldnewthing/20040826-00/?p=38043
///			https://devblogs.microsoft.com/oldnewthing/20040825-00/?p=38053
bool test_alignment()
{
	WIN32_FIND_DATAW data = { 0 };
	//GetSystemTimeAsFileTime();

	log_info"\n"
		"ftCreationTime     =0x%08x\n"
		"ftLastAccessTime   =0x%08x\n"
		"ftLastWriteTime    =0x%08x\n"
		"nFileSizeHigh      =0x%08x\n",
		(DWORD_PTR)&data.ftCreationTime - (DWORD_PTR)&data,
		(DWORD_PTR)&data.ftLastAccessTime - (DWORD_PTR)&data,
		(DWORD_PTR)&data.ftLastWriteTime - (DWORD_PTR)&data,
		(DWORD_PTR)&data.nFileSizeHigh - (DWORD_PTR)&data
		log_end;

	uint64_t* p = (uint64_t*)&data.ftCreationTime;
	log_info "0x%p, %llu, %s",
		p,
		*p,
		IS_ALIGNED(p, sizeof(uint64_t*)) ? "aligned" : "not aligned"
		log_end;

	return true;
}

/// @brief
bool test_create_string_from_buffer()
{
	//
	//	char 배열로부터 지정된 사이즈만큼만 복사해서 string 객체 생성하기
	//
	char buf[128] = { 0x00 };
	RtlCopyMemory(&buf[0], "abcd", strlen("abcd"));
	RtlCopyMemory(&buf[16], "defg", strlen("defg"));

	std::string abcde(&buf[0], strlen("abcd"));
	std::string empty(&buf[8], _null_stringa.size() * sizeof(char));
	std::string defg(&buf[16], strlen("abcd"));
	log_info "%s(%u), %s(%u), %s(%u)",
		abcde.c_str(), abcde.size(),
		empty.c_str(), empty.size(),
		defg.c_str(), defg.size()
		log_end;

	//
	//
	//

	wchar_t bufw[128] = { 0x00 };
	RtlCopyMemory(&bufw[0], L"abcd", wcslen(L"abcd") * sizeof(wchar_t));
	RtlCopyMemory(&bufw[16], L"defg", wcslen(L"defg") * sizeof(wchar_t));

	std::wstring wabcde(&bufw[0], wcslen(L"abcd"));
	std::wstring wempty(&bufw[8], wcslen(_null_stringw.c_str()));
	std::wstring wdefg(&bufw[16], wcslen(L"defg"));
	log_info "%ws(%u), %ws(%u), %ws(%u)",
		wabcde.c_str(), wabcde.size(),
		wempty.c_str(), wempty.size(),
		wdefg.c_str(), wdefg.size()
		log_end;

	//
	//	std::string.length(), size()
	//		- 문자의 count 를 리턴, 두메소드 동일
	//
	std::wstring tests = L"0123456789";
	log_info "%ws, length=%u, size=%u",
		tests.c_str(),
		tests.length(),
		tests.size()
		log_end;

	//
	//	std::string.assign()
	//
	char* src = "0123456789";
	std::string assignee;
	std::string r = assignee.assign(&src[0], 4);
	log_info
		"[*] assignee.assign(src[0], 4)\n"
		"	return	=%s \n"
		"	assignee=%s",
		r.c_str(),
		assignee.c_str()
		log_end;

	wchar_t* wsrc = L"0123456789";
	std::wstring wassignee;
	std::wstring wr = wassignee.assign(&wsrc[0], 4);
	log_info
		"[*] assignee.assign(src[0], 4)\n"
		"	return	=%ws \n"
		"	assignee=%ws",
		wr.c_str(),
		wassignee.c_str()
		log_end;

	std::string create(&src[0], 4);
	_ASSERTE(0 == create.compare("0123"));
	return true;
}

/// StopWatch 클래스 테스트
bool test_stop_watch()
{
	StopWatch sw;
	sw.Start();
	Sleep(1000);
	sw.Stop();
	log_info "%f secs, %f msecs elapsed.",
		sw.GetDurationSecond(),
		sw.GetDurationMilliSecond()
		log_end;
	return true;
}

/// @brief	bitfield structure memory layout 확인
bool test_bit_field()
{
	typedef struct _bfs
	{
		BYTE    a: 1;
		BYTE    b: 1;
		BYTE    c: 1;
		BYTE    d: 4;
		BYTE    e: 1;

		BYTE    f: 4;
		BYTE    g: 1;
		BYTE    h: 1;
		BYTE    i: 1;
		BYTE    j: 1;
	} bfs;

	bfs v = {
		0b0,
		0b1,
		0b0,
		0b1111,
		0b0,

		0b1111,
		0b0,
		0b1,
		0b0,
		0b1
	};

	// memory layout
	// 0 1 1 1 1 0 1 0		1 0 1 0 1 1 1 1
	// e ---d--- c b a      j i h g ---f---

	return true;
}

/// @brief	
bool test_interlock_operation()
{
	const int64_t v_true = 1LL;
	const int64_t v_false = 0LL;
	int64_t v_value = v_false;

	//
	//	v_value 가 특정 값인지 검사
	//
	//	value == InterlockedCompareExchange64(&dest, value, value) 라면 같은 값
	//	value != InterlockedCompareExchange64(&dest, value, value) 라면 다른 값
	//
	if (v_false == InterlockedCompareExchange64(&v_value, v_false, v_false))
	{
		log_info "value is %lld", v_false log_end;
	}

	if (v_true != InterlockedCompareExchange64(&v_value, v_true, v_true))
	{
		log_info "value is not %lld", v_true log_end;
	}
	
	//
	//	특정 값이라면 다른 값으로 변경
	//
	int64_t prev = InterlockedCompareExchange64(&v_value, v_true, v_false);
	_ASSERTE(prev == v_false);
	_ASSERTE(v_value == v_true);
	log_info "value chagned. 0x%016x -> 0x%016x", prev, v_value log_end;

	return true;
}

/// @brief	Auto/Manual Reset event 테스트
bool test_auto_manual_reset_event()
{
	//
	//	Auto reset event 에 ResetEvent() 를 호출하면 
	//	Signal -> Non signal 로 변하는지 확인하기
	//

	//	Auto reset event 생성
	HANDLE hevent = CreateEventW(nullptr, 
								 FALSE,		// Auto reset event
								 FALSE,		// Non-signal state
								 L"AutoResetEvent");
	_ASSERTE(nullptr != hevent);

	//	Non-signal state 이므로 timeout 이 발생
	DWORD wr = WaitForSingleObject(hevent, 100);
	_ASSERTE(wr == WAIT_TIMEOUT);

	//	Signal state 로 변경
	//	WaitForSingleObject() 에 의해 Non-Signal state 로 자동 변환됨
	SetEvent(hevent);
	wr = WaitForSingleObject(hevent, 100);
	_ASSERTE(wr == WAIT_OBJECT_0);


	//	Signal state 로 변경
	//	ResetEvent() 에 의해서 다시 Non-signal state 로 변환
	//	Wait 함수는 timeout 발생
	SetEvent(hevent);
	ResetEvent(hevent);
	wr = WaitForSingleObject(hevent, 100);
	_ASSERTE(wr == WAIT_TIMEOUT);

	return true;
}

/// @brief 
bool test_get_module_dirEx()
{
	//
	//	실행 모듈(exe, dll)을 파라미터로 전달한 경우 문제없음
	//
	std::wstring path = get_module_dirEx(get_current_module_pathEx().c_str());
	log_info
		"in  : %ws\n"
		"out : %ws",
		get_current_module_pathEx().c_str(),
		path.c_str()
		log_end;

	//
	//	실행 모듈이 아닌 다른경로를 넣었을 경우, 현재 프로그램의 경로가 리턴됨
	//
	path = get_module_dirEx(L"c:\\windows\\system32\\boot.ini");
	log_info
		"in  : %ws\n"
		"out : %ws",
		L"c:\\windows\\system32\\boot.ini",
		path.c_str()
		log_end;

	//
	//	실행 모듈이 아닌 경우 directory_from_file_pathw() 함수 사용
	//
	path = directory_from_file_pathw(L"c:\\windows\\system32\\boot.ini");
	_ASSERTE(0 == path.compare(L"c:\\windows\\system32"));
	log_info
		"in  : %ws\n"
		"out : %ws",
		L"c:\\windows\\system32\\boot.ini",
		path.c_str()
		log_end;
	return true;
}

/// @brief	
bool test_read_line()
{
	uint32_t num = 0;
	read_line(L"c:\\work.monster\\_MyLib\\_MyLib_test.cpp",
					   [&](const char* line)->bool 
	{
		if (line)
		{
			log_info
				"%u, %s",
				num++,
				line
				log_end;
		}

		return true;
	});

	return true;
}

/// @brief	
bool test_zip_unzip()
{
	_mem_dump_console
	_mem_check_begin
	{
		//
		//	현재 디렉토리에 
		//	- tmp 폴더를 만들고 파일들을 생성
		//	- tmp 폴더를 tmp.zip 으로 압축
		//	- tmp 폴더 삭제
		//	- tmp.zip 을 tmp 폴더에 풀고
		//	- tmp.zip 삭제
		//	- tmp 폴더 삭제
		//	  

		std::wstringstream wss;
		wss << get_current_module_dirEx() << L"\\tmp";

		if (is_file_existsW(wss.str().c_str()))
		{
			if (!WUDeleteDirectoryW(wss.str().c_str()))
			{
				_ASSERTE(!"WUDeleteDirectoryW() failed.");
			}
		}
		_ASSERTE(WUCreateDirectory(wss.str().c_str()));

		for (int i = 0; i < 10; ++i)
		{
			std::wstring path =
				wss.str() + L"\\" + std::to_wstring(i) + L".txt";

			HANDLE h = open_file_to_write(path.c_str());
			write_to_filew(h, L"ttttttttttttttttttest....");
			CloseHandle(h);
		}

		// tmp.zip 파일 생성
		std::stringstream ss;
		ss << WcsToMbsEx(get_current_module_dirEx().c_str())
			<< "\\tmp.zip";
		{
			libzippp::ZipArchive zf(ss.str().c_str());
			_ASSERTE(true == zf.open(libzippp::ZipArchive::Write));

			for (int i = 0; i < 10; ++i)
			{
				std::wstring path =
					wss.str() + L"\\" + std::to_wstring(i) + L".txt";
				zf.addFile(std::to_string(i) + ".txt",
						   WcsToMbsEx(path));
			}

			zf.close();
		}

		// tmp 폴더 삭제 후 다시 생성
		_ASSERTE(WUDeleteDirectoryW(wss.str().c_str()));
		_ASSERTE(WUCreateDirectory(wss.str().c_str()));

		// tmp.zip -> /tmp 에 압축 해제
		{
			libzippp::ZipArchive zf(ss.str().c_str());
			_ASSERTE(true == zf.open(libzippp::ZipArchive::ReadOnly));

			auto entries = zf.getEntries();
			for (const libzippp::ZipEntry& entry : entries)
			{
				std::wstring path = 
					wss.str() + L"\\" + MbsToWcsEx(entry.getName());
				HANDLE h = open_file_to_write(path.c_str());
				_ASSERTE(INVALID_HANDLE_VALUE != h);
				if (h != INVALID_HANDLE_VALUE)
				{
					if (entry.getSize() > 0)
					{
						//
						//	!!중요!!
						//	readAsBinary() 는 내부에서 new char[] 로 
						//	메모리를 할당후 리턴하므로 delete [] 로 소멸한다.
						//
						void_ptr vp(entry.readAsBinary(), [](void* p)
						{
							if (nullptr != p) delete[] p;
						});

						if (vp)
						{
							DWORD bytes_written = 0;
							_ASSERTE(WriteFile(h,
											   vp.get(),
											   (DWORD)entry.getSize(),
											   &bytes_written,
											   nullptr));
						}
					}
					CloseHandle(h);
				}
			}	
			zf.close();

			// tmp.zip 삭제
			DeleteFileA(ss.str().c_str());

			// 
			_ASSERTE(is_file_existsW(wss.str().c_str()));
			_ASSERTE(WUDeleteDirectoryW(wss.str().c_str()));
		}
	}
	_mem_check_end;

	return true;
}

bool test_clear_stringsstream()
{
	_mem_check_begin
	{
		std::wstringstream ws;
		ws << L"test............................test";
		clear_sstream<std::wstringstream>(ws);

		std::stringstream ss;
		ss << "Test................................Test";
		clear_sstream<std::stringstream>(ss);
	}
	_mem_check_end;

	return true;
}

bool test_print_percent()
{
	int a = 10;
	int b = 4;
	uint32_t p = get_percentage(b, a);
	_ASSERTE(p == 40);
	log_info "%u%%", p log_end;

	p = get_percentage(b, 0);
	_ASSERTE(p == 0);
	return true;
}


#pragma warning(push)
#pragma warning(disable: 4996)

bool ptcb_get_proc_extinfo(_In_ const process* const process_info)
{
	bool succeeded = false;
	psid_info user_sid = nullptr;
	std::list<pgroup_sid_info> groups;
	std::list<pprivilege_info> privileges;
	do
	{
		uint32_t _pid = process_info->pid();

		///	Open process handle with PROCESS_QUERY_LIMITED_INFORMATION 
		handle_ptr proc_handle(
			OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,
						FALSE,
						_pid),
			[](_In_ HANDLE handle)
			{
				if (NULL != handle) { CloseHandle(handle); }
			});
		if (NULL == proc_handle.get())
		{
			///	프로세스 핸들을 획득하지 못하거나, 토큰에 접근하지 못하는 경우
			///	확장정보는 없는 것으로 간주한다. 
			break;
		}

		///	Open token handle
		HANDLE th;
		if (TRUE != OpenProcessToken(proc_handle.get(),
									 TOKEN_QUERY,
									 &th))
		{
			///	프로세스 핸들을 획득하지 못하거나, 토큰에 접근하지 못하는 경우
			///	확장정보는 없는 것으로 간주한다. 
			break;
		}
		handle_ptr token_handle(th, [](_In_ HANDLE th) {CloseHandle(th); });

		user_sid = get_process_user(token_handle.get());
		if (nullptr == user_sid)
		{
			/// NOP
		}

		if (true != get_process_group(token_handle.get(),
									  groups))
		{
			/// NOP
		}

		if (true != get_process_privilege(token_handle.get(),
										  privileges))
		{
			/// NOP
		}

		succeeded = true;

	} while (false);

	// cleanup
	if (nullptr != user_sid)
	{
		delete user_sid;
		user_sid = nullptr;
	}

	std::for_each(groups.cbegin(), groups.cend(),
				  [](pgroup_sid_info group)
				  {
					  _ASSERTE(nullptr != group);
					  delete group;
				  });
	groups.clear();

	std::for_each(privileges.cbegin(), privileges.cend(),
				  [](pprivilege_info privilege)
				  {
					  _ASSERTE(nullptr != privilege);
					  delete privilege;
				  });
	privileges.clear();

	// ret
	if (succeeded)
	{
		/*log_info "[SUCCESS] pid = %u, name = %ws, path = %ws",
			process_info->pid(),
			process_info->process_name(),
			process_info->process_path()
			log_end*/
	}
	else
	{
		log_info "[FAILED ] pid = %u, name = %ws, path = %ws",
			process_info->pid(),
			process_info->process_name(),
			process_info->process_path()
			log_end
	}

	return true;		//<!
}

#pragma warning(pop)

bool test_get_sid()
{
	_mem_check_begin
	{
		cprocess_tree pt;
		if (!pt.build_process_tree(true))
		{
			log_err "build_process_tree() failed." log_end;
			return false;
		}

		for (int i = 0; i < 512; ++i)
		{
			pt.iterate_process(ptcb_get_proc_extinfo);
		}		

		// test 2

		for (int i = 0; i < 512; ++i)
		{
			psid_info sid_info;
			sid_info = get_file_owner(get_current_module_pathEx().c_str());
			_ASSERTE(nullptr != sid_info);
			//log_info "name=monster_test.exe, sid=%ws", sid_info->_sid.c_str() log_end;
			delete sid_info;
		}
	}
	_mem_check_end;
	return true;
}

bool test_std_string_find()
{
	_mem_check_begin
	{
		struct _test_data {
			const char* source;
			const char* token;
			const int count;

		} const test_data [] = {
			{
				"abc | def | cde | xyz",
				"|",
				4
			},


			// source 가 empty 인 경우 빈 리스트가 리턴
			{
				"",
				"|",
				0
			},

			// token 이 더 긴경우 source 문자열 리스트 리턴
			{
				"abcde",
				"aaaaaaaaaaaaaaa",
				1
			},

			// source 와 token 의 길이가 같은 경우 source 문자열 리스트 리턴
			{
				"abcde",
				"abcde",
				1
			},

			// source 와 token 의 길이가 같은 경우 source 문자열 리스트 리턴 (문자열이 일치하지 않아도..)
			{
				"abcde",
				"abcdX",
				1
			},

			// token 이 연속되는 경우 token 은 반환값에 포함되지 않는다.
			{
				"abcdeFabcdeabcdeabcdeFFFF",
				"abcde",
				2
			},

			// token 이 공백문자열인 경우 remove_space 옵션을 무시되며
			// token 자체가 공백이기 때문에 space 는 제외한 나머지만 리턴됨
			{
				"  abcde       abcde abcd",
				" ",
				3
			},
		};
		
		for (int i = 0; i < sizeof(test_data) / sizeof(_test_data); ++i)
		{
			auto out = split_string_a(test_data[i].source, test_data[i].token, true);
			for (const auto& s : out)
			{
				log_info "%s", s.c_str() log_end;
			}

			_ASSERTE(out.size() == (size_t)test_data[i].count);
		}
	}
	_mem_check_end;

	return true;
}


/**
 * @brief
 * @param
 * @see
 * @remarks
 * @code
 * @endcode
 * @return
**/
int _tmain(int argc, _TCHAR* argv[])
{
	do
	{
		if (argc == 1)
		{
			run_test();
		}
		else
		{
			//
			//	mylib.exe /filetime_to_str 131618627540824506
			//
			if (argc == 3 && (0 == _wcsicmp(&argv[1][1], L"filetime_to_str")))
			{
				uint64_t ftime;
#pragma warning(push)
#pragma warning(disable: 4996)	// wstr_to_uint64() is deprecated
				bool converted = wstr_to_uint64(argv[2], ftime);
#pragma warning(pop)
				if (true != converted)
				{
					log_err "wstr_to_uint64() failed. str=%ws",
						argv[2]
						log_end;					
				}
				else
				{
					log_info
						"Input=%llu, Local Time=%s",
						ftime,
						file_time_to_str(ftime, true, true).c_str()
						log_end;
				}
			}

			//
			//	mylib.exe /ip_to_netint 192.168.0.1
			//
			else if (argc == 3 && (0 == _wcsicmp(&argv[1][1], L"ip_to_netint")))
			{
				wchar_t* ip_str = argv[2];
				uint32_t ip;
				if (!str_to_ipv4(ip_str, ip))
				{
					log_err
						"str_to_ipv4() failed. Input=%ws",
						ip_str
						log_end;
				}
				else
				{
					log_info
						"Input=%ws, IP(network bytes order)=%u",
						ip_str,
						ip
						log_end;
				}				
			}
			//
			//	mylib.exe /session_info
			//
			else if (argc == 2 && (0 == _wcsicmp(&argv[1][1], L"session_info")))
			{
				DWORD console_session_id = WTSGetActiveConsoleSessionId();
				DWORD process_session_id = 0xffffffff;
				if (!ProcessIdToSessionId(GetCurrentProcessId(), &process_session_id))
				{
					log_err
						"ProcessIdToSessionId() failed. gle=%u",
						GetLastError()
						log_end;
				}
				else
				{
					log_info
						"\n"\
						"Active console session  id=%u \n"
						"Current process session id=%u ",
						console_session_id,
						process_session_id
						log_end;
				}
			}
			//
			//	mylib.exe /test_name_converter
			//	NameConverter 테스트만 실행하고, 실패하면 1 을 리턴한다.
			//
			else if (argc == 2 && (0 == _wcsicmp(&argv[1][1], L"test_name_converter")))
			{
				LogConfig log_config;
				log_config.log_to = LOG_TO_CONSOLE;
				log_config.use_async_file = false;
				log_initialize(log_config);

				bool table_ok = test_NameConverter_table();
				bool reload_ok = test_NameConverter_failed_reload_keeps_state();
				bool open_ok = test_NameConverter_globalroot_open();
				log_finalize();
				return (table_ok && reload_ok && open_ok) ? 0 : 1;
			}
			else
			{
				log_err
					"\nUsage:\n\n"\
					"%ws /?	show help \n"\
					"%ws /filetime_to_str 131618627540824506\n"\
					"%ws /ip_to_netint 192.168.0.1\n"\
					"%ws /session_info \n"\
					"%ws /test_name_converter \n",
					argv[0],
					argv[0],
					argv[0],
					argv[0],
					argv[0]
					log_end;
			}
		}
	} while (false);
}


