// Copyright (c) 2026 xlnt-community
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

#include <string>
#include <unordered_map>
#include <unordered_set>

#include <detail/serialization/serialisation_helpers.hpp>
#include <detail/xlnt_config_impl.hpp>

namespace xlnt {
namespace detail {

/// <summary>
/// The formula of a group of cells, as it is written in the first cell of the group.
/// </summary>
struct shared_formula
{
    Cell_Reference origin{0, 0};
    std::string formula;
};

/// <summary>
/// What is needed to find the formula of a cell that belongs to a shared formula.
/// </summary>
struct shared_formula_data
{
    /// <summary>
    /// Shared formulas of the current worksheet by their shared index (attribute "si").
    /// </summary>
    std::unordered_map<int, shared_formula> formulae;

    /// <summary>
    /// Defined names of the workbook in lower case, because they are not case-sensitive.
    /// </summary>
    std::unordered_set<std::string> defined_names;
};

/// <summary>
/// Returns name with the letters A to Z in lower case, as expected in defined_names.
/// </summary>
std::string to_lower_case(std::string name);

/// <summary>
/// Moves the relative references in formula by the given number of rows and columns, as if the cell
/// with the formula was copied. References that would be outside of the worksheet become #REF!.
/// Names after XFD1048576 such as YTD2024 can be a cell or a defined name, and defined names take precedence.
/// The defined names have to be in lower case.
/// </summary>
XLNT_API_INTERNAL std::string translate_formula(const std::string &formula, long long row_offset, long long column_offset,
    const std::unordered_set<std::string> &defined_names = {});

/// <summary>
/// Returns the formula of the cell at reference, which belongs to the shared formula with the given index.
/// If the cell defines the shared formula, it is added to shared_formulae.
/// </summary>
std::string resolve_shared_formula(shared_formula_data &shared_formulae, int shared_index, bool is_master_cell,
    const Cell_Reference &reference, const std::string &formula);

} // namespace detail
} // namespace xlnt
