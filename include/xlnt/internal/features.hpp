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

#include <cstddef> // *must* be included before XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS and XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED for the checks to work correctly in a compiler-agnostic manner

// Header detection helper. Available beginning with C++17.
#ifdef __has_include
  #define XLNT_HAS_INCLUDE(HEADER_NAME) __has_include(HEADER_NAME)
#else
  #define XLNT_HAS_INCLUDE(HEADER_NAME) 0
#endif

// If available, allow using C++20 feature test macros for precise feature testing. Useful for compilers
// that partially implement certain features.
#if XLNT_HAS_INCLUDE(<version>)
  #include <version>
#endif

// Checks that the specified C++ attribute is supported.
// Note: this only works in C++20 and newer - see https://en.cppreference.com/cpp/feature_test#Attributes
#ifdef __has_cpp_attribute
    #define XLNT_HAS_CPP_ATTRIBUTE(ATTRIBUTE) __has_cpp_attribute(ATTRIBUTE)
#else
    #define XLNT_HAS_CPP_ATTRIBUTE(ATTRIBUTE) 0
#endif

// Checks whether the specified C attribute is supported.
// Note: this only works in C23 and newer - see https://en.cppreference.com/c/language/attributes#Attribute_testing
#ifdef __has_c_attribute
    #define XLNT_HAS_C_ATTRIBUTE(ATTRIBUTE) __has_c_attribute(ATTRIBUTE)
#else
    #define XLNT_HAS_C_ATTRIBUTE(ATTRIBUTE) 0
#endif

// Checks whether the specified C/C++ attribute is supported.
// Supported in GCC and Clang (but otherwise not standardized). See https://gcc.gnu.org/onlinedocs/cpp/_005f_005fhas_005fattribute.html
#ifdef __has_attribute
    #define XLNT_HAS_ATTRIBUTE(ATTRIBUTE) __has_attribute(ATTRIBUTE)
#else
    #define XLNT_HAS_ATTRIBUTE(ATTRIBUTE) 0
#endif

// [[maybe_unused]] is supported in C++17 and newer, and C23 and newer
// C++17 needs an additional check as __has_cpp_attribute is only available with C++20 or higher (see above).
#if XLNT_HAS_CPP_ATTRIBUTE(maybe_unused) || XLNT_HAS_C_ATTRIBUTE(maybe_unused) || XLNT_HAS_CPP_VERSION(XLNT_CPP_17)
    #define XLNT_MAYBE_UNUSED [[maybe_unused]]
// [[gnu::unused]] is supported in GCC and Clang since C++11. See:
// -> https://gcc.gnu.org/onlinedocs/gcc/Common-Attributes.html#index-unused
// -> https://clang.llvm.org/docs/AttributeReference.html#maybe-unused-unused
//
// Note: [[...]] syntax is only supported by C++11 and newer, and C23 and newer.
#elif XLNT_HAS_CPP_ATTRIBUTE(gnu::unused) || XLNT_HAS_C_ATTRIBUTE(gnu::unused)
    #define XLNT_MAYBE_UNUSED [[gnu::unused]]
// __attribute__((unused)) is supported in GCC and Clang. Can be useful with older compilers
// and in C code when compiled with a C version older than C23.
#elif XLNT_HAS_ATTRIBUTE(unused)
    #define XLNT_MAYBE_UNUSED __attribute__((unused))
#else
    #define XLNT_MAYBE_UNUSED
#endif


// If you get a division by zero error, you probably misspelled the feature name.
// Developer note: XLNT_DETAIL_FEATURE_##feature should be set to
//    1: if feature is supported
//    -1: if the feature is not supported
/// <summary>
/// XLNT_HAS_FEATURE(feature) returns whether the `feature` is supported by the current build configuration.
/// </summary>
/// Currently, a few features can be tested and are public (see utils/environment.hpp).
/// Currently, the following features can be tested, but are internal:
///  - TO_CHARS: returns whether compliant std::from_chars and std::to_chars implementations are available
///  - FILESYSTEM: returns whether a compliant std::filesystem implementations is available
///  - STRING_VIEW: returns whether compliant std::string_view, std::wstring_view, std::u16string_view and
///                 std::u32string_view implementations are available (note: std::u8string_view is part
///                 of C++20 - see U8_STRING_VIEW below)
///  - U8_CHAR: returns whether char8_t is supported by the compiler
///  - LIB_U8_CHAR: returns whether char8_t is supported by the C++ Standard Library.
///  - OS_WINDOWS: returns whether the OS is Windows
///  - NATIVE_WINDOWS: returns whether the environment is native Windows (no Cygwin or MSYS)
///  - CPP_LIB_WIDE_CHARS: returns whether the C++ Standard Library was built with wide-character support (std::wstring, wide streams)
///  - FSTREAM_WIDE_OPEN_PROVIDED: returns whether wide strings (wchar_t* or std::wstring) are provided for use with std::fstream::open


