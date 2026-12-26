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

#pragma once

#include <fstream>
#include <string>

#include <xlnt/utils/environment.hpp>
#include <detail/xlnt_config_impl.hpp>

#if XLNT_HAS_INCLUDE(<string_view>) && XLNT_HAS_FEATURE(U8_STRING_VIEW)
  #include <string_view>
#endif

namespace xlnt {

class path;

namespace detail {

/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ifstream &stream, const xlnt::path &path);

/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ofstream &stream, const xlnt::path &path);

/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ifstream &stream, const std::string &path);

/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ofstream &stream, const std::string &path);

#if XLNT_HAS_FEATURE(U8_STRING_VIEW)
/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ifstream &stream, std::u8string_view path);

/// Opens a file stream at the specified path. On Windows, the path is
/// expected to be encoded as UTF-8 and will be converted internally
/// to UTF-16 before opening, so that files with special Unicode characters
/// outside of the global language locale can be opened without issues.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ofstream &stream, std::u8string_view path);
#endif

#if XLNT_HAS_FEATURE(WIDE_STREAM_OPEN_USABLE)
/// Opens a file stream at the specified path.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ifstream &stream, const std::wstring &path);

/// Opens a file stream at the specified path.
/// Resets errno to 0 before opening the file,
/// so errno can be checked afterwards for the internal error.
XLNT_API_INTERNAL void open_stream(std::ofstream &stream, const std::wstring &path);
#endif

} // namespace detail
} // namespace xlnt
