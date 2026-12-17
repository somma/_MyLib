/**
 * @file    nt path name -> win32 name converter
 * @brief   
 * @ref     https://msdn.microsoft.com/ko-kr/library/windows/desktop/aa385453(v=vs.85).aspx
 *          https://msdn.microsoft.com/windows/hardware/drivers/ifs/support-for-unc-naming-and-mup
 *          http://pdh11.blogspot.kr/2009/05/pathcanonicalize-versus-what-it-says-on.html
 *          https://github.com/processhacker2/processhacker2/blob/master/phlib/native.c
 * @author  Yonhgwhan, Roh (fixbrain@gmail.com)
 * @date    2016.06.14 15:36 created.
 * @copyright All rights reserved by Yonghwan, Roh.
**/
#include "stdafx.h"
#include "_MyLib/src/Win32Utils.h"
#include "_MyLib/src/nt_name_conv.h"
#include "_MyLib/src/Singleton.h"

/// @brief  Remove the trailing `\` of a network provider device name
///         (`\Device\RdpDr\` -> `\Device\RdpDr`), so a prefix check can
///         require the boundary itself.
/// @param  device_name     a network provider device name
/// @return the name without trailing `\`
static std::wstring normalize_mup_device_name(_In_ const std::wstring& device_name)
{
	std::wstring normalized = device_name;
	while (!normalized.empty() && normalized.back() == L'\\')
	{
		normalized.pop_back();
	}
	return normalized;
}

/// @brief  `path` starts with `device` (case-insensitive) and the next
///         character is `\` or the end of the string.
///         `\Device\Mup\a`, `\Device\Mup` match `\Device\Mup`;
///         `\Device\MupX\a` does not.
/// @param  path    the NUL-terminated path to check
/// @param  device  the device name, without a trailing `\`
/// @return true when `path` starts with `device` at a `\` boundary;
///         false otherwise, and always for an empty `device`
static bool has_device_prefix(_In_ const wchar_t* path, _In_ const std::wstring& device)
{
	size_t len = device.size();
	if (0 == len) return false;

	//	_wcsnicmp() returns 0 only when `path` has at least `len` characters,
	//	so path[len] is in bounds.
	if (0 != _wcsnicmp(path, device.c_str(), len)) return false;
	return (path[len] == L'\0' || path[len] == L'\\');
}

/// @brief  Length of the device part of an NT name: the characters before
///         the third `\`, or the whole string when it has fewer.
///         `\Device\HarddiskVolume4\Windows` -> 23 (`\Device\HarddiskVolume4`)
///         `\Device\HarddiskVolume4`         -> 23
/// @param  nt_name     the NUL-terminated NT name
/// @return the number of characters before the third `\`
static size_t device_part_length(_In_ const wchar_t* nt_name)
{
	uint32_t met_count = 0;
	size_t i = 0;
	for (i = 0; nt_name[i] != L'\0'; ++i)
	{
		if (nt_name[i] == L'\\')
		{
			if (++met_count == 3) break;
		}
	}
	return i;
}


/// @brief  
bool NameConverter::load(_In_ bool force_reload)
{
	std::lock_guard<std::mutex> lock(_lock);
	if (true == _loaded && true != force_reload) return true;
		
	//
	//	Build the new state in locals and swap it in only when every step
	//	succeeds. A failed reload keeps the previous lists and `_loaded`.
	//
	std::wstring system_drive = _system_drive;
	std::wstring system_root = _system_root;
	if (true != load_env_values(system_drive, system_root))
	{
		log_err "load_env_values() failed. " log_end;
		return false;
	}

	std::list<std::unique_ptr<DosDeviceInfo>> dos_devices;
	if (true != update_dos_device_prefixes(dos_devices))
	{
		log_err "update_dos_device_prefixes() failed." log_end;
		return false;
	}

	std::list<std::wstring> mup_devices;
	if (true != update_mup_device_prefixes(mup_devices))
	{
		log_err "update_mup_device_prefixes() failed." log_end;
		return false;
	}

	_system_drive.swap(system_drive);
	_system_root.swap(system_root);
	_dos_devices.swap(dos_devices);
	_mup_devices.swap(mup_devices);
	_loaded = true;
	return true;
}

/// @brief  Load the converter from the given values instead of the machine state.
bool
NameConverter::load_with(
	_In_ const wchar_t* system_drive,
	_In_ const wchar_t* system_root,
	_In_ const std::vector<DosDeviceInfo>& dos_devices,
	_In_ const std::vector<std::wstring>& mup_devices
	)
{
	std::list<std::unique_ptr<DosDeviceInfo>> new_dos_devices;
	for (const auto& ddi : dos_devices)
	{
		std::wstring device_name = ddi._device_name;
		if (device_name.empty() || device_name.back() != L'\\')
		{
			device_name += L"\\";
		}
		new_dos_devices.push_back(
			std::make_unique<DosDeviceInfo>(ddi._logical_drive.c_str(),
											device_name.c_str(),
											ddi._drive_type,
											ddi._network_name.c_str()));
	}

	std::list<std::wstring> new_mup_devices;
	for (const auto& mup_device : mup_devices)
	{
		std::wstring device_name = normalize_mup_device_name(mup_device);
		if (!device_name.empty())
		{
			new_mup_devices.push_back(device_name);
		}
	}

	std::lock_guard<std::mutex> lock(_lock);
	_system_drive = to_lower_string(std::wstring(nullptr != system_drive ? system_drive : L""));
	_system_root = to_lower_string(std::wstring(nullptr != system_root ? system_root : L""));
	_dos_devices.swap(new_dos_devices);
	_mup_devices.swap(new_mup_devices);
	_loaded = true;
	return true;
}

