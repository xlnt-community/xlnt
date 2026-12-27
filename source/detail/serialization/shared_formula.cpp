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

#include <cstddef>

#include <xlnt/cell/index_types.hpp>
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

// A cell (A1), column (A) or row (1), each part with an optional $
struct reference_parts
{
    bool has_column = false;
    bool has_row = false;
    bool absolute_column = false;
    bool absolute_row = false;
    long long column = 0;
    long long row = 0;
};

// Returns false if word is something else, for example a number, a function or a defined name.
bool parse_reference(const std::string &word, reference_parts &parts)
{
    std::size_t position = 0;
    bool absolute = word[position] == '$';
    position += absolute ? 1 : 0;

    const auto column_start = position;
    while (position < word.size() && is_letter(word[position]))
    {
        ++position;
    }

    const auto column_length = position - column_start;
    if (column_length > 3)
    {
        return false;
    }

    if (column_length > 0)
    {
        parts.has_column = true;
        parts.absolute_column = absolute;
        parts.column = xlnt::column_t::column_index_from_string(word.substr(column_start, column_length));

        if (parts.column > xlnt::constants::max_column_reference_default().index)
        {
            return false;
        }

        absolute = position < word.size() && word[position] == '$';
        position += absolute ? 1 : 0;
    }

    const auto row_start = position;
    while (position < word.size() && is_digit(word[position]) && position - row_start < 10)
    {
        parts.row = parts.row * 10 + (word[position] - '0');
        ++position;
    }

    if (position != word.size())
    {
        return false;
    }

    if (position == row_start)
    {
        return parts.has_column && !absolute;
    }

    parts.has_row = true;
    parts.absolute_row = absolute;

    return parts.row >= xlnt::constants::min_row() && parts.row <= xlnt::constants::max_row_reference_default();
}

std::string translate_reference(const reference_parts &parts, long long row_offset, long long column_offset)
{
    const auto column = parts.column + (parts.absolute_column ? 0 : column_offset);
    const auto row = parts.row + (parts.absolute_row ? 0 : row_offset);
    std::string result;

    if (parts.has_column)
    {
        if (column < xlnt::constants::min_column().index || column > xlnt::constants::max_column_reference_default().index)
        {
            return "#REF!";
        }

        result.append(parts.absolute_column ? "$" : "");
        result.append(xlnt::column_t::column_string_from_index(static_cast<xlnt::column_t::index_t>(column)));
    }

    if (parts.has_row)
    {
        if (row < xlnt::constants::min_row() || row > xlnt::constants::max_row_reference_default())
        {
            return "#REF!";
        }

        result.append(parts.absolute_row ? "$" : "");
        result.append(std::to_string(row));
    }

    return result;
}

} // namespace

namespace xlnt {
namespace detail {

std::string translate_formula(const std::string &formula, long long row_offset, long long column_offset)
{
    std::string result;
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
        reference_parts first;
        const auto is_reference = parse_reference(word, first);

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

            reference_parts second;

            // Columns (A:B) and rows (1:2) are only references as a range.
            if (is_reference && first.has_column != first.has_row && second_end != second_start && !is_name(next)
                && parse_reference(formula.substr(second_start, second_end - second_start), second)
                && first.has_column == second.has_column && first.has_row == second.has_row)
            {
                position = second_end;
                result.append(translate_reference(first, row_offset, column_offset));
                result.push_back(':');
                result.append(translate_reference(second, row_offset, column_offset));
                continue;
            }
        }

        if (is_reference && first.has_column && first.has_row && !is_name(next_character(position)))
        {
            result.append(translate_reference(first, row_offset, column_offset));
        }
        else
        {
            result.append(word);
        }
    }

    return result;
}

std::string resolve_shared_formula(shared_formula_map &formulas, int shared_index, bool is_master_cell,
    const Cell_Reference &reference, const std::string &formula)
{
    if (!is_master_cell)
    {
        const auto shared = formulas.find(shared_index);

        if (shared != formulas.end())
        {
            const auto &origin = shared->second.origin;
            return translate_formula(shared->second.formula,
                static_cast<long long>(reference.row) - static_cast<long long>(origin.row),
                static_cast<long long>(reference.column) - static_cast<long long>(origin.column));
        }
    }
    else
    {
        auto &shared = formulas[shared_index];
        shared.origin = reference;
        shared.formula = formula;
    }

    return formula;
}

} // namespace detail
} // namespace xlnt