// Note: the first check ensures that a compiler partially implementing C++17 but implementing std::to_chars
// would be detected correctly, as long as the C++20 feature test macros are implemented. The second check
// ensures that a fully implemented C++17 compiler would be detected as well.
#if defined(__cpp_lib_to_chars) || XLNT_HAS_CPP_VERSION(XLNT_CPP_17)
  #define XLNT_DETAIL_FEATURE_TO_CHARS 1
#else
  #define XLNT_DETAIL_FEATURE_TO_CHARS -1
#endif

#if defined(__cpp_lib_filesystem) || XLNT_HAS_CPP_VERSION(XLNT_CPP_17)
  #define XLNT_DETAIL_FEATURE_FILESYSTEM 1
#else
  #define XLNT_DETAIL_FEATURE_FILESYSTEM -1
#endif

#if defined(__cpp_lib_string_view) || XLNT_HAS_CPP_VERSION(XLNT_CPP_17)
  #define XLNT_DETAIL_FEATURE_STRING_VIEW 1
#else
  #define XLNT_DETAIL_FEATURE_STRING_VIEW -1
#endif

#if defined(__cpp_char8_t)
  #define XLNT_DETAIL_FEATURE_U8_CHAR 1
#else
  #define XLNT_DETAIL_FEATURE_U8_CHAR -1
#endif

#if defined(__cpp_lib_char8_t)
  #define XLNT_DETAIL_FEATURE_LIB_U8_CHAR 1
#else
  #define XLNT_DETAIL_FEATURE_LIB_U8_CHAR -1
#endif

#if XLNT_HAS_FEATURE(STRING_VIEW) && XLNT_HAS_FEATURE(LIB_U8_CHAR)
  #define XLNT_DETAIL_FEATURE_U8_STRING_VIEW 1
#else
  #define XLNT_DETAIL_FEATURE_U8_STRING_VIEW -1
#endif

/// <summary>
/// Specifies whether the OS is Windows.
/// </summary>
#if defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__TOS_WIN__) || defined(__NT__)
    #define XLNT_DETAIL_FEATURE_OS_WINDOWS 1
#else
    #define XLNT_DETAIL_FEATURE_OS_WINDOWS -1
#endif

/// <summary>
/// Specifies whether the environment is native Windows (no Cygwin or MSYS).
/// </summary>
#if XLNT_HAS_FEATURE(OS_WINDOWS) && !defined(__CYGWIN__) && !defined(__MSYS__)
    #define XLNT_DETAIL_FEATURE_NATIVE_WINDOWS 1
#else
    #define XLNT_DETAIL_FEATURE_NATIVE_WINDOWS -1
#endif

/// <summary>
/// Specifies whether the C++ Standard Library provides wide-character support
/// (std::wstring, the wchar_t char_traits specializations, wide streams).
/// wchar_t itself is a C++ keyword and always exists; this is about the library.
///   libstdc++: --disable-wchar_t can be used
///   libc++:    LIBCXX_ENABLE_WIDE_CHARACTERS=OFF can be used.
///   MSVC STL:  always available; nothing can be switched off.
/// </summary>
#if defined(_LIBCPP_VERSION)
    // libc++: Clang (Linux), llvm-mingw, clang-cl -stdlib=libc++, Apple Clang
    #if defined(_LIBCPP_HAS_NO_WIDE_CHARACTERS)
        #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS -1
    #elif defined(_LIBCPP_HAS_WIDE_CHARACTERS) && !_LIBCPP_HAS_WIDE_CHARACTERS // libc++ 20 and newer
        #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS -1
    #else
        #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS 1 // libc++ 14 to 19: macro only defined when disabled
    #endif
#elif defined(__GLIBCXX__)
    // libstdc++: GCC, MinGW-w64 GCC, clang -stdlib=libstdc++, Linux icx, embedded GCC (avr etc.)
    #if defined(_GLIBCXX_USE_WCHAR_T) && _GLIBCXX_USE_WCHAR_T
        #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS 1
    #else
        #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS -1 // built with --disable-wchar_t
    #endif
#elif defined(_MSVC_STL_VERSION) /* VS2017 15.5 and newer; eventually useful if the MSVC STL is used with another compiler */ \
        || defined(_MSC_VER) /* Pre-_MSVC_STL_VERSION Microsoft STL (until including VS2017 15.4) */
    // Microsoft STL: MSVC, clang-cl, Intel icx/icx-cl/icl
    #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS 1