/// @brief  nt path name 을 dos path name 으로 변환한다. 
///
///			\??\c:\windows\system32\abc.exe->c:\windows\system32\abc.exe
///			\Systemroot\abc.exe->C:\WINDOWS\abc.exe
///			system32\abc.exe->C:\WINDOWS\system32\abc.exe
///			\windows\system32\abc.exe->C:\WINDOWS\system32\abc.exe
///			x:\->x:\		(network mapped drive)
///			\Program Files\ -> c:\ProgramFiles
///			\Program Files (x86) -> c:\Program Files (x86)
///
///			\Device\Mup\1.1.1.1\abc.exe -> \\1.1.1.1\abc.exe
///			\Device\Unknown\aaaa.exe -> false (unknown device)
///			\device\lanmanredirector\;x:000000000008112d\192.168.153.144\sfr022\ -> \\192.168.153.144\sfr022\
///			\Device\Mup\192.168.153.144\sfr022\ -> \\192.168.153.144\sfr022\
///			\Device\WebDavRedirector\192.168.0.1\DavWWWRoot\ -> \\192.168.0.1\davwwwroot\
///			\Device\Mup\192.168.0.1\ -> \\192.168.0.1\
///			\Device\Mup\192.168.0.1\temp.*\ -> \\192.168.0.1\temp.*\
///			\Device\Mup\192.168.59.134\ADMIN$\PSEXESVC.EXE -> \\192.168.59.134\admin$\psexesvc.exe
///			\Device\Mup\; Csc\.\.\ -> \\?\GLOBALROOT\Device\csc\.\.\
///			\Device\Mup\;          WebDavRedirector\ -> \\?\GLOBALROOT\Device\webdavredirector\
///			\Device\Mup\; WebDavRedirector\192.168.0.1\DavWWWRoot\ -> \\?\GLOBALROOT\Device\webdavredirector\192.168.0.1\davwwwroot\
///			\Device\Mup, \Device\Mup\, \Device\Mup\;, \Device\LanmanRedirector\;Z:123\ -> false (no server)
///			\Device\Mup\; RdpDr\; :1\192.168.59.134\IPC$\ -> \\192.168.59.134\ipc$\
///			\Device\Floppy0\temp\123.txt -> false (unknown device)
///
///			\Device\HarddiskVolumeShadowCopy222 -> \\?\GLOBALROOT\Device\HarddiskVolumeShadowCopy222
///
///			A result that is still an NT device path is returned as
///			`\\?\GLOBALROOT\Device\...` (casing kept), never as `\Device\...`:
///			Win32 resolves a single leading `\` against the current drive.
///
///			\??\UNC\server\share\x -> \\server\share\x
///
///			`\\` 로 시작하는 Win32 경로는 그대로 리턴한다.
///				\\server\share\x, \\?\C:\x, \\?\UNC\server\share\x, \\.\PhysicalDrive0
///
///			볼륨 네임 또는 디바이스 네임이 없는 root 경로 접근인 경우 %SystemDrive% 를 붙여준다. 
///			(알지 못하는 형태이고, `\` 로 시작하는 경로명의 경우)
///				\Users\ -> c:\users
///				\UnknownPath -> c:\UnknownPath
///				\Program Files -> c:\Program Files
///				\Program Files (x86) -> c:\Program Files (x86)
///				\windows -> c:\windows
bool
NameConverter::get_canon_name(
	_In_ const wchar_t* file_name, 
	_Out_ std::wstring& canonical_file_name
	)
{
    _ASSERTE(NULL != file_name);
	if (NULL == file_name) return false;

	if (!load(false)) return false;

    uint32_t cch_file_name = (uint32_t)wcslen(file_name);
    uint32_t cch_canon_file = 0;
    
	//
	//	\Device\HardDiskVolume1\... -> c:\...
	//
	if (true == lstrnicmp(file_name, L"\\device"))
	{
		std::wstring resolved;
		if (true != resolve_device_prefix(file_name, resolved))
		{
			return false;
		}

		//
		//	A result that is still an NT device path (shadow copy, `\Device\csc\`,
		//	`\Device\webdavredirector\`) must not be returned as `\Device\...`:
		//	Win32 reads a path with a single leading `\` against the current
		//	drive (C:\Device\...), where anyone can create a decoy file.
		//	`\\?\GLOBALROOT\Device\...` opens the device itself.
		//
		if (resolved.size() >= 1 && resolved[0] == L'\\' &&
			(resolved.size() < 2 || resolved[1] != L'\\'))
		{
			canonical_file_name = _global_root_prefix;
			canonical_file_name += resolved;
		}
		else
		{
			canonical_file_name = resolved;
		}
		return true;
	}

	//
    //	"\??\" refers to \GLOBAL??\. Just remove it.
	//
    else if (true == lstrnicmp(file_name, L"\\??\\"))
    {
		//
		//	"\??\UNC\server\share" is the NT form of "\\server\share".
		//
		if (true == lstrnicmp(file_name, L"\\??\\UNC\\"))
		{
			canonical_file_name = L"\\\\";
			canonical_file_name += &file_name[8];
			return true;
		}

        cch_canon_file = cch_file_name - 4;
		wchar_ptr canon_file(
			(wchar_t*)malloc((cch_canon_file + 1) * sizeof(wchar_t)), 
			[](wchar_t* p) {
				if (nullptr != p)
				{
					free(p);
				}
		});
        if (nullptr == canon_file.get())
		{
			log_err "Not enough memory. size=%u", 
				(cch_canon_file + 1) * sizeof(wchar_t)
				log_end;
			return false;
		}

        RtlCopyMemory(canon_file.get(), &file_name[4], (cch_canon_file * sizeof(wchar_t)));
        canon_file.get()[cch_canon_file] = 0x0000;
		canonical_file_name = canon_file.get();
		return true;
    }
	
	//
    //	"\SystemRoot" means "C:\Windows".    
	//
    else if (true == lstrnicmp(file_name, L"\\SystemRoot"))
    {
        cch_canon_file = (cch_file_name - 11) + (uint32_t)_system_root.size();        
		wchar_ptr canon_file(
			(wchar_t*)malloc((cch_canon_file + 1) * sizeof(wchar_t)),
			[](wchar_t* p) 
		{		
			if (nullptr != p)
			{
				free(p);
			}
		});
		if (nullptr == canon_file.get())
		{
			log_err "Not enough memory. size=%u",
				(cch_canon_file + 1) * sizeof(wchar_t)
				log_end;
			return false;
		}

        RtlCopyMemory(canon_file.get(), _system_root.c_str(), (_system_root.size() * sizeof(wchar_t)));
        RtlCopyMemory(&canon_file.get()[_system_root.size()], &file_name[11], (cch_file_name - 11) * sizeof(wchar_t));
        canon_file.get()[cch_canon_file] = 0x0000;
		canonical_file_name = canon_file.get();
		return true;
    }

	//
    //	"system32\" means "C:\Windows\system32\"
	//
    else if (true == lstrnicmp(file_name, L"system32\\"))
    {
		std::wstringstream strm;
		strm << _system_root << L"\\" << file_name;
		canonical_file_name = strm.str();
		return true;
    }

	//
	//	볼륨네임 또는 디바이스 네임 없는 root 경로 접근은
	//	%SystemDrive% 를 붙여준다. 
	//
	//	\windows -> c:\windows
	//	\Program Files, \Program Files (x86) -> c:\Program Files...
	//	\Users -> c:\Users
	//	...
	//
	//	A path that starts with `\\` is already a Win32 path; return it as is
	//	(\\server\share, \\?\C:\, \\?\UNC\server\share, \\.\PhysicalDrive0 ...).
	//	Prepending %SystemDrive% would make `c:\\server\share`, which is no path.
	//	The `\\?\` and `\\.\` prefixes are not stripped here.
	//
	else if (file_name[0] == L'\\' && file_name[1] == L'\\')
	{
		canonical_file_name = file_name;
		return true;
	}
	else if (file_name[0] == L'\\')
	{
		std::wstringstream strm;
		strm << _system_drive << file_name;
		canonical_file_name = strm.str();
		return true;
	}
	else
    {
        // unknown
		return false;
    }
}

