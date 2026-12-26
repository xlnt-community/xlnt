#pragma once

#include <array>
#include <cstdio>
#include <string>

#include <detail/external/include_windows.hpp>
#include <xlnt/utils/environment.hpp>

#include <helpers/path_helper.hpp>

class temporary_directory
{
public:
    static std::string create()
    {
#if XLNT_HAS_FEATURE(NATIVE_WINDOWS)
	std::array<TCHAR, MAX_PATH> buffer;
	DWORD result = GetTempPath(static_cast<DWORD>(buffer.size()), buffer.data());
	if(result > MAX_PATH)
	{
	    throw xlnt::exception("buffer is too small (" + std::to_string(result) + " is necessary but current size is " + std::to_string(MAX_PATH) + ")");
	}
	if(result == 0)
	{
	    throw xlnt::exception("GetTempPath failed");
	}
	std::string directory(buffer.begin(), buffer.begin() + result);
    return path_helper::windows_to_universal_path(directory + "xlnt");
#else
	return "/tmp/xlsx";
#endif
    }

    temporary_directory() : filename_(create())
    {

    }

    ~temporary_directory()
    {
        remove(filename_.c_str());
    }

    std::string get_filename() const { return filename_; }

private:
    const std::string filename_;
};
