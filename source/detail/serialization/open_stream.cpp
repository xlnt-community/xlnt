// Copyright (c) 2017-2022 Thomas Fussell
// Copyright (c) 2024-2026 xlnt-community
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE
//
// @license: http://www.opensource.org/licenses/mit-license.php
// @author: see AUTHORS file

#include <xlnt/utils/path.hpp>
#include <detail/serialization/open_stream.hpp>

#if XLNT_HAS_INCLUDE(<filesystem>)
  #include <filesystem>
#endif

#include <fstream> // *must* be defined before XLNT_WIDE_STREAM_OPEN

// For a full explanation about why the following is needed, check the documentation of XLNT_WIDE_PATHS.
// The following is necessary because std::fstream::open does not contain overloads
// for const wchar_t* or const std::wstring& in the C++ standard: https://en.cppreference.com/cpp/io/basic_fstream/open
// Some of these overloads exist in certain compilers, but are compiler-specific.
// IMPORTANT: the following macro *must* be defined after <fstream> is included so that all checks below work properly.
#ifndef XLNT_WIDE_STREAM_OPEN
    #if defined(_LIBCPP_VERSION)
        // libc++ (llvm-mingw, clang -stdlib=libc++, clang-cl -stdlib=libc++).
        // libc++ 20+: 1 on Windows, 0 elsewhere.
        #if _LIBCPP_VERSION >= 200000
            #define XLNT_WIDE_STREAM_OPEN _LIBCPP_HAS_OPEN_WITH_WCHAR
        #elif defined(_LIBCPP_HAS_OPEN_WITH_WCHAR) /* defined but valueless in libc++ 7 to 19 */
            #define XLNT_WIDE_STREAM_OPEN 1
        #else
            #define XLNT_WIDE_STREAM_OPEN 0
        #endif
    #elif defined(__GLIBCXX__)
        // libstdc++ (MinGW-w64 GCC 9+, MinGW.org, clang + libstdc++,
        // clang / icx configured with -stdlib=libstdc++ (e.g. MinGW clang, Linux icx)).
        // Present only when built with _wfopen detection AND wchar_t enabled.
        // GCC <= 8 does not define _GLIBCXX_HAVE__WFOPEN at all.
        #if defined(_GLIBCXX_HAVE__WFOPEN) && _GLIBCXX_HAVE__WFOPEN && defined(_GLIBCXX_USE_WCHAR_T) && _GLIBCXX_USE_WCHAR_T
            #define XLNT_WIDE_STREAM_OPEN 1
        #else
            #define XLNT_WIDE_STREAM_OPEN 0   // GCC <= 8, or no _wfopen
        #endif
    #elif defined(_MSVC_STL_VERSION) /* VS2017 15.5 and newer; eventually useful if the MSVC STL is used with another compiler */ \
            || defined(_MSC_VER) /* Pre-_MSVC_STL_VERSION Microsoft STL (until including VS2017 15.4) */
        // Microsoft STL: MSVC (VS2005+), clang-cl, Intel icx/icx-cl, Intel classic icl.
        // Wide const wchar_t* overloads present in all versions.
        // Wide const std::wstring& overloads are only present in MSVC!
        #define XLNT_WIDE_STREAM_OPEN 1
    #else
        #define XLNT_WIDE_STREAM_OPEN 0   // unknown STL: safe default
    #endif
#endif


namespace xlnt {
namespace detail {

void open_stream(std::ifstream &stream, const std::string &path)
{
#if XLNT_WIDE_PATHS
    open_stream(stream, xlnt::path(path).wstring());
#else
    errno = 0;
    stream.open(path, std::ios::binary);
#endif
}

void open_stream(std::ofstream &stream, const std::string &path)
{
#if XLNT_WIDE_PATHS
    open_stream(stream, xlnt::path(path).wstring());
#else
    errno = 0;
    stream.open(path, std::ios::binary);
#endif
}

#if XLNT_WIDE_PATHS
void open_stream(std::ifstream &stream, const std::wstring &path)
{
    errno = 0;
#if XLNT_WIDE_STREAM_OPEN
    stream.open(path.c_str(), std::ios::binary); // overload with std::wstring only exists on MSVC
#elif XLNT_HAS_FEATURE(FILESYSTEM)
    stream.open(std::filesystem::path(path), std::ios::binary);
#else
    #error Could be implemented with _wfopen but requires either reading the whole file, or using std::streambuf and implementing buffering
    // TODO
#endif
}

void open_stream(std::ofstream &stream, const std::wstring &path)
{
    errno = 0;
#if XLNT_WIDE_STREAM_OPEN
    stream.open(path.c_str(), std::ios::binary); // overload with std::wstring only exists on MSVC
#elif XLNT_HAS_FEATURE(FILESYSTEM)
    stream.open(std::filesystem::path(path), std::ios::binary);
#else
    #error Could be implemented with _wfopen but requires either reading the whole file, or using std::streambuf and implementing buffering
    // TODO
#endif
}
#endif

#if XLNT_HAS_FEATURE(U8_STRING_VIEW)
void open_stream(std::ifstream &stream, std::u8string_view path)
{
#if XLNT_WIDE_PATHS
    open_stream(stream, xlnt::path(path).wstring());
#elif XLNT_HAS_FEATURE(FILESYSTEM)
    errno = 0;
    stream.open(std::filesystem::path(path), std::ios::binary);
#else
    // TODO: this cannot work if the user's locale is not UTF-8. In such cases we cannot ensure
    // that this always works - however, in such cases we can still attempt to do a conversion to
    // the locale encoding, which will still work if the string can be represented
    // with the user's locale encoding.
    // NOTE: this code will only run if C++17 is only partially implemented,
    // but C++17 string_view and C++20 char8_t are implemented, while C++17 filesystem is not.
    errno = 0;
    stream.open(to_char_ptr(path.data()), std::ios::binary);
#endif
}

void open_stream(std::ofstream &stream, std::u8string_view path)
{
#if XLNT_WIDE_PATHS
    open_stream(stream, xlnt::path(path).wstring());
#elif XLNT_HAS_FEATURE(FILESYSTEM)
    errno = 0;
    stream.open(std::filesystem::path(path), std::ios::binary);
#else
    // TODO: this cannot work if the user's locale is not UTF-8. In such cases we cannot ensure
    // that this always works - however, in such cases we can still attempt to do a conversion to
    // the locale encoding, which will still work if the string can be represented
    // with the user's locale encoding.
    // NOTE: this code will only run if C++17 is only partially implemented,
    // but C++17 string_view and C++20 char8_t are implemented, while C++17 filesystem is not.
    errno = 0;
    stream.open(to_char_ptr(path.data()), std::ios::binary);
#endif
}
#endif

} // namespace detail
} // namespace xlnt