/// @brief  nt_name( ex. \Device\HarddiskVolume4\Windows\...\MicrosoftEdge.exe ) 
///         이 removeable drive 이면 true 를 리턴한다.
///			만일 nt_name 이 알수 없는 이름이라면  false 를 리턴한다. 
bool
NameConverter::is_removable_drive(
	_In_ const wchar_t* nt_name
	)
{
	_ASSERTE(NULL != nt_name);
	if (NULL == nt_name) return false;

	if (!load(false)) return false;

	//
	//	Compare the device part of nt_name: the characters before the third `\`.
	//
	//	ex) \Device\HarddiskVolume4\Windows -> \Device\HarddiskVolume4
	//      \Device\HarddiskVolume4         -> \Device\HarddiskVolume4
	//      \Device\HarddiskVolume455\xyz   -> \Device\HarddiskVolume455
	//
	//	_device_name always ends with `\` (`\device\harddiskvolume4\`), so it
	//	must be one character longer than the device part and match it; the
	//	length check keeps Volume4 from matching Volume44.
	//
	size_t cmp_count = device_part_length(nt_name);

	std::lock_guard<std::mutex> lock(_lock);
	for (const auto& drive_info : _dos_devices)
	{
		if (drive_info->_device_name.size() != cmp_count + 1 ||
			0 != _wcsnicmp(drive_info->_device_name.c_str(),
						   nt_name,
						   cmp_count))
		{
			continue;
		}

		return DRIVE_REMOVABLE == drive_info->_drive_type ? true : false;
	}

	return false;
}

