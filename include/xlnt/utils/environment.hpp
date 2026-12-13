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

#pragma once

#include <cstddef> // *must* be defined before XLNT_HAS_WIDE_STREAM_OPEN for the checks to work correctly in a compiler-agnostic manner

// Unfortunately, the macro __cplusplus does not report the correct version under Visual Studio unless /Zc:__cplusplus is used during compilation.
// Source: https://learn.microsoft.com/en-us/cpp/build/reference/zc-cplusplus?view=msvc-170
// In order to have proper feature testing for C++ features that don't have feature test macros, but also to avoid forcing others
// to configure their compiler properly, we'll need to define our own macro.
#ifndef XLNT_CPP_VERSION
  #if defined(_MSVC_LANG) && _MSVC_LANG > __cplusplus // take the larger one of the two (Microsoft does the same in the MSVC STL)
    #define XLNT_CPP_VERSION _MSVC_LANG
  #else
    #define XLNT_CPP_VERSION __cplusplus
  #endif
#endif

#define XLNT_CPP_11 201103L
#define XLNT_CPP_14 201402L
#define XLNT_CPP_17 201703L
#define XLNT_CPP_20 202002L
#define XLNT_CPP_23 202302L
#define XLNT_CPP_26 202603L

/// <summary>
/// Returns whether the C++ version `version` is supported by the current build configuration.
/// </summary>
/// <seealso cref="XLNT_CPP_11">
/// <seealso cref="XLNT_CPP_14">
/// <seealso cref="XLNT_CPP_17">
/// <seealso cref="XLNT_CPP_20">
/// <seealso cref="XLNT_CPP_23">
/// <seealso cref="XLNT_CPP_26">
#define XLNT_HAS_CPP_VERSION(version) (1/version == 1/version && XLNT_CPP_VERSION >= version)


#define XLNT_C_99 199901L
#define XLNT_C_11 201112L
#define XLNT_C_17 201710L
#define XLNT_C_23 202311L

/// <summary>
/// Returns whether the C version `version` is supported by the current build configuration.
/// Unfortunately, while __STDC_VERSION__ must be defined in C compilers, when using C++ compilers it is
/// implementation-defined whether the __STDC_VERSION__ is defined or not. However, the C++ standard defines
/// for each C++ version which C version it refers to. This can be found out by using the following list:
/// C++98 -> C95
/// C++11 -> C99
/// C++17 -> C11
/// C++20 -> C17
/// C++26 -> C23
/// </summary>
/// <seealso cref="XLNT_C_11">
/// <seealso cref="XLNT_C_17">
/// <seealso cref="XLNT_C_23">
#define XLNT_HAS_C_VERSION(version) (1/version == 1/version && \
    ((__STDC_VERSION__ >= version) || \
     (XLNT_C_99 >= version && XLNT_HAS_CPP_VERSION(XLNT_CPP_11)) || \
     (XLNT_C_11 >= version && XLNT_HAS_CPP_VERSION(XLNT_CPP_17)) || \
     (XLNT_C_17 >= version && XLNT_HAS_CPP_VERSION(XLNT_CPP_20)) || \
     (XLNT_C_23 >= version && XLNT_HAS_CPP_VERSION(XLNT_CPP_26)) \
     ))

/// <summary>
/// Specifies whether the OS is Windows.
/// </summary>
#if defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__TOS_WIN__) || defined(__NT__)
    #define XLNT_OS_WINDOWS 1
#else
    #define XLNT_OS_WINDOWS 0
#endif

