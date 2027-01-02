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

#include <algorithm>
#include <cstddef>

#include <xlnt/cell/cell_reference.hpp>
#include <xlnt/utils/exceptions.hpp>
#include <xlnt/worksheet/range_reference.hpp>
#include <detail/constants.hpp>
#include <detail/serialization/shared_formula.hpp>

namespace {

bool is_letter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

// Characters of references, numbers, functions, defined names and sheet names without quotes
bool is_word_character(char c)
{
    return is_letter(c) || is_digit(c) || c == '$' || c == '_' || c == '.' || c == '\\' || c == '?'
        || static_cast<unsigned char>(c) >= 0x80;
}

std::size_t find_word_end(const std::string &formula, std::size_t position)
{
    while (position < formula.size() && is_word_character(formula[position]))
    {
        ++position;
    }

    return position;
}

// Returns the position after the string or sheet name in quotes that starts at position.
// A doubled quote is found as the end of one quoted part and the start of the next one.
std::size_t find_quote_end(const std::string &formula, std::size_t position)
{
    const auto end = formula.find(formula[position], position + 1);
    return end == std::string::npos ? formula.size() : end + 1;
}

// Returns the position after the brackets that start at position: the index of an external
// workbook or a structured reference, in which ' escapes the next character.
std::size_t find_bracket_end(const std::string &formula, std::size_t position)
{
    std::size_t depth = 0;

    for (; position < formula.size(); ++position)
    {
        const auto c = formula[position];

        if (c == '\'')
        {
            ++position;
        }
        else if (c == '[')
        {
            ++depth;
        }
        else if (c == ']' && --depth == 0)
        {
            return position + 1;
        }
    }

    return formula.size();
}

// Returns false for words that can't be a part of a reference, for example names with other characters.
bool has_reference_characters(const std::string &word)
{
    return !word.empty() && std::all_of(word.begin(), word.end(), [](char c) {
        return is_letter(c) || is_digit(c) || c == '$';
    });
}

// This is checked before cell_reference is used, because exceptions for each number and constant are slow.
bool may_be_cell(const std::string &word)
{
    return has_reference_characters(word) && !is_digit(word.front()) && is_digit(word.back());
}

// Moves the relative parts of a cell. Columns (A:B) have no row and rows (1:2) have no column.
std::string translate_reference(const xlnt::cell_reference &reference, long long row_offset, long long column_offset,
    bool has_row = true, bool has_column = true)
{
    const auto column = static_cast<long long>(reference.column_index())
        + (has_column && !reference.column_absolute() ? column_offset : 0);
    const auto row = static_cast<long long>(reference.row()) + (has_row && !reference.row_absolute() ? row_offset : 0);

    if (column < xlnt::constants::min_column().index || column > xlnt::constants::max_column().index
        || row < xlnt::constants::min_row() || row > xlnt::constants::max_row())
    {
        return "#REF!";
    }

    std::string result;

    if (has_column)
    {
        result.append(reference.column_absolute() ? "$" : "");
        result.append(xlnt::column_t::column_string_from_index(static_cast<xlnt::column_t::index_t>(column)));
    }

    if (has_row)
    {
        result.append(reference.row_absolute() ? "$" : "");
        result.append(std::to_string(row));
    }

    return result;
}

// Returns false if word is something else than a cell or a range of cells, columns or rows.
bool translate_word(const std::string &word, long long row_offset, long long column_offset, std::string &result)
{
    try
    {
        if (word.find(':') == std::string::npos)
        {
            const xlnt::cell_reference cell(word);

            if (cell.row() < xlnt::constants::min_row())
            {
                return false;
            }

            result.append(translate_reference(cell, row_offset, column_offset));
            return true;
        }

        const xlnt::range_reference range(word);
        const auto first = range.top_left();
        const auto last = range.bottom_right();

        if (first.row() < xlnt::constants::min_row() || last.row() < xlnt::constants::min_row())
        {
            return false;
        }

        // whole_column() and whole_row() are also true for cells in the first and last row or column.
        const auto has_row = std::any_of(word.begin(), word.end(), is_digit);
        const auto has_column = std::any_of(word.begin(), word.end(), is_letter);
        result.append(translate_reference(first, row_offset, column_offset, has_row, has_column));
        result.push_back(':');
        result.append(translate_reference(last, row_offset, column_offset, has_row, has_column));
        return true;
    }
    catch (const xlnt::exception &)
    {
        return false;
    }
}

} // namespace