/// @brief  nt_name( ex. \\Device\\Mup\\192.168.153.144\\sfr022\\ )
///         이 network 이면 true 를 리턴한다.
///			만일 nt_name 이 알수 없는 이름이라면  false 를 리턴한다.
///
///			true : \Device\Mup\..., 등록된 network provider device (\Device\LanmanRedirector\...),
///			       \\server\share, \\?\UNC\..., \\.\UNC\..., \??\UNC\...,
///			       \\?\GLOBALROOT\Device\Mup\..., \\.\GLOBALROOT\Device\Mup\...,
///			       \\?\GLOBALROOT\??\UNC\...
///			false: \\?\C:\, \\?\Volume{...}\, \\.\PhysicalDrive0, \\?, \\.,
///			       그 밖의 \\?\GLOBALROOT\... (shadow copy 포함)
///			network drive 로 매핑된 drive letter (Z:\) 는 판단하지 않는다.
bool
NameConverter::is_network_path(
	_In_ const wchar_t* nt_name
)
{
	_ASSERTE(NULL != nt_name);
	if (NULL == nt_name) return false;

	//
	//	\\?\GLOBALROOT\... and \\.\GLOBALROOT\... are NT paths behind a Win32
	//	prefix: check the NT path. \\?\UNC\ and \\.\UNC\ are UNC. Other `\\?`
	//	and `\\.` paths (\\?\C:\, \\?\Volume{...}\, \\.\PhysicalDrive0, `\\?`
	//	alone) are local. Any other `\\` path is \\server\share.
	//	A mapped drive letter (Z:\) is not checked here.
	//
	const wchar_t* device_path = nt_name;
	if (true == lstrnicmp(nt_name, L"\\\\?\\GLOBALROOT\\") ||
		true == lstrnicmp(nt_name, L"\\\\.\\GLOBALROOT\\"))
	{
		device_path = &nt_name[wcslen(_global_root_prefix)];
	}
	else if (true == lstrnicmp(nt_name, L"\\\\?\\UNC\\") ||
			 true == lstrnicmp(nt_name, L"\\\\.\\UNC\\"))
	{
		return true;
	}
	else if (nt_name[0] == L'\\' && nt_name[1] == L'\\')
	{
		if ((nt_name[2] == L'?' || nt_name[2] == L'.') &&
			(nt_name[3] == L'\\' || nt_name[3] == L'\0'))
		{
			return false;
		}
		return (nt_name[2] != L'\0' && nt_name[2] != L'\\');
	}

	//
	//	\??\UNC\server\share
	//
	if (true == lstrnicmp(device_path, L"\\??\\UNC\\"))
	{
		return true;
	}

	if (!load(false)) return false;

	std::lock_guard<std::mutex> lock(_lock);
	for (const auto& mup_device : _mup_devices)
	{
		if (has_device_prefix(device_path, mup_device))
		{
			return true;
		}
	}

	return false;
}

/// @brief	DosDevice 를 iterate 한다.
///			callback 함수가 false 를 리턴하면 iterate 를 중지하고
///			리턴한다. 
bool 
NameConverter::iterate_dos_devices(
	_In_ iterate_dos_device_callback callback,
	_In_ ULONG_PTR tag
	)
{
	_ASSERTE(nullptr != callback);
	if (nullptr == callback) return false;

	if (!load(false)) return false;

	std::lock_guard<std::mutex> lock(_lock);
	for (const auto& ddi : _dos_devices)
	{
		if (!callback(ddi.get(), tag))
		{
			log_dbg "Iterate canceled." log_end;
			return true;
		}
	}
	return true;
}

/// @brief	c:\windows\system32\test.txt -> \Device\HarddiskVolume1\windows\test.txt 로 변환
///
///			[warning]
///			c: (drive letter) -> \Device\HardDiskVolume1 (Device name) 변환은 
///			get_device_name_by_drive_name() 메소드 이용
bool
NameConverter::get_nt_path_by_dos_path(
	_In_ const wchar_t* dos_path, 
	_Out_ std::wstring& nt_device_path
	)
{
	_ASSERTE(dos_path);
	if (nullptr == dos_path) return false;

	if (!load(false)) return false;

	// 
	// dos_path 는 최소한 `c:\` 형식이어야 한다. 
	// 
	if (3 > wcslen(dos_path) || dos_path[2] != L'\\')
	{
		log_err "Invalid dos_path format. dos_path=%ws",
			dos_path
			log_end;
		return false;
	}

	bool found = false;
	std::wstringstream out_path;
	{
		std::lock_guard<std::mutex> lock(_lock);
		for (const auto& ddi : _dos_devices)
		{
			//
			//	`c:` 두 글자만 비교
			// 
			if (0 == _wcsnicmp(ddi->_logical_drive.c_str(), dos_path, 2))
			{
				out_path << ddi->_device_name;
				found = true;
				break;
			}
		}
	}
	
	if (true != found)
	{
		log_err "Can not find device name. dos_path=%ws",
			dos_path
			log_end;
		return false;
	}

	// 
	//	dos_path =                      c:\windows\system32\test.txt
	//	out_path = \device\harddiskvolume1\
	// 
	out_path << &dos_path[3];
	nt_device_path = out_path.str();
	return true;
}