#else
    #define XLNT_DETAIL_FEATURE_CPP_LIB_WIDE_CHARS 1 // unknown STL: probably cannot be disabled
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
/// Alternatively, XLNT_DETAIL_FEATURE_WSTRING_PATHS can be used to check that Unicode paths are available on Windows.
///
/// Our implementation uses std::wstring for the related code,
/// so we need to check for XLNT_HAS_FEATURE(CPP_LIB_WIDE_CHARS) too.
/// </summary>
#if XLNT_HAS_FEATURE(NATIVE_WINDOWS) && XLNT_HAS_FEATURE(CPP_LIB_WIDE_CHARS)
    #define XLNT_DETAIL_FEATURE_WSTRING_PATHS 1
#else
    #define XLNT_DETAIL_FEATURE_WSTRING_PATHS -1
#endif

/// <summary>
/// For a full explanation about why the following is needed, check the documentation of XLNT_DETAIL_FEATURE_WSTRING_PATHS.
/// The following is necessary because std::fstream::open does not contain overloads
/// for const wchar_t* or const std::wstring& in the C++ standard: https://en.cppreference.com/cpp/io/basic_fstream/open
/// Some of these overloads exist in certain compilers, but are compiler-specific.
/// IMPORTANT: the following macro *must* be defined after <cstddef> is included so that all checks below work properly.
/// </summary>
#if defined(_LIBCPP_VERSION)
    // libc++ (llvm-mingw, clang -stdlib=libc++, clang-cl -stdlib=libc++).
    // libc++ 20+: 1 on Windows, 0 elsewhere.
    // Note: these are the same checks as libc++ for std::fstream::open.
    #if _LIBCPP_VERSION >= 200000
        #if _LIBCPP_HAS_OPEN_WITH_WCHAR
            #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED 1
        #else
            #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED -1
        #endif
    #elif defined(_LIBCPP_HAS_OPEN_WITH_WCHAR) /* defined but valueless in libc++ 7 to 19 */
        #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED 1
    #else
        #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED -1
    #endif
#elif defined(__GLIBCXX__)
    // libstdc++ (MinGW-w64 GCC 9+, MinGW.org, clang + libstdc++,
    // clang / icx configured with -stdlib=libstdc++ (e.g. MinGW clang, Linux icx)).
    // Present only when built with _wfopen detection AND wchar_t enabled.
    // GCC <= 8 does not define _GLIBCXX_HAVE__WFOPEN at all.
    // Note: these are the same checks as libstdc++ for std::fstream::open.
    #if defined(_GLIBCXX_HAVE__WFOPEN) && _GLIBCXX_HAVE__WFOPEN && defined(_GLIBCXX_USE_WCHAR_T) && _GLIBCXX_USE_WCHAR_T
        #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED 1
    #else
        #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED -1   // GCC <= 8, or no _wfopen
    #endif
#elif defined(_MSVC_STL_VERSION) /* VS2017 15.5 and newer; eventually useful if the MSVC STL is used with another compiler */ \
        || defined(_MSC_VER) /* Pre-_MSVC_STL_VERSION Microsoft STL (until including VS2017 15.4) */
    // Microsoft STL: MSVC (VS2005+), clang-cl, Intel icx/icx-cl, Intel classic icl.
    // Wide const wchar_t* overloads present in all versions.
    // Wide const std::wstring& overloads are only present in MSVC!
    #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED 1
#else
    #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN_PROVIDED -1   // unknown STL: safe default
#endif

/// <summary>
/// While XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN_PROVIDED) can be 1, all implementations offer it as const wchar_t*, with only MSVC
/// also offering an overload with std::wstring (see above). This means that it doesn't need support for std::wstring,
/// and thus does not need support for wchar_t in the C++ Standard Library.
/// However, our implementation uses std::wstring for the related code, so we need to check for XLNT_HAS_FEATURE(CPP_LIB_WIDE_CHARS) too.
/// This can happen when libc++ is used on Windows, and _LIBCPP_HAS_OPEN_WITH_WCHAR is defined or set to 1, but
/// either _LIBCPP_HAS_NO_WIDE_CHARACTERS is defined, or _LIBCPP_HAS_WIDE_CHARACTERS is 0.
/// </summary>
#if XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN_PROVIDED) && XLNT_HAS_FEATURE(CPP_LIB_WIDE_CHARS)
    #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN 1
#else
    #define XLNT_DETAIL_FEATURE_FSTREAM_WIDE_OPEN -1
#endif
