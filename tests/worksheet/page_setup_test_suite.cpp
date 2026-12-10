// Copyright (c) 2014-2022 Thomas Fussell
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

#include <xlnt/workbook/workbook.hpp>
#include <xlnt/worksheet/page_setup.hpp>
#include <xlnt/worksheet/worksheet.hpp>
#include <helpers/test_suite.hpp>

class page_setup_test_suite : public test_suite
{
public:
    page_setup_test_suite()
    {
        register_test(test_properties);
        register_test(test_fit_to_page_round_trip);
        register_test(test_fit_to_width_round_trip);
    }

    void test_properties()
    {
        xlnt::page_setup ps;

        xlnt_assert(!ps.has_paper_size());
        xlnt_assert_equals(ps.paper_size(), xlnt::paper_size::letter);
        ps.paper_size(xlnt::paper_size::executive);
        xlnt_assert(ps.has_paper_size());
        xlnt_assert_equals(ps.paper_size(), xlnt::paper_size::executive);

        xlnt_assert(!ps.has_scale());
        xlnt_assert_equals(ps.scale(), 100);
        // Allowed values are between 10 and 400. Values outside the range will be clipped.
        ps.scale(9);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 10);
        ps.scale(401);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 400);
        ps.scale(10);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 10);
        ps.scale(400);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 400);
        ps.scale(9);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 10);
        ps.scale(401);
        xlnt_assert(ps.has_scale());
        xlnt_assert_equals(ps.scale(), 400);

        xlnt_assert(!ps.orientation_.is_set());
        ps.orientation_.set(xlnt::orientation::landscape);
        xlnt_assert_equals(ps.orientation_.get(), xlnt::orientation::landscape);

        xlnt_assert(!ps.fit_to_page());
        ps.fit_to_page(true);
        xlnt_assert(ps.fit_to_page());

        xlnt_assert(ps.fit_to_height());
        ps.fit_to_height(false);
        xlnt_assert(!ps.fit_to_height());

        xlnt_assert(ps.fit_to_width());
        ps.fit_to_width(false);
        xlnt_assert(!ps.fit_to_width());
    }

    void test_fit_to_page_round_trip()
    {
        xlnt::workbook wb;
        xlnt::page_setup ps;
        ps.fit_to_page(true);
        ps.fit_to_height(false);
        wb.active_sheet().page_setup(ps);

        std::vector<std::uint8_t> data;
        wb.save(data);
        xlnt::workbook loaded;
        loaded.load(data);

        xlnt_assert(loaded.active_sheet().has_page_setup());
        xlnt::page_setup ps2 = loaded.active_sheet().page_setup();
        xlnt_assert(ps2.fit_to_page());
        xlnt_assert(ps2.fit_to_width());
        xlnt_assert(!ps2.fit_to_height());
    }

    void test_fit_to_width_round_trip()
    {
        xlnt::workbook wb;
        xlnt::page_setup ps;
        ps.fit_to_page(true);
        ps.fit_to_width(false);
        wb.active_sheet().page_setup(ps);

        std::vector<std::uint8_t> data;
        wb.save(data);
        xlnt::workbook loaded;
        loaded.load(data);

        xlnt_assert(loaded.active_sheet().has_page_setup());
        xlnt::page_setup ps2 = loaded.active_sheet().page_setup();
        xlnt_assert(ps2.fit_to_page());
        xlnt_assert(!ps2.fit_to_width());
        xlnt_assert(ps2.fit_to_height());
    }
};
static page_setup_test_suite x;