/// @brief	c: (drive letter) -> \Device\HardDiskVolume1 (Device name) 변환
bool 
NameConverter::get_device_name_by_drive_letter(
	_In_ const wchar_t* drive_letter,
	_Out_ std::wstring& device_name
	)
{
	_ASSERTE(nullptr != drive_letter);
	if (nullptr == drive_letter) return false;
	
	if (!load(false)) return false;

	// 
	// drive_letter 는 반드시 `c:` 형식이어야 한다. 
	// 
	if (2 != wcslen(drive_letter) || drive_letter[1] != L':')
	{
		log_err "Invalid drive letter. drive_letter=%ws",
			drive_letter
			log_end;
		return false;
	}

	bool found = false;	
	{
		std::lock_guard<std::mutex> lock(_lock);
		for (const auto& ddi : _dos_devices)
		{
			//
			//	`c:` 두 글자만 비교
			// 
			if (0 == _wcsnicmp(ddi->_logical_drive.c_str(), drive_letter, 2))
			{
				//
				//	ddi._device_name 은 항상 `\` 종료되기 때문에 마지막 `\` 문자를
				//	제거해서 리턴한다. 
				//
				device_name = ddi->_device_name.substr(0, 
													   ddi->_device_name.size() - 1);
				found = true;
				break;
			}
		}
	}
	
	if (true != found)
	{
		log_err "Can not find device name. drive letter=%ws",
			drive_letter
			log_end;
		return false;
	}

	return true;
}

/// @brief	nt device name 문자열을 받아서 drive letter 를 리턴한다. 
///	@param	device_name		
///				1) \Device\HardDiskVolume1\windows\system32\calc.exe
///				2) \Device\HardDiskVolume1\
///				3) \Device\HardDiskVolume1
///				형태의 입력을 모두 수용한다. 
///				1), 2) 형태 입력인 경우 `\Device\HardDiskVolume1\` 부분만 사용한다. 
/// @prarm	device_name 에 매칭되는 `c:` 형태의 드라이브 레터를 리턴한다.
bool 
NameConverter::get_drive_letter_by_device_name(
	_In_ const wchar_t* device_name,
	_Out_ std::wstring& drive_letter
	)
{
	_ASSERTE(nullptr != device_name);
	if (nullptr == device_name) return false;
	
	if (!load(false)) return false;

	// 
	//	device name 을 정규화한다.
	// 
	//  - \Device, Device 등 '\' 가 2개 미만이면 invalid input
	//	- \Device\HarddiskVolume4 라면 \Device\HarddiskVolume4\ 로 변환
	//  - \Device\HarddiskVolume4\, \Device\HarddiskVolume4\aaa 라면 
	//	  \Device\HarddiskVolume4\ 까지만 사용
	//
	int32_t back_slash_count = 0;
	int32_t compare_count = 0;
	int32_t max_count = (int32_t)wcslen(device_name);
	for (compare_count = 0; compare_count <= max_count; ++compare_count)
	{
		if (back_slash_count == 3) break;
		if (device_name[compare_count] == L'\\')
		{
			++back_slash_count;
		}
	}
	compare_count = std::min(max_count, compare_count);

 	if (back_slash_count < 2 || compare_count < 0)
	{
		log_err "Invalid device name format. device_name=%ws", device_name log_end;
		return false;
	}

	bool found = false;
	std::lock_guard<std::mutex> lock(_lock);
	for (const auto& ddi : _dos_devices)
	{
		if (0 != _wcsnicmp(ddi->_device_name.c_str(), device_name, compare_count))
		{
			continue;
		}

		// 
		//	compare_count 만큼만 비교하기 때문에 \Device\HarddiskVolume4 형태의 입력인 경우
		//	\Device\HarddiskVolume4\ 와 \Device\HarddiskVolume44\ 두 개 모두 매칭될 수 있다.
		//	따라서 현재 매칭된 DosDeviceInfo::_device_name[compare_count+1] 가 \ 인지 확인해야 한다.
		// 
		if (back_slash_count == 2)
		{
			if (ddi->_device_name[compare_count+1] != L'\\')
			{
				found = true;
				drive_letter = ddi->_logical_drive;
				break;
			}
		}
		else
		{
			found = true;
			drive_letter = ddi->_logical_drive;
			break;
		}
	}

	if (true != found)
	{
		log_err "Can not find drive letter, device_name=%ws",
			device_name
			log_end;
		return false;
	}

	return true;
}