namespace xlnt {
namespace detail {

std::string to_lower_case(std::string name)
{
    std::transform(name.begin(), name.end(), name.begin(), [](char c) {
        return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    });
    return name;
}

std::string translate_formula(const std::string &formula, long long row_offset, long long column_offset,
    const std::unordered_set<std::string> &defined_names)
{
    std::string result;
    result.reserve(formula.size());
    std::size_t position = 0;

    while (position < formula.size())
    {
        const auto start = position;
        const auto c = formula[position];

        if (c == '"' || c == '\'')
        {
            position = find_quote_end(formula, position);
            result.append(formula, start, position - start);
            continue;
        }

        if (c == '[')
        {
            position = find_bracket_end(formula, position);

            // Defined name of an external workbook, for example [1]!Name
            if (position < formula.size() && formula[position] == '!')
            {
                position = find_word_end(formula, position + 1);
            }

            result.append(formula, start, position - start);
            continue;
        }

        if (!is_word_character(c))
        {
            result.push_back(c);
            ++position;
            continue;
        }

        const auto next_character = [&formula](std::size_t index) {
            return index < formula.size() ? formula[index] : '\0';
        };
        // The word is the name of a sheet, function or table if it is followed by one of these.
        const auto is_name = [](char next) {
            return next == '!' || next == '(' || next == '[';
        };

        position = find_word_end(formula, position);
        const auto word = formula.substr(start, position - start);

        if (next_character(position) == ':')
        {
            const auto second_start = position + 1;
            const auto second_end = find_word_end(formula, second_start);
            const auto next = next_character(second_end);

            // The word is already after a sheet name in, for example, Sheet1!A1:Sheet1!B2.
            const auto has_sheet_name = start > 0 && formula[start - 1] == '!';

            if (second_end != second_start && next == '!' && !has_sheet_name)
            {
                // Range of sheets, for example Jan:Mar!A1
                position = second_end;
                result.append(formula, start, position - start);
                continue;
            }

            const auto second = formula.substr(second_start, second_end - second_start);

            if (!is_name(next) && has_reference_characters(word) && has_reference_characters(second)
                && defined_names.count(to_lower_case(word)) == 0 && defined_names.count(to_lower_case(second)) == 0
                && translate_word(formula.substr(start, second_end - start), row_offset, column_offset, result))
            {
                position = second_end;
                continue;
            }
        }

        if (is_name(next_character(position)) || !may_be_cell(word) || defined_names.count(to_lower_case(word)) != 0
            || !translate_word(word, row_offset, column_offset, result))
        {
            result.append(word);
        }
    }

    return result;
}

std::string resolve_shared_formula(shared_formula_data &shared_formulae, int shared_index, bool is_master_cell,
    const Cell_Reference &reference, const std::string &formula)
{
    if (!is_master_cell)
    {
        const auto shared = shared_formulae.formulae.find(shared_index);

        if (shared != shared_formulae.formulae.end())
        {
            const auto &origin = shared->second.origin;
            return translate_formula(shared->second.formula,
                static_cast<long long>(reference.row) - static_cast<long long>(origin.row),
                static_cast<long long>(reference.column) - static_cast<long long>(origin.column),
                shared_formulae.defined_names);
        }
    }
    else
    {
        auto &shared = shared_formulae.formulae[shared_index];
        shared.origin = reference;
        shared.formula = formula;
    }

    return formula;
}

} // namespace detail
} // namespace xlnt
