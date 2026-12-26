#pragma once

#include <fstream>
#include <string>

#include <xlnt/utils/exceptions.hpp>
#include <xlnt/utils/path.hpp>
#include <xlnt/utils/string_helpers.hpp>
#include <xlnt/utils/environment.hpp>


#if XLNT_HAS_INCLUDE(<string_view>) && XLNT_HAS_FEATURE(U8_STRING_VIEW)
  #include <string_view>
#endif

#ifndef XLNT_TEST_DATA_DIR
#define XLNT_TEST_DATA_DIR ""
#endif

#ifndef XLNT_BENCHMARK_DATA_DIR
#define XLNT_BENCHMARK_DATA_DIR ""
#endif

#ifndef XLNT_SAMPLE_DATA_DIR
#define XLNT_SAMPLE_DATA_DIR ""
#endif


class path_helper
{
public:
    static void open_stream(std::ifstream &stream, const xlnt::path &path)
    {
#if XLNT_HAS_FEATURE(WIDE_STREAM_OPEN_USABLE)
        stream.open(path.wstring().c_str(), std::ios::binary); // c_str() is used because the overload with std::wstring only exists on MSVC
#else
        stream.open(path.string(), std::ios::binary);
#endif
    }

    static void open_stream(std::ofstream &stream, const xlnt::path &path)
    {
#if XLNT_HAS_FEATURE(WIDE_STREAM_OPEN_USABLE)
        stream.open(path.wstring().c_str(), std::ios::binary); // c_str() is used because the overload with std::wstring only exists on MSVC
#else
        stream.open(path.string(), std::ios::binary);
#endif
    }

    static xlnt::path test_data_directory()
    {
        static const std::string data_dir = XLNT_U8(XLNT_TEST_DATA_DIR);
        return xlnt::path(data_dir);
    }

    static xlnt::path test_file(const std::string &filename)
    {
        return test_data_directory().append(xlnt::path(filename));
    }

#if XLNT_HAS_FEATURE(U8_STRING_VIEW)
    static xlnt::path test_file(std::u8string_view filename)
    {
        return test_data_directory().append(xlnt::path(filename));
    }
#endif

    static xlnt::path benchmark_data_directory()
    {
        static const std::string data_dir = XLNT_U8(XLNT_BENCHMARK_DATA_DIR);
        return xlnt::path(data_dir);
    }

    static xlnt::path benchmark_file(const std::string &filename)
    {
        return benchmark_data_directory().append(xlnt::path(filename));
    }

#if XLNT_HAS_FEATURE(U8_STRING_VIEW)
    static xlnt::path benchmark_file(std::u8string_view filename)
    {
        return benchmark_data_directory().append(xlnt::path(filename));
    }
#endif

    static xlnt::path sample_data_directory()
    {
        static const std::string data_dir = XLNT_U8(XLNT_SAMPLE_DATA_DIR);
        return xlnt::path(data_dir);
    }

    static xlnt::path sample_file(const std::string &filename)
    {
        return sample_data_directory().append(xlnt::path(filename));
    }

#if XLNT_HAS_FEATURE(U8_STRING_VIEW)
    static xlnt::path sample_file(std::u8string_view filename)
    {
        return sample_data_directory().append(xlnt::path(filename));
    }
#endif

    static void copy_file(const xlnt::path &source, const xlnt::path &destination, bool overwrite)
    {
        if(!overwrite && destination.exists())
        {
            throw xlnt::exception("destination file already exists and overwrite==false for file at path \"" + destination.string() + "\"");
        }

        std::ifstream src;
        std::ofstream dst;
        open_stream(src, source);
        open_stream(dst, destination);

        dst << src.rdbuf();
    }

    static void delete_file(const xlnt::path &path)
    {
      std::remove(path.string().c_str());
    }
};