/// @brief  device prefix 를 인식, 적절히 변환해서 리턴한다. 
/// @remark dos_device prefix 의 경우
///             \device\harddiskvolume1\abc.exe -> c:\abc.exe
///
///          local drive 로 매핑된 경우 (DRIVE_REMOTE 타입 드라이브인 경우)
///             x: -> \\192.168.153.144\share 
///             
///         mup_device 의 경우
///             \device\mup\1.1.1.1\share\abc.exe -> \\1.1.1.1\share\abc.exe
bool 
NameConverter::resolve_device_prefix(
	_In_ const wchar_t* file_name,
	_Out_ std::wstring& resolved_file_name
)
{
	_ASSERTE(NULL != file_name);
	if (NULL == file_name || file_name[0] != L'\\') return false;


	// file_name 문자열 정규화 
	//
	//  \\Device, Device 등 '\' 가 2개 미만이면 invalid input
	//  \\Device\\HarddiskVolume4    라면 \\Device\\HarddiskVolume4\\ 로 변환
	//  \\Device\\HarddiskVolume4\\, \\Device\\HarddiskVolume4\\aaa 라면 그대로 사용
	uint32_t cmp_count = 0;
	uint32_t met_count = 0;
	uint32_t max_count = (uint32_t)wcslen(file_name);
	for (cmp_count = 0; cmp_count <= max_count; ++cmp_count)
	{
		if (met_count == 3) break;
		if (file_name[cmp_count] == L'\\')
		{
			++met_count;
		}
	}

	std::wstringstream strm;
	switch (met_count)
	{
	case 0:
	case 1:
		log_err "invalid nt_name, nt_name=%ws", file_name log_end;
		return false;
	case 2:
		// '\' 하나 더 붙여준다.            
		strm << file_name << L"\\";
		break;
	case 3:
		strm << file_name;
		break;
	}

	std::wstring revised_file_name = strm.str();
	std::wstring small_rfn = to_lower_string(revised_file_name);

	//
	// #0, \Device\HarddiskVolumeShadowCopy 라면 그대로 리턴한다.
	//	get_canon_name() adds the `\\?\GLOBALROOT` prefix.
	//
	if (lstrnicmp(small_rfn.c_str(), L"\\Device\\HarddiskVolumeShadowCopy", true))
	{
		resolved_file_name = file_name;
		return true;
	}

	std::lock_guard<std::mutex> lock(this->_lock);

	//
	//	#1, is this a dos device?
	// 	
    for (const auto& dos_device : _dos_devices)
    {
		// 
        //	\Device\HarddiskVolume1, \Device\HarddiskVolume11 이 매칭되지 않도록
        //	dos_device._device_name 필드는 `\Device\HarddiskVolume1\` 처럼 `\` 로 끝난다.
		//

		std::wstring smal_dn = to_lower_string(dos_device->_device_name);
        size_t pos = small_rfn.find(smal_dn);
        if (pos == 0)
        {
            if (DRIVE_REMOTE == dos_device->_drive_type)
            {
                resolved_file_name = dos_device->_network_name;
                resolved_file_name += L"\\";
                resolved_file_name += revised_file_name.substr(dos_device->_device_name.size(),
															   revised_file_name.size());

            }
            else
            {
                resolved_file_name = dos_device->_logical_drive;
                resolved_file_name += L"\\";
                resolved_file_name += revised_file_name.substr(dos_device->_device_name.size(),
															   revised_file_name.size());
            }

            return true;
        }
    }

	//
	//	#2. is this a mup device? (network providers)
	//  ';' 가 0개인 경우 mup prefix만 제거
	//				ex)	\Device\Mup\192.168.0.1\						->\\192.168.0.1\
	//		   1개인 경우 앞에 \\Device prefix 추가
	//				ex)	\Device\Mup\; WebDavRedirector\					-> \Device\WebDavRedirector\
	//				ex)	\Device\Mup\;      WebDavRedirector\			-> \Device\WebDavRedirector\
	//		   2개인 경우 앞에 \\Device prefix 추가
	//				ex)	\Device\Mup\; RdpDr\; :1\192.168.59.134\IPC$\	-> \\192.168.59.134\IPC$\
	//				ex)	\Device\Mup\; RdpDr\; :xxxx\192.168.59.134\IPC$\-> \\192.168.59.134\IPC$\
	//		   provider device (not \Device\Mup) 에 ';' 가 1개인 경우 `;` 다음 첫 `\` 까지 제거
	//				ex)	\Device\LanmanRedirector\;Z:000000000008112d\192.168.153.144\sfr022\
	//																	-> \\192.168.153.144\sfr022\
	//				ex)	\Device\RdpDr\;:1\192.168.59.134\IPC$\			-> \\192.168.59.134\IPC$\
	//
	//	Device names compare case-insensitively and must end at `\` or the end of
	//	the name (\Device\MupX is not \Device\Mup). A truncated name fails.
	//
	for (const auto& mup_device : _mup_devices)
	{
		if (!has_device_prefix(revised_file_name.c_str(), mup_device))
		{
			continue;
		}

		bool is_default_mup = (0 == _wcsicmp(mup_device.c_str(), _mup_path));
		resolved_file_name.clear();

		auto ltokens = split_string_w(small_rfn, L";", true);
		std::vector<std::wstring> tokens(ltokens.cbegin(), ltokens.cend());
		std::wstring mup_path;
		size_t pos = 0;
		switch (tokens.size())
		{
			case 1:
			{
				mup_path = tokens[0];
				pos = (uint32_t)wcslen(mup_device.c_str());

				if (std::string::npos == mup_path.find(_device_path))
				{
					resolved_file_name = L"\\";
				}
				break;
			}
			case 2:
			{
				mup_path = tokens[1];
				if (true != is_default_mup)
				{
					//	\Device\<Provider>\;<X:><LogonId>\server\share
					pos = mup_path.find(L'\\');
					resolved_file_name = L"\\";
					break;
				}

				pos = mup_path.find_first_not_of(L" ");

				if (std::string::npos == mup_path.find(_device_path))
				{
					resolved_file_name = _device_path;
				}
				break;
			}
			case 3:
			{
				mup_path = tokens[2];
				pos = mup_path.find(L'\\');

				if (std::string::npos == mup_path.find(_device_path))
				{
					resolved_file_name = L"\\";
				}
				break;
			}
			default:
			{
				return false;
			}
		}

		//	A truncated name (`\Device\Mup\;RdpDr\;:1`, `\Device\Mup\;` + spaces)
		//	has nothing left to convert.
		if (std::wstring::npos == pos || pos > mup_path.size())
		{
			log_err "invalid mup path, nt_name=%ws", file_name log_end;
			resolved_file_name.clear();
			return false;
		}

		//	A name without a server or device after the prefix (`\Device\Mup`,
		//	`\Device\Mup\;`, `\Device\Mup\;\`, `\Device\LanmanRedirector\;Z:123\`)
		//	is not a file path: `\\` + `\x` needs a server name, `\Device\` + `x`
		//	needs a device name.
		std::wstring rest = mup_path.substr(pos, mup_path.size());
		bool valid = true;
		if (0 == resolved_file_name.compare(L"\\"))
		{
			valid = (rest.size() >= 2 && rest[0] == L'\\' && rest[1] != L'\\');
		}
		else if (0 == resolved_file_name.compare(_device_path))
		{
			valid = (true != rest.empty() && rest[0] != L'\\');
		}
		if (true != valid)
		{
			log_err "invalid mup path, nt_name=%ws", file_name log_end;
			resolved_file_name.clear();
			return false;
		}

		resolved_file_name += rest;
		return true;
	}

    // #3, no match    
    return false;
}

