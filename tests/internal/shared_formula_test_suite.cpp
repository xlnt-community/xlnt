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

#include <detail/serialization/shared_formula.hpp>
#include <helpers/test_suite.hpp>

class shared_formula_test_suite : public test_suite
{
public:
    shared_formula_test_suite()
    {
        register_test(test_translate_cells);
        register_test(test_translate_columns_and_rows);
        register_test(test_translate_outside_of_worksheet);
        register_test(test_translate_after_default_maximum);
        register_test(test_translate_sheet_names);
        register_test(test_translate_keeps_other_text);
    }

    void test_translate_cells()
    {
        using xlnt::detail::translate_formula;

        xlnt_assert_equals(translate_formula("A1", 0, 0), "A1");
        xlnt_assert_equals(translate_formula("A1+$B1*C$1-$D$1", 2, 3), "D3+$B3*F$1-$D$1");
        xlnt_assert_equals(translate_formula("SUM(A$1:A2,Z9)", 1, 1), "SUM(B$1:B3,AA10)");
        xlnt_assert_equals(translate_formula("C5&B4", -3, -1), "B2&A1");
        xlnt_assert_equals(translate_formula("XFC1048575", 1, 1), "XFD1048576");
    }

    void test_translate_columns_and_rows()
    {
        using xlnt::detail::translate_formula;

        xlnt_assert_equals(translate_formula("SUM(A:B)+SUM($A:B)", 2, 1), "SUM(B:C)+SUM($A:C)");
        xlnt_assert_equals(translate_formula("SUM(1:2)+SUM($1:2)", 2, 1), "SUM(3:4)+SUM($1:4)");
    }

    void test_translate_outside_of_worksheet()
    {
        using xlnt::detail::translate_formula;

        xlnt_assert_equals(translate_formula("A1+B2", -1, 0), "#REF!+B1");
        xlnt_assert_equals(translate_formula("A1+B2", 0, -1), "#REF!+A2");
        xlnt_assert_equals(translate_formula("SUM(A:B)+SUM(1:2)", -1, -1), "SUM(#REF!:A)+SUM(#REF!:1)");
        xlnt_assert_equals(translate_formula("A4294967295+A4294967294", 1, 0), "#REF!+A4294967295");
        xlnt_assert_equals(translate_formula("SUM(A$1:B$4294967295)", 1, 1), "SUM(B$1:C$4294967295)");
    }

    void test_translate_after_default_maximum()
    {
        using xlnt::detail::translate_formula;

        // xlnt supports more columns and rows than XFD1048576.
        xlnt_assert_equals(translate_formula("XFD1+A1048576", 1, 1), "XFE2+B1048577");
        xlnt_assert_equals(translate_formula("XFE1+A1048577", 1, 1), "XFF2+B1048578");
        xlnt_assert_equals(translate_formula("SUM(XFD:XFE)+SUM(1048576:1048577)", 1, 1), "SUM(XFE:XFF)+SUM(1048577:1048578)");

        // Defined names take precedence there.
        xlnt_assert_equals(translate_formula("A1*YTD2024+YTD2025", 1, 0, {"ytd2024"}), "A2*YTD2024+YTD2026");
        xlnt_assert_equals(translate_formula("SUM(A1:YTD2024)", 1, 0, {"ytd2024"}), "SUM(A2:YTD2024)");
        xlnt_assert_equals(translate_formula("A1*Ytd2024+SUM(A1:ytd2024)", 1, 0, {"ytd2024"}), "A2*Ytd2024+SUM(A2:ytd2024)");
        xlnt_assert_equals(translate_formula("A1*[1]!YTD2024", 1, 0), "A2*[1]!YTD2024");
    }

    void test_translate_sheet_names()
    {
        using xlnt::detail::translate_formula;

        xlnt_assert_equals(translate_formula("Sheet1!A1+Q1!A1", 1, 0), "Sheet1!A2+Q1!A2");
        xlnt_assert_equals(translate_formula("'A1 B1'!A1+'It''s A1'!A1", 1, 0), "'A1 B1'!A2+'It''s A1'!A2");
        xlnt_assert_equals(translate_formula("SUM(Jan:Mar!A1)", 1, 0), "SUM(Jan:Mar!A2)");
        xlnt_assert_equals(translate_formula("[1]Sheet1!A1", 1, 0), "[1]Sheet1!A2");
        xlnt_assert_equals(translate_formula("SUM(Sheet1!A1:Sheet1!B2)", 1, 1), "SUM(Sheet1!B2:Sheet1!C3)");
        xlnt_assert_equals(translate_formula("SUM('My Sheet'!A1:Sheet1!$B2)", 1, 1), "SUM('My Sheet'!B2:Sheet1!$B3)");
        xlnt_assert_equals(translate_formula("SUM([1]Jan:Mar!A1)", 1, 0), "SUM([1]Jan:Mar!A2)");
    }

    void test_translate_keeps_other_text()
    {
        using xlnt::detail::translate_formula;

        xlnt_assert_equals(translate_formula("\"A1 \"\"B1\"\"\"&A1", 1, 0), "\"A1 \"\"B1\"\"\"&A2");
        xlnt_assert_equals(translate_formula("LOG10(A1)+1E5+2.5E-3", 1, 0), "LOG10(A2)+1E5+2.5E-3");
        xlnt_assert_equals(translate_formula("my_A1+A1.x+ABCD1+A0+$A$0+A4294967296+TRUE", 1, 0), "my_A1+A1.x+ABCD1+A0+$A$0+A4294967296+TRUE");
        xlnt_assert_equals(translate_formula("SUM(Table1[A1],Table1[[#Data],[B1']]:[C1]])+A1", 1, 0), "SUM(Table1[A1],Table1[[#Data],[B1']]:[C1]])+A2");
        xlnt_assert_equals(translate_formula("IF(A1,TRUE,#N/A)+#REF!", 1, 0), "IF(A2,TRUE,#N/A)+#REF!");
        xlnt_assert_equals(translate_formula("", 1, 0), "");
    }
};

static shared_formula_test_suite x;