/// <summary>
/// Checks whether wide strings can be used for path handling (e.g. _wfopen and similar functions). This is necessary on Windows,
/// where narrow strings almost never use UTF-8 and thus cannot be used for paths containing Unicode characters,
/// so using wide strings (with UTF-16 on Windows) is necessary for proper Unicode support.
/// Cygwin / MSYS use UTF-8 paths on Windows and do not need special handling.
///
/// Note: regarding the "almost never" part mentioned above: it is possible to use Unicode on Windows.
/// Windows only supports UTF-8 as the active code page since Windows 10 1903 (May 2019 Update) and Windows Server 2022,
/// and is not enabled by default. The easiest is to enforce UTF-8 code page using a manifest
/// for your application: https://learn.microsoft.com/en-us/windows/apps/design/globalizing/use-utf8-code-page
///
/// For all other cases and operating systems, setting `std::locale::global` and/or `setlocale` to a UTF-8 encoding
/// should work if the operating system supports UTF-8 character encodings.
///
/// Alternatively, XLNT_HAS_WIDE_PATHS can be used to check that Unicode paths are available on Windows.
/// </summary>
#if XLNT_OS_WINDOWS && !defined(__CYGWIN__) && !defined(__MSYS__)
    #define XLNT_HAS_WIDE_PATHS 1
#else
    #define XLNT_HAS_WIDE_PATHS 0
#endif

/// <summary>
/// For a full explanation about why the following is needed, check the documentation of XLNT_HAS_WIDE_PATHS.
/// The following is necessary because std::fstream::open does not contain overloads
/// for const wchar_t* or const std::wstring& in the C++ standard: https://en.cppreference.com/cpp/io/basic_fstream/open
/// Some of these overloads exist in certain compilers, but are compiler-specific.
/// IMPORTANT: the following macro *must* be defined after <cstddef> is included so that all checks below work properly.
/// </summary>
#if defined(_LIBCPP_VERSION)
    // libc++ (llvm-mingw, clang -stdlib=libc++, clang-cl -stdlib=libc++).
    // libc++ 20+: 1 on Windows, 0 elsewhere.
    #if _LIBCPP_VERSION >= 200000
        #define XLNT_HAS_WIDE_STREAM_OPEN _LIBCPP_HAS_OPEN_WITH_WCHAR
    #elif defined(_LIBCPP_HAS_OPEN_WITH_WCHAR) /* defined but valueless in libc++ 7 to 19 */
        #define XLNT_HAS_WIDE_STREAM_OPEN 1
    #else
        #define XLNT_HAS_WIDE_STREAM_OPEN 0
    #endif
#elif defined(__GLIBCXX__)
    // libstdc++ (MinGW-w64 GCC 9+, MinGW.org, clang + libstdc++,
    // clang / icx configured with -stdlib=libstdc++ (e.g. MinGW clang, Linux icx)).
    // Present only when built with _wfopen detection AND wchar_t enabled.
    // GCC <= 8 does not define _GLIBCXX_HAVE__WFOPEN at all.
    #if defined(_GLIBCXX_HAVE__WFOPEN) && _GLIBCXX_HAVE__WFOPEN && defined(_GLIBCXX_USE_WCHAR_T) && _GLIBCXX_USE_WCHAR_T
        #define XLNT_HAS_WIDE_STREAM_OPEN 1
    #else
        #define XLNT_HAS_WIDE_STREAM_OPEN 0   // GCC <= 8, or no _wfopen
    #endif
#elif defined(_MSVC_STL_VERSION) /* VS2017 15.5 and newer; eventually useful if the MSVC STL is used with another compiler */ \
        || defined(_MSC_VER) /* Pre-_MSVC_STL_VERSION Microsoft STL (until including VS2017 15.4) */
    // Microsoft STL: MSVC (VS2005+), clang-cl, Intel icx/icx-cl, Intel classic icl.
    // Wide const wchar_t* overloads present in all versions.
    // Wide const std::wstring& overloads are only present in MSVC!
    #define XLNT_HAS_WIDE_STREAM_OPEN 1
#else
    #define XLNT_HAS_WIDE_STREAM_OPEN 0   // unknown STL: safe default
#endif

/// <summary>
/// Specifies whether wide paths should actually be offered, if available.
/// This can make sense if a platform only has partial support for wide paths,
/// e.g. support the C functions but no wide C++ stream overloads.
/// </summary>
#if XLNT_HAS_WIDE_PATHS && XLNT_HAS_WIDE_STREAM_OPEN
    #define XLNT_OFFER_WIDE_PATHS 1
#else
    #define XLNT_OFFER_WIDE_PATHS 0
#endif