/// @brief  %SystemDrive%, %SystemRoot% 를 읽는다. 읽지 못한 값은 그대로 둔다.
bool
NameConverter::load_env_values(
	_Inout_ std::wstring& system_drive,
	_Inout_ std::wstring& system_root
	)
{
	std::wstring value;

	//
	//	%SystemDrive% 환경변수 읽기
	//
	if (get_environment_value(L"%SystemDrive%", value))
	{
		system_drive = to_lower_string(value);
	}

	//
	//	%SystemRoot%
	//
	if (get_environment_value(L"%SystemRoot%", value))
	{
		system_root = to_lower_string(value);
	}

	return true;
}


/// @brief  드라이브 레터별 device name 목록을 dos_devices 에 채운다.
bool
NameConverter::update_dos_device_prefixes(
	_Out_ std::list<std::unique_ptr<DosDeviceInfo>>& dos_devices
	)
{
	dos_devices.clear();

	// 시스템에 매핑되어있는 드라이브 목록을 구한다. 
	// 
	// 0               4               8               12
	// +---+---+---+---+---+---+---+---+---+---+---+---+
	// | A | : | \ |NUL| C | : | \ |NUL| D | : | \ |NUL|
	//  "A:\"           "C:\"           "D:\"
	// 
	// 매핑된 드라이브를 나타내는 문자열 버퍼는 
	// 26 (알파벳) * 4 (드라이브 명) = 104 바이트면 충분함
	// 유니코드인 경우 208바이트 	
    wchar_t drive_string[128 + 1] = { 0 };
    DWORD length = GetLogicalDriveStringsW(128, drive_string);
    if (0 == length)
    {
        log_err 
			"GetLogicalDriveStringsW(), gle=%u", 
			GetLastError() 
			log_end;
        return false;
    }

	//
    // 매핑된 각 드라이브의 device name 을 구한다. 
	// 
    for (DWORD i = 0; i < length / 4; ++i)
    {
        wchar_t* dos_device_name = &(drive_string[i * 4]);
        dos_device_name[2] = 0x0000;	// `c:` 형태로 만듬
                                        // floppy 는 무시한다. 안그러면 메세지 박스 떠서 
										// 뭐 준비가 안되었느니 어쩌느니 함.
        if (dos_device_name[0] == 'A' || dos_device_name[0] == 'a') 
		{ 
			continue; 
		}

		std::wstring nt_device;
        if (true != query_dos_device(dos_device_name, 
									 nt_device))
        {
            log_err
                "query_dos_device( dos_device_name = %s )",
                dos_device_name
                log_end;
            return false;
        }
        nt_device += L"\\";

        // drive type 을 구한다. 
        std::wstring network_name;
        std::wstring drive_root = dos_device_name;
        drive_root += L"\\";
        uint32_t drive_type = GetDriveTypeW(drive_root.c_str());
        if (DRIVE_REMOTE == drive_type)
        {
            DWORD cch_rmt = 0;
            wchar_t* rmt = nullptr;
            DWORD ret = WNetGetConnection(dos_device_name, 
										  nullptr, 
										  &cch_rmt);
            if (ERROR_MORE_DATA == ret)
            {
				rmt = (wchar_t*)malloc((cch_rmt + 1) * sizeof(wchar_t));
				if (nullptr != rmt)
                {
                    if (NO_ERROR == WNetGetConnection(dos_device_name, 
													  rmt, 
													  &cch_rmt))
                    {
                        network_name = rmt;
                    }

					free(rmt);
                }
            }
        }

        // _drive_table 에 등록한다.
		dos_devices.push_back(
			std::make_unique<DosDeviceInfo>(dos_device_name,
											nt_device.c_str(),
											drive_type,
											network_name.c_str())
		);
    }

    return true;
}

/// @brief  등록된 MUP device 이름들을 mup_devices 에 읽어온다.
///         https://msdn.microsoft.com/windows/hardware/drivers/ifs/support-for-unc-naming-and-mup
bool
NameConverter::update_mup_device_prefixes(
	_Out_ std::list<std::wstring>& mup_devices
	)
{
	mup_devices.clear();

	const wchar_t* order_key =
		L"System\\CurrentControlSet\\Control"
		L"\\NetworkProvider\\Order";
    
	// #1, HKLM\System\CurrentControlSet\Control\NetworkProvider\Order 
	//		::ProviderOrder (REG_SZ) 값을 읽는다. 
    std::wstring provider_order;
	{
		hkey_ptr key_ptr(RUOpenKey(HKEY_LOCAL_MACHINE,
								   order_key,
								   true),
							[](HKEY key)
		{
			if (nullptr != key) { RUCloseKey(key); }
		});
		if (!key_ptr)
		{
			log_err "RUOpenKey() failed. key=%ws",
				L"System\\CurrentControlSet\\Control\\NetworkProvider\\Order"
				log_end;
			return false;
		}

		if (!RUReadString(key_ptr.get(),
						  L"ProviderOrder",
						  provider_order))
		{
			log_err
				"RUReadString( value=ProviderOrder ) failed."
				log_end;
			return false;
		}
	}	

    mup_devices.push_back(L"\\Device\\Mup");       // default mup device

    // #2, provider 의 device 이름을 가져온다. 
    // 
    //  provider_order = RDPNP, LanmanWorkstation, webclient
    // 
    //  HKLM\SYSTEM\CurrentControlSet\Services\[provider]\NetworkProvider 
	//		:: DeviceName (REG_SZ)
    // 
	auto providers = split_string_w(provider_order.c_str(), L",", true);    
    for (const auto& provider : providers)
    {
        std::wstring device_name;
        std::wstringstream key;
        key << L"SYSTEM\\CurrentControlSet\\Services\\" 
			<< provider 
			<< L"\\NetworkProvider";

		hkey_ptr key_ptr(RUOpenKey(HKEY_LOCAL_MACHINE,
								   key.str().c_str(),
								   true),
						 [](HKEY key) 
		{
			if (nullptr != key) { RUCloseKey(key); }
		});
		if (!key_ptr)
		{
			log_err 
				"RUOpenKey() failed. key=%ws",
				key.str().c_str()				
				log_end;
			continue;
		}

        if (!RUReadString(key_ptr.get(), L"DeviceName", device_name))
        {
            log_err "RUReadString( DeviceName ) failed." log_end;
            continue;
        }

        device_name = normalize_mup_device_name(device_name);
        if (device_name.empty())
        {
            continue;
        }
        mup_devices.push_back(device_name);
    }
	
    return true;
}

/// @brief	NameConverter 인스턴스의 ref count 를 증가시킨다.
bool nc_initialize()
{
	NameConverter* nc = Singleton<NameConverter>::GetInstancePointer();
	if (true != nc->load(false))
	{
		return false;
	}
	return true;
}

/// @brief	NameConverter 인스턴스의 ref count 를 감소시킨다.
void nc_finalize()
{
	Singleton<NameConverter>::ReleaseInstance();
}

/// @brief	NameConver wrappera api
bool nc_reload()
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*) 
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->load(true);
}

/// @brief	NameConver wrappera api
bool 
nc_get_canon_name(
	_In_ const wchar_t* file_name, 
	_Out_ std::wstring& canonical_file_name
	)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	}); 
	return nc.get()->get_canon_name(file_name, canonical_file_name);
}

/// @brief	NameConver wrappera api
bool 
nc_get_nt_path_by_dos_path(
	_In_ const wchar_t* dos_path,
	_Out_ std::wstring& nt_device_path
	)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->get_nt_path_by_dos_path(dos_path, nt_device_path);
}

/// @brief	NameConver wrappera api
bool 
nc_get_device_name_by_drive_letter(
	_In_ const wchar_t* drive_letter,
	_Out_ std::wstring& device_name
	)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->get_device_name_by_drive_letter(drive_letter, device_name);
}

/// @brief	NameConver wrappera api
bool 
nc_get_drive_letter_by_device_name(
	_In_ const wchar_t* device_name,
	_Out_ std::wstring& drive_letter
	)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->get_drive_letter_by_device_name(device_name, drive_letter);
}

/// @brief	NameConver wrappera api
bool nc_is_removable_drive(_In_ const wchar_t* nt_name)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->is_removable_drive(nt_name);
}

/// @brief	NameConver wrappera api
bool nc_is_network_path(_In_ const wchar_t* nt_name)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->is_network_path(nt_name);
}

/// @brief	NameConver wrappera api
bool 
nc_iterate_dos_devices(
	_In_ iterate_dos_device_callback callback,
	_In_ ULONG_PTR tag
	)
{
	std::unique_ptr<NameConverter, void(*)(_In_ NameConverter*)> nc(
		Singleton<NameConverter>::GetInstancePointer(),
		[](_In_ NameConverter*)
	{
		Singleton<NameConverter>::ReleaseInstance();
	});
	return nc.get()->iterate_dos_devices(callback, tag);
}