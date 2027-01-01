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

#include <algorithm>
#include <iostream>

#include <xlnt/xlnt.hpp>
#include <xlnt/utils/exceptions.hpp>
#include <helpers/temporary_file.hpp>
#include <helpers/test_suite.hpp>

#include <xlnt/cell/cell.hpp>
#include <xlnt/styles/format.hpp>
#include <xlnt/styles/style.hpp>
#include <xlnt/utils/environment.hpp>
#include <xlnt/utils/string_helpers.hpp>
#include <xlnt/workbook/calculation_properties.hpp>
#include <xlnt/workbook/workbook.hpp>
#include <xlnt/workbook/worksheet_iterator.hpp>
#include <xlnt/workbook/workbook_view.hpp>
#include <xlnt/worksheet/range.hpp>
#include <xlnt/worksheet/worksheet.hpp>

class workbook_test_suite : public test_suite
{
public:
    workbook_test_suite()
    {
        register_test(test_active_sheet);
        register_test(test_create_sheet);
        register_test(test_add_correct_sheet);
        register_test(test_add_sheet_from_other_workbook);
        register_test(test_add_sheet_at_index);
        register_test(test_remove_sheet);
        register_test(test_get_sheet_by_title);
        register_test(test_get_sheet_by_title_const);
        register_test(test_get_sheet_by_index);
        register_test(test_get_sheet_by_index_const);
        register_test(test_get_sheet_by_id);
        register_test(test_index_operator);
        register_test(test_contains);
        register_test(test_core_properties);
        register_test(test_extended_properties);
        register_test(test_custom_properties);
        register_test(test_title);
        register_test(test_view);
        register_test(test_code_name);
        register_test(test_file_version);
        register_test(test_app_name);
        register_test(test_last_edited);
        register_test(test_lowest_edited);
        register_test(test_rup_build);
        register_test(test_calculation_properties);
        register_test(test_iter);
        register_test(test_const_iter);
        register_test(test_get_index);
        register_test(test_get_sheet_names);
        register_test(test_add_named_range);
        register_test(test_get_named_range);
        register_test(test_remove_named_range);
        register_test(test_post_increment_iterator);
        register_test(test_clone);
        register_test(test_copy_constructor);
        register_test(test_copy_assignment_operator);
        register_test(test_copy_iterator);
        register_test(test_manifest);
        register_test(test_workbook_part_relationship_target);
        register_test(test_memory);
        register_test(test_clear);
        register_test(test_comparison);
        register_test(test_theme);
        register_test(test_id_gen);
        register_test(test_load_file);
        register_test(test_load_file_encrypted);
        register_test(test_load_file_encrypted_short_salt);
        register_test(test_load_file_encrypted_invalid_password);
        register_test(test_load_file_non_existent);
        register_test(test_Issue279);
        register_test(test_Issue353);
        register_test(test_Issue494);
        register_test(test_Issue90);
        register_test(test_Issue109);
        register_test(test_save_arbitrary_relationship_ids);
        register_test(test_modify_arbitrary_relationship_ids);
        register_test(test_unregister_relationship);
        register_test(test_style);
        register_test(test_builtin_style);
        register_test(test_thumbnail);
        register_test(test_sheet_moving);
        register_test(test_invalid_format_index);
    }

    void test_active_sheet()
    {
        xlnt::workbook wb;
        xlnt_assert_equals(wb.active_sheet(), wb[0]);

        wb.create_sheet();
        wb.create_sheet();
        wb.active_sheet(2);
        xlnt_assert_equals(wb.active_sheet(), wb[2]);
    }

    void test_create_sheet()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        auto last = std::distance(wb.begin(), wb.end()) - 1;
        xlnt_assert_equals(new_sheet, wb[last]);
    }

    void test_add_correct_sheet()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        new_sheet.cell("A6").value(1.498);
        wb.copy_sheet(new_sheet);
        xlnt_assert_differs(wb[1].id(), wb[2].id());
        xlnt_assert(wb[1].compare(wb[2], false));
        wb.create_sheet().cell("A6").value(1.497);
        xlnt_assert(!wb[1].compare(wb[3], false));
    }

    void test_add_sheet_from_other_workbook()
    {
        xlnt::workbook wb1, wb2;
        auto new_sheet = wb1.active_sheet();
        xlnt_assert_throws(wb2.copy_sheet(new_sheet), xlnt::invalid_parameter);
        xlnt_assert_throws(wb2.index(new_sheet), xlnt::invalid_parameter);
    }

    void test_add_sheet_at_index()
    {
        xlnt::workbook wb;
        auto ws = wb.active_sheet();
        ws.cell("B3").value(2);
        ws.title("Active");
        wb.copy_sheet(ws, 0);
        xlnt_assert_equals(wb.sheet_titles().at(0), "Sheet1");
        xlnt_assert_equals(wb.sheet_by_index(0).cell("B3").value<int>(), 2);
        xlnt_assert_equals(wb.sheet_titles().at(1), "Active");
        xlnt_assert_equals(wb.sheet_by_index(1).cell("B3").value<int>(), 2);
    }

    void test_remove_sheet()
    {
        xlnt::workbook wb, wb2;
        auto new_sheet = wb.create_sheet(0);
        new_sheet.title("removed");
        wb.remove_sheet(new_sheet);
        xlnt_assert(!wb.contains("removed"));
        xlnt_assert_throws(wb.remove_sheet(wb2.active_sheet()), xlnt::invalid_parameter);
    }

    void test_get_sheet_by_title()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        std::string title = "my sheet";
        new_sheet.title(title);
        auto found_sheet = wb.sheet_by_title(title);
        xlnt_assert_equals(new_sheet, found_sheet);
        xlnt_assert(!wb.contains("error"));
        xlnt_assert_throws(wb.sheet_by_title("error"), xlnt::key_not_found);
        const auto &wb_const = wb;
        xlnt_assert_throws(wb_const.sheet_by_title("error"), xlnt::key_not_found);
    }

    void test_get_sheet_by_title_const()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        std::string title = "my sheet";
        new_sheet.title(title);
        const xlnt::workbook &wbconst = wb;
        auto found_sheet = wbconst.sheet_by_title(title);
        xlnt_assert_equals(new_sheet, found_sheet);
    }

    void test_get_sheet_by_index()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        xlnt_assert_equals(wb.sheet_count(), 2);
        xlnt_assert_equals(new_sheet, wb.sheet_by_index(1)); // in range
        xlnt_assert_throws(wb.sheet_by_index(2), xlnt::invalid_parameter); // out of range
    }

    void test_get_sheet_by_index_const()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        const auto &wb_const = wb;
        xlnt_assert_equals(wb_const.sheet_count(), 2);
        xlnt_assert_equals(new_sheet, wb_const.sheet_by_index(1)); // in range
        xlnt_assert_throws(wb_const.sheet_by_index(2), xlnt::invalid_parameter); // out of range
    }

    void test_get_sheet_by_id()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        const auto &wb_const = wb;
        xlnt_assert(wb.has_sheet_id(2));
        xlnt_assert_equals(new_sheet, wb.sheet_by_id(2));
        xlnt_assert(!wb.has_sheet_id(3));
        xlnt_assert_throws(wb.sheet_by_id(3), xlnt::key_not_found);
        xlnt_assert(wb_const.has_sheet_id(2));
        xlnt_assert_equals(new_sheet, wb_const.sheet_by_id(2));
        xlnt_assert(!wb_const.has_sheet_id(3));
        xlnt_assert_throws(wb_const.sheet_by_id(3), xlnt::key_not_found);
    }

    void test_index_operator() // test_getitem
    {
        xlnt::workbook wb;
        xlnt_assert_throws_nothing(wb["Sheet1"]);
        xlnt_assert_throws(wb["NotThere"], xlnt::key_not_found);
        xlnt_assert_equals(wb.sheet_count(), 1);
        xlnt_assert_throws_nothing(wb[0]);
        xlnt_assert_throws(wb[1], xlnt::invalid_parameter);
    }

    void test_contains()
    {
        xlnt::workbook wb;
        xlnt_assert(wb.contains("Sheet1"));
        xlnt_assert(!wb.contains("NotThere"));
    }

    void test_core_properties()
    {
        xlnt::workbook wb;
        xlnt_assert(!wb.has_core_property(xlnt::core_property::keywords));
        xlnt_assert(wb.core_property(xlnt::core_property::keywords).is(xlnt::variant::type::null));

        wb.core_property(xlnt::core_property::keywords, "keyword1");

        xlnt_assert(wb.has_core_property(xlnt::core_property::keywords));
        xlnt_assert_equals(wb.core_property(xlnt::core_property::keywords), "keyword1");
    }

    void test_extended_properties()
    {
        xlnt::workbook wb;
        xlnt_assert(!wb.has_extended_property(xlnt::extended_property::words));
        xlnt_assert(wb.extended_property(xlnt::extended_property::words).is(xlnt::variant::type::null));

        wb.extended_property(xlnt::extended_property::words, "word1");

        xlnt_assert(wb.has_extended_property(xlnt::extended_property::words));
        xlnt_assert_equals(wb.extended_property(xlnt::extended_property::words), "word1");
    }

    void test_custom_properties()
    {
        xlnt::workbook wb;
        xlnt_assert(!wb.has_custom_property("VERY_CUSTOM"));
        xlnt_assert(wb.custom_property("VERY_CUSTOM").is(xlnt::variant::type::null));

        wb.custom_property("VERY_CUSTOM", "so custom!");

        xlnt_assert(wb.has_custom_property("VERY_CUSTOM"));
        xlnt_assert_equals(wb.custom_property("VERY_CUSTOM"), "so custom!");
    }

    void test_title()
    {
        xlnt::workbook wb;
        xlnt_assert(!wb.has_title());
        xlnt_assert_throws(wb.title(), xlnt::invalid_attribute);

        wb.title("Title");

        xlnt_assert(wb.has_title());
        xlnt_assert_equals(wb.title(), "Title");
    }

    void test_view()
    {
        xlnt::workbook wb;
        xlnt_assert(wb.has_view());
        xlnt_assert_throws_nothing(wb.view());
    }

    void test_code_name()
    {
        xlnt::workbook wb;
        xlnt_assert(!wb.has_code_name());
        xlnt_assert_throws(wb.code_name(), xlnt::invalid_attribute);

        wb.code_name("codename_xlnt");

        xlnt_assert(wb.has_code_name());
        xlnt_assert_equals(wb.code_name(), "codename_xlnt");
    }

    void test_file_version()
    {
        xlnt::workbook wb;
        wb.clear_file_version();
        xlnt_assert(!wb.has_file_version());
    }

    void test_app_name()
    {
        xlnt::workbook wb;
        wb.clear_file_version();
        xlnt_assert(!wb.has_file_version());
        xlnt_assert(!wb.has_app_name());
        xlnt_assert(wb.app_name().empty());

        wb.app_name("xlnt");

        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_app_name());
        xlnt_assert_equals(wb.app_name(), "xlnt");
    }

    void test_last_edited()
    {
        xlnt::workbook wb;
        wb.clear_file_version();
        xlnt_assert(!wb.has_file_version());
        xlnt_assert(!wb.has_last_edited());
        xlnt_assert_throws(wb.last_edited(), xlnt::invalid_attribute);
        xlnt_assert(wb.last_edited_str().empty());

        wb.last_edited(5);
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_last_edited());
        xlnt_assert_equals(wb.last_edited_str(), "5");
        xlnt_assert_equals(wb.last_edited(), 5);

        // String not beginning with a number.
        wb.last_edited("v2026 SP3");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_last_edited());
        xlnt_assert_equals(wb.last_edited_str(), "v2026 SP3");
        xlnt_assert_throws(wb.last_edited(), xlnt::invalid_attribute);

        // String beginning with a number.
        wb.last_edited("2026 SP3");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_last_edited());
        xlnt_assert_equals(wb.last_edited_str(), "2026 SP3");
        xlnt_assert_throws(wb.last_edited(), xlnt::invalid_attribute);

        // Improve code coverage when default-creating file version when setting a string
        wb.clear_file_version();
        wb.last_edited("v2026 SP3");
        xlnt_assert_equals(wb.last_edited_str(), "v2026 SP3");
    }

    void test_lowest_edited()
    {
        xlnt::workbook wb;
        wb.clear_file_version();
        xlnt_assert(!wb.has_file_version());
        xlnt_assert(!wb.has_lowest_edited());
        xlnt_assert_throws(wb.lowest_edited(), xlnt::invalid_attribute);
        xlnt_assert(wb.lowest_edited_str().empty());

        wb.lowest_edited(3);
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_lowest_edited());
        xlnt_assert_equals(wb.lowest_edited_str(), "3");
        xlnt_assert_equals(wb.lowest_edited(), 3);

        // String not beginning with a number.
        wb.lowest_edited("v2026 SP1");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_lowest_edited());
        xlnt_assert_equals(wb.lowest_edited_str(), "v2026 SP1");
        xlnt_assert_throws(wb.lowest_edited(), xlnt::invalid_attribute);

        // String beginning with a number.
        wb.lowest_edited("2026 SP1");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_lowest_edited());
        xlnt_assert_equals(wb.lowest_edited_str(), "2026 SP1");
        xlnt_assert_throws(wb.lowest_edited(), xlnt::invalid_attribute);

        // Improve code coverage when default-creating file version when setting a string
        wb.clear_file_version();
        wb.lowest_edited("v2026 SP1");
        xlnt_assert_equals(wb.lowest_edited_str(), "v2026 SP1");
    }

    void test_rup_build()
    {
        xlnt::workbook wb;
        wb.clear_file_version();
        xlnt_assert(!wb.has_file_version());
        xlnt_assert(!wb.has_rup_build());
        xlnt_assert_throws(wb.rup_build(), xlnt::invalid_attribute);
        xlnt_assert(wb.rup_build_str().empty());

        wb.rup_build(1234);
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_rup_build());
        xlnt_assert_equals(wb.rup_build_str(), "1234");
        xlnt_assert_equals(wb.rup_build(), 1234);

        // String not beginning with a number.
        wb.rup_build("b1234 nightly");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_rup_build());
        xlnt_assert_equals(wb.rup_build_str(), "b1234 nightly");
        xlnt_assert_throws(wb.rup_build(), xlnt::invalid_attribute);

        // String beginning with a number.
        wb.rup_build("1234 nightly");
        xlnt_assert(wb.has_file_version());
        xlnt_assert(wb.has_rup_build());
        xlnt_assert_equals(wb.rup_build_str(), "1234 nightly");
        xlnt_assert_throws(wb.rup_build(), xlnt::invalid_attribute);

        // Improve code coverage when default-creating file version when setting a string
        wb.clear_file_version();
        wb.rup_build("b1234 nightly");
        xlnt_assert_equals(wb.rup_build_str(), "b1234 nightly");
    }

    void test_calculation_properties()
    {
        xlnt::workbook wb;
        wb.clear_calculation_properties();
        xlnt_assert(!wb.has_calculation_properties());
        xlnt_assert_equals(wb.calculation_properties(), xlnt::calculation_properties());
        // Clearing again should never throw.
        xlnt_assert_throws_nothing(wb.clear_calculation_properties());

        xlnt::calculation_properties calc_props;
        wb.calculation_properties(calc_props);

        xlnt_assert(wb.has_calculation_properties());
        xlnt_assert_equals(wb.calculation_properties(), calc_props);
    }

    void test_iter()
    {
        xlnt::workbook wb;
        const auto& wb_const = wb;

        for (auto ws : wb)
        {
            xlnt_assert_equals(ws.title(), "Sheet1");
        }

        xlnt_assert_throws(*wb.end(), xlnt::invalid_parameter);
        xlnt_assert_throws(*wb_const.end(), xlnt::invalid_parameter);
        xlnt_assert_throws(*wb.cend(), xlnt::invalid_parameter);

        xlnt::workbook wb2;
        auto iter = wb.begin();
        auto iter_copy(iter); // copy ctor
        xlnt_assert_equals(iter, iter_copy);
        auto begin_2(wb2.begin());
        xlnt_assert_differs(begin_2, iter);
        iter = begin_2; // copy assign
        xlnt_assert_equals(iter, begin_2);
        iter = wb.begin();
        iter = std::move(begin_2);
        xlnt_assert_equals(iter, wb2.begin());

        auto citer = wb.cbegin();
        auto citer_copy(citer); // copy ctor
        xlnt_assert_equals(citer, citer_copy);
        auto cbegin_2(wb2.cbegin());
        xlnt_assert_differs(cbegin_2, citer);
        citer = cbegin_2; // copy assign
        xlnt_assert_equals(citer, cbegin_2);
        citer = wb.cbegin();
        citer = std::move(cbegin_2);
        xlnt_assert_equals(citer, wb2.cbegin());

        wb2.create_sheet(); // wb2 iterators assumed invalidated
        iter = wb2.begin();
        xlnt_assert_equals((*iter).title(), "Sheet1");
        ++iter;
        xlnt_assert_differs(iter, wb2.begin());
        xlnt_assert_equals((*iter).title(), "Sheet2");
        auto temp = --iter;
        xlnt_assert_equals((*temp).title(), "Sheet1");
        xlnt_assert_equals((*iter).title(), "Sheet1");
        iter++;
        xlnt_assert_equals((*iter).title(), "Sheet2");
        temp = iter++;
        xlnt_assert_equals((*temp).title(), "Sheet2");
        xlnt_assert_equals(iter, wb2.end());

        iter = temp--;
        xlnt_assert_equals((*iter).title(), "Sheet2");
        xlnt_assert_equals((*temp).title(), "Sheet1");

        xlnt_assert_equals(xlnt::worksheet_iterator{}, xlnt::worksheet_iterator{});
    }

    void test_const_iter()
    {
        const xlnt::workbook wb;

        for (auto ws : wb)
        {
            xlnt_assert_equals(ws.title(), "Sheet1");
        }

        xlnt::workbook wb2;
        auto iter = wb.cbegin();
        auto iter_copy(iter); // copy ctor
        xlnt_assert_equals(iter, iter_copy);
        auto begin_2(wb2.cbegin());
        xlnt_assert_differs(begin_2, iter);
        iter = begin_2; // copy assign
        xlnt_assert_equals(iter, begin_2);
        iter = wb.cbegin();
        iter = std::move(begin_2);
        xlnt_assert_equals(iter, wb2.cbegin());
        // wb2 iterators assumed invalidated
        wb2.create_sheet();
        iter = wb2.cbegin();
        xlnt_assert_equals((*iter).title(), "Sheet1");
        ++iter;
        xlnt_assert_differs(iter, wb2.cbegin());
        xlnt_assert_equals((*iter).title(), "Sheet2");
        auto temp = --iter;
        xlnt_assert_equals((*temp).title(), "Sheet1");
        xlnt_assert_equals((*iter).title(), "Sheet1");
        iter++;
        xlnt_assert_equals((*iter).title(), "Sheet2");
        temp = iter++;
        xlnt_assert_equals((*temp).title(), "Sheet2");
        xlnt_assert_equals(iter, wb2.cend());

        iter = temp--;
        xlnt_assert_equals((*iter).title(), "Sheet2");
        xlnt_assert_equals((*temp).title(), "Sheet1");

        xlnt_assert_equals(xlnt::const_worksheet_iterator{}, xlnt::const_worksheet_iterator{});
    }

    void test_get_index()
    {
        xlnt::workbook wb;
        wb.create_sheet().title("1");
        wb.create_sheet().title("2");

        auto sheet_index = wb.index(wb.sheet_by_title("1"));
        xlnt_assert_equals(sheet_index, 1);

        sheet_index = wb.index(wb.sheet_by_title("2"));
        xlnt_assert_equals(sheet_index, 2);
    }

    void test_get_sheet_names()
    {
        xlnt::workbook wb;
        wb.create_sheet().title("test_get_sheet_titles");

        const std::vector<std::string> expected_titles = {"Sheet1", "test_get_sheet_titles"};

        xlnt_assert_equals(wb.sheet_titles(), expected_titles);
    }

    void test_add_named_range()
    {
        xlnt::workbook wb, wb2;
        auto new_sheet = wb.create_sheet();
        wb.create_named_range("test_nr", new_sheet, "A1");
        xlnt_assert(new_sheet.has_named_range("test_nr"));
        xlnt_assert(wb.has_named_range("test_nr"));
        xlnt_assert_throws(wb2.create_named_range("test_nr", new_sheet, "A1"), xlnt::key_not_found);
    }

    void test_get_named_range()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        xlnt_assert(!wb.has_named_range("test_nr"));
        wb.create_named_range("test_nr", new_sheet, "A1");
        xlnt_assert(wb.has_named_range("test_nr"));
        auto found_range = wb.named_range("test_nr");
        auto expected_range = new_sheet.range("A1");
        xlnt_assert_equals(expected_range, found_range);
        xlnt_assert(!wb.has_named_range("test_nr2"));
        xlnt_assert_throws(wb.named_range("test_nr2"), xlnt::key_not_found);
    }

    void test_remove_named_range()
    {
        xlnt::workbook wb;
        auto new_sheet = wb.create_sheet();
        wb.create_named_range("test_nr", new_sheet, "A1");
        wb.remove_named_range("test_nr");
        xlnt_assert(!new_sheet.has_named_range("test_nr"));
        xlnt_assert(!wb.has_named_range("test_nr"));
        xlnt_assert_throws(wb.remove_named_range("test_nr"), xlnt::key_not_found);
        xlnt_assert_throws(wb.remove_named_range("test_nr2"), xlnt::key_not_found);
    }

    void test_post_increment_iterator()
    {
        xlnt::workbook wb;

        wb.create_sheet().title("Sheet2");
        wb.create_sheet().title("Sheet3");

        auto iter = wb.begin();

        xlnt_assert_equals((*(iter++)).title(), "Sheet1");
        xlnt_assert_equals((*(iter++)).title(), "Sheet2");
        xlnt_assert_equals((*(iter++)).title(), "Sheet3");
        xlnt_assert_equals(iter, wb.end());

        const auto wb_const = wb;

        auto const_iter = wb_const.begin();

        xlnt_assert_equals((*(const_iter++)).title(), "Sheet1");
        xlnt_assert_equals((*(const_iter++)).title(), "Sheet2");
        xlnt_assert_equals((*(const_iter++)).title(), "Sheet3");
        xlnt_assert_equals(const_iter, wb_const.end());
    }

    void test_clone()
    {
        xlnt::workbook wb1;
        wb1.create_sheet().title("NEW1");
        xlnt::workbook wb2_shallow_copy = wb1.clone(xlnt::workbook::clone_method::shallow_copy);
        wb1.sheet_by_title("NEW1").title("NEW_CHANGED");
        xlnt_assert(wb2_shallow_copy.contains("NEW_CHANGED"));
        xlnt_assert_throws_nothing(wb2_shallow_copy.sheet_by_title("NEW_CHANGED"));
        xlnt::workbook wb3_deep_copy = wb2_shallow_copy.clone(xlnt::workbook::clone_method::deep_copy);
        wb3_deep_copy.sheet_by_title("NEW_CHANGED").title("NEW_CHANGED_AGAIN");
        xlnt_assert(!wb2_shallow_copy.contains("NEW_CHANGED_AGAIN"));
        xlnt_assert_throws(wb2_shallow_copy.sheet_by_title("NEW_CHANGED_AGAIN"), xlnt::key_not_found);
        xlnt_assert(!wb1.contains("NEW_CHANGED_AGAIN"));
        xlnt_assert_throws(wb1.sheet_by_title("NEW_CHANGED_AGAIN"), xlnt::key_not_found);
        xlnt_assert_throws(wb1.clone(static_cast<xlnt::workbook::clone_method>(-123456789)), xlnt::invalid_parameter);
    }

    void test_copy_constructor()
    {
        xlnt::workbook wb1;
        wb1.create_sheet().title("NEW1");
        xlnt::workbook wb2_copy(wb1);
        wb1.sheet_by_title("NEW1").title("NEW_CHANGED");
        // Ensure shallow copy.
        xlnt_assert_throws_nothing(wb2_copy.sheet_by_title("NEW_CHANGED"));
    }

    void test_copy_assignment_operator()
    {
        xlnt::workbook wb1;
        wb1.create_sheet().title("NEW1");
        xlnt::workbook wb2_copy;
        wb2_copy = wb1;
        wb1.sheet_by_title("NEW1").title("NEW_CHANGED");
        // Ensure shallow copy.
        xlnt_assert_throws_nothing(wb2_copy.sheet_by_title("NEW_CHANGED"));
    }

    void test_copy_iterator()
    {
        xlnt::workbook wb;

        wb.create_sheet().title("Sheet2");
        wb.create_sheet().title("Sheet3");

        auto iter = wb.begin();
        xlnt_assert_equals((*iter).title(), "Sheet1");

        iter++;
        xlnt_assert_equals((*iter).title(), "Sheet2");

        auto copy = wb.begin();
        copy = iter;
        xlnt_assert_equals((*iter).title(), "Sheet2");
        xlnt_assert_equals(iter, copy);

        iter++;
        xlnt_assert_equals((*iter).title(), "Sheet3");
        xlnt_assert_differs(iter, copy);

        copy++;
        xlnt_assert_equals((*iter).title(), "Sheet3");
        xlnt_assert_equals(iter, copy);
    }

    void test_manifest()
    {
        xlnt::manifest m;
        xlnt_assert(!m.has_default_type("xml"));
        xlnt_assert_throws(m.default_type("xml"), xlnt::key_not_found);
        xlnt_assert(!m.has_content_type(xlnt::path("/")));
        xlnt_assert_throws(m.content_type(xlnt::path("/")), xlnt::key_not_found);
        xlnt_assert(!m.has_override_type(xlnt::path("/")));
        xlnt_assert_throws(m.override_type(xlnt::path("/")), xlnt::key_not_found);
        xlnt_assert(!m.has_relationship(xlnt::path("/"), xlnt::relationship_type::office_document));
        xlnt_assert_throws(m.relationship(xlnt::path("/"), xlnt::relationship_type::office_document), xlnt::key_not_found);
        xlnt_assert(!m.has_relationship(xlnt::path("/"), "test123"));
        xlnt_assert_throws(m.relationship(xlnt::path("/"), "test123"), xlnt::key_not_found);
        xlnt_assert(m.relationships(xlnt::path("xl/workbook.xml")).empty());
        m.register_default_type("xml", "my default type");
        xlnt_assert(m.has_content_type(xlnt::path("/xl/example.xml")));
        m.register_override_type(xlnt::path("/xl/example.xml"), "my override type");
        xlnt_assert(m.has_content_type(xlnt::path("/xl/example.xml")));
        xlnt_assert(!m.has_relationship(xlnt::path("/"), xlnt::relationship_type::thumbnail));
        m.register_relationship(xlnt::uri("/"), xlnt::relationship_type::thumbnail,
            xlnt::uri("docProps/thumbnail.jpeg"), xlnt::target_mode::internal);
        xlnt_assert(m.has_relationship(xlnt::path("/"), xlnt::relationship_type::thumbnail));
        xlnt_assert(!m.has_relationship(xlnt::path("/"), xlnt::relationship_type::office_document));
        xlnt_assert_throws(m.relationship(xlnt::path("/"), xlnt::relationship_type::office_document), xlnt::key_not_found);
        xlnt::relationship rel_thumbnail = m.relationship(xlnt::path("/"), xlnt::relationship_type::thumbnail);
        xlnt_assert(m.has_relationship(xlnt::path("/"), rel_thumbnail.id()));
        xlnt_assert_throws(m.relationship(xlnt::path("/"), "test123"), xlnt::key_not_found);
        xlnt_assert(m.unregister_relationship(xlnt::uri("/"), "?").empty());
        xlnt_assert(m.has_relationship(xlnt::path("/"), rel_thumbnail.id()));
    }

    void test_workbook_part_relationship_target()
    {
        xlnt::workbook workbook;
        workbook.add_shared_string(xlnt::rich_text("shared"));

        const auto workbook_relationship = workbook.manifest().relationship(
            xlnt::path("/"), xlnt::relationship_type::office_document);
        const auto workbook_path = workbook.manifest().canonicalize({workbook_relationship});
        const auto shared_strings_relationship = workbook.manifest().relationship(
            workbook_path, xlnt::relationship_type::shared_string_table);

        xlnt_assert_equals(shared_strings_relationship.target().path().string(), "sharedStrings.xml");
        xlnt_assert_equals(shared_strings_relationship.target().path().resolve(workbook_path.parent()).string(),
            "xl/sharedStrings.xml");
    }

    void test_memory()
    {
        xlnt::workbook wb, wb2;
        wb.active_sheet().title("swap");
        std::swap(wb, wb2);
        xlnt_assert_equals(wb.active_sheet().title(), "Sheet1");
        xlnt_assert_equals(wb2.active_sheet().title(), "swap");
        wb = wb2;
        xlnt_assert_equals(wb.active_sheet().title(), "swap");
    }

    void test_clear()
    {
        xlnt::workbook wb;
        xlnt::style s = wb.create_style("s");
        wb.active_sheet().cell("B2").value("B2");
        wb.active_sheet().cell("B2").style(s);
        xlnt_assert(wb.active_sheet().cell("B2").has_style());
        wb.clear_styles();
        xlnt_assert(!wb.active_sheet().cell("B2").has_style());
        xlnt::format format = wb.create_format();
        xlnt::font font;
        font.size(41);
        format.font(font, true);
        wb.active_sheet().cell("B2").format(format);
        xlnt_assert(wb.active_sheet().cell("B2").has_format());
        wb.clear_formats();
        xlnt_assert(!wb.active_sheet().cell("B2").has_format());
        wb.clear();
        xlnt_assert(wb.sheet_titles().empty());
    }

    void test_comparison()
    {
        xlnt::workbook wb, wb2;
        xlnt_assert(wb == wb);
        xlnt_assert(wb.compare(wb, true));
        xlnt_assert(wb.compare(wb, false));
        xlnt_assert(!(wb != wb));
        xlnt_assert(!(wb == wb2));
        xlnt_assert(wb != wb2);
        xlnt_assert(!wb.compare(wb2, true));
        xlnt_assert(wb.compare(wb2, false));


    }

    void test_theme()
    {
        xlnt::workbook wb;
        xlnt_assert(wb.has_theme());
        xlnt_assert_throws_nothing(wb.theme());
    }

    void test_id_gen()
    {
        xlnt::workbook wb;
        wb.create_sheet();
        wb.create_sheet();
        wb.remove_sheet(wb[1]);
        wb.create_sheet();
        xlnt_assert_differs(wb[1].id(), wb[2].id());
    }

    void test_load_file()
    {
        xlnt::path file = path_helper::test_file("2_minimal.xlsx");
        xlnt::workbook wb_path(file);
        // ctor from ifstream
        std::ifstream file_reader;
        path_helper::open_stream(file_reader, file);
        xlnt_assert(wb_path.compare(xlnt::workbook(file_reader), false));
        // load with string
        xlnt::workbook wb_load1;
        xlnt_assert_differs(wb_path, wb_load1);
        wb_load1.load(file.string());
        xlnt_assert(wb_path.compare(wb_load1, false));
#if XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN)
        // load with wstring
        xlnt::workbook wb_load2;
        wb_load2.load(file.wstring());
        xlnt_assert(wb_path.compare(wb_load2, false));
#endif
        // load with path
        xlnt::workbook wb_load3;
        wb_load3.load(file);
        xlnt_assert(wb_path.compare(wb_load3, false));
        // load with istream
        xlnt::workbook wb_load4;
        std::ifstream file_reader2;
        path_helper::open_stream(file_reader2, file);
        wb_load4.load(file_reader2);
        xlnt_assert(wb_path.compare(wb_load4, false));
        // load with vector
        std::ifstream file_reader3;
        path_helper::open_stream(file_reader3, file);
        file_reader3.unsetf(std::ios::skipws);
        std::vector<uint8_t> data(std::istream_iterator<uint8_t>{file_reader3},
            std::istream_iterator<uint8_t>());
        xlnt::workbook wb_load5;
        wb_load5.load(data);
        xlnt_assert(wb_path.compare(wb_load5, false));
        // load vector with empty data
        xlnt::workbook wb_load6;
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}), xlnt::invalid_file);
    }

    void test_load_file_encrypted()
    {
        const auto password = u8"\u043F\u0430\u0440\u043E\u043B\u044C"; // u8"пароль"
        xlnt::path file = path_helper::test_file("6_encrypted_libre.xlsx");
#ifdef __cpp_lib_char8_t
        // The reinterpret_cast is ugly as hell, but I'm not sure if duplicating
        // the path_helper and xlnt::path functionality is worth it...
        std::u8string file_as_string = reinterpret_cast<const char8_t *>(file.string().c_str());
#else
        std::string file_as_string = file.string();
#endif
        xlnt::workbook wb_path(file, password);
        // ctor from ifstream
        std::ifstream file_reader;
        path_helper::open_stream(file_reader, file);
        xlnt_assert(wb_path.compare(xlnt::workbook(file_reader, password), false));
        // load with string
        xlnt::workbook wb_load1;
        xlnt_assert_differs(wb_path, wb_load1);
        wb_load1.load(file_as_string, password);
        xlnt_assert(wb_path.compare(wb_load1, false));
#if XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN)
        // load with wstring
        xlnt::workbook wb_load2;
        wb_load2.load(file.wstring(), xlnt::to_char_ptr(password));
        xlnt_assert(wb_path.compare(wb_load2, false));
#endif
        // load with path
        xlnt::workbook wb_load3;
        wb_load3.load(file, password);
        xlnt_assert(wb_path.compare(wb_load3, false));
        // load with istream
        xlnt::workbook wb_load4;
        std::ifstream file_reader2;
        path_helper::open_stream(file_reader2, file);
        wb_load4.load(file_reader2, password);
        xlnt_assert(wb_path.compare(wb_load4, false));
        // load with vector
        std::ifstream file_reader3;
        path_helper::open_stream(file_reader3, file);
        file_reader3.unsetf(std::ios::skipws);
        std::vector<uint8_t> data(std::istream_iterator<uint8_t>{file_reader3},
            std::istream_iterator<uint8_t>());
        xlnt::workbook wb_load5;
        wb_load5.load(data, password);
        xlnt_assert(wb_path.compare(wb_load5, false));
        // load vector with empty data
        xlnt::workbook wb_load6;
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}, password), xlnt::invalid_file);
    }

    void test_load_file_encrypted_short_salt()
    {
        const xlnt::workbook reference(path_helper::test_file("5_encrypted_agile.xlsx"), "secret");
        const xlnt::workbook workbook(path_helper::test_file("5_encrypted_agile_short_salt.xlsx"), "secret");
        xlnt_assert(reference.compare(workbook, false));
    }

    void test_load_file_encrypted_invalid_password()
    {
        const auto invalid_password = u8"INVALID";
        xlnt::path file = path_helper::test_file("6_encrypted_libre.xlsx");
#ifdef __cpp_lib_char8_t
        // The reinterpret_cast is ugly as hell, but I'm not sure if duplicating
        // the path_helper and xlnt::path functionality is worth it...
        std::u8string file_as_string = reinterpret_cast<const char8_t *>(file.string().c_str());
#else
        std::string file_as_string = file.string();
#endif
        xlnt_assert_throws(xlnt::workbook(file, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(xlnt::workbook{file}, xlnt::invalid_password); // also invalid with no password
        // ctor from ifstream
        std::ifstream file_reader;
        path_helper::open_stream(file_reader, file);
        xlnt_assert_throws(xlnt::workbook(file_reader, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(xlnt::workbook{file_reader}, xlnt::invalid_password); // also invalid with no password
        // load with string
        xlnt::workbook wb_load1;
        xlnt_assert_throws(wb_load1.load(file_as_string, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(wb_load1.load(file_as_string), xlnt::invalid_password); // also invalid with no password
#if XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN)
        // load with wstring
        xlnt::workbook wb_load2;
        xlnt_assert_throws(wb_load2.load(file.wstring(), xlnt::to_char_ptr(invalid_password)), xlnt::invalid_password);
        xlnt_assert_throws(wb_load2.load(file.wstring()), xlnt::invalid_password); // also invalid with no password
#endif
        // load with path
        xlnt::workbook wb_load3;
        xlnt_assert_throws(wb_load3.load(file, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(wb_load3.load(file), xlnt::invalid_password); // also invalid with no password
        // load with istream
        xlnt::workbook wb_load4;
        std::ifstream file_reader2;
        path_helper::open_stream(file_reader2, file);
        xlnt_assert_throws(wb_load4.load(file_reader2, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(wb_load4.load(file_reader2), xlnt::invalid_password); // also invalid with no password
        // load with vector
        std::ifstream file_reader3;
        path_helper::open_stream(file_reader3, file);
        file_reader3.unsetf(std::ios::skipws);
        std::vector<uint8_t> data(std::istream_iterator<uint8_t>{file_reader3},
            std::istream_iterator<uint8_t>());
        xlnt::workbook wb_load5;
        xlnt_assert_throws(wb_load5.load(data, invalid_password), xlnt::invalid_password);
        xlnt_assert_throws(wb_load5.load(data), xlnt::invalid_password); // also invalid with no password
        // load vector with empty data
        xlnt::workbook wb_load6;
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}, invalid_password), xlnt::invalid_file);
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}), xlnt::invalid_file); // also invalid with no password
    }

    void test_load_file_non_existent()
    {
        xlnt::path file = path_helper::test_file("SHOULD NEVER EVER EXIST");
        const auto invalid_password = u8"INVALID"; // password shouldn't make a difference, but it's good for test coverage
#ifdef __cpp_lib_char8_t
        // The reinterpret_cast is ugly as hell, but I'm not sure if duplicating
        // the path_helper and xlnt::path functionality is worth it...
        std::u8string file_as_string = reinterpret_cast<const char8_t *>(file.string().c_str());
#else
        std::string file_as_string = file.string();
#endif
        xlnt_assert_throws(xlnt::workbook{file}, xlnt::invalid_file);
        // ctor from ifstream
        std::ifstream file_reader;
        path_helper::open_stream(file_reader, file);
        xlnt_assert_throws(xlnt::workbook{file_reader}, xlnt::invalid_file);
        // load with string
        xlnt::workbook wb_load1;
        xlnt_assert_throws(wb_load1.load(file_as_string), xlnt::invalid_file);
        xlnt_assert_throws(wb_load1.load(file_as_string, invalid_password), xlnt::invalid_file);
#if XLNT_HAS_FEATURE(FSTREAM_WIDE_OPEN)
        // load with wstring
        xlnt::workbook wb_load2;
        xlnt_assert_throws(wb_load2.load(file.wstring()), xlnt::invalid_file);
        xlnt_assert_throws(wb_load2.load(file.wstring(), xlnt::to_char_ptr(invalid_password)), xlnt::invalid_file);
#endif
        // load with path
        xlnt::workbook wb_load3;
        xlnt_assert_throws(wb_load3.load(file), xlnt::invalid_file);
        xlnt_assert_throws(wb_load3.load(file, invalid_password), xlnt::invalid_file);
        // load with istream
        xlnt::workbook wb_load4;
        std::ifstream file_reader2;
        path_helper::open_stream(file_reader2, file);
        xlnt_assert_throws(wb_load4.load(file_reader2), xlnt::invalid_file);
        xlnt_assert_throws(wb_load4.load(file_reader2, invalid_password), xlnt::invalid_file);
        // load with vector
        std::ifstream file_reader3;
        path_helper::open_stream(file_reader3, file);
        file_reader3.unsetf(std::ios::skipws);
        std::vector<uint8_t> data(std::istream_iterator<uint8_t>{file_reader3},
            std::istream_iterator<uint8_t>());
        xlnt::workbook wb_load5;
        xlnt_assert_throws(wb_load5.load(data), xlnt::invalid_file);
        xlnt_assert_throws(wb_load5.load(data, invalid_password), xlnt::invalid_file);
        // load vector with empty data
        xlnt::workbook wb_load6;
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}), xlnt::invalid_file);
        xlnt_assert_throws(wb_load6.load(std::vector<uint8_t>{}, invalid_password), xlnt::invalid_file);
    }

    void test_Issue279()
    {
        xlnt::workbook wb(path_helper::test_file("Issue279_workbook_delete_rename.xlsx"));
        while (wb.sheet_count() > 1)
        {
            if (wb[1].title() != "BOM")
            {
                wb.remove_sheet(wb[1]);
            }
            else
            {
                wb.remove_sheet(wb[0]);
            }
        }
        // get sheet bom change title
        auto ws1 = wb.sheet_by_index(0);
        ws1.title("checkedBom");
        // report sheet
        auto ws2 = wb.create_sheet(1);
        ws2.title("REPORT");
        //save a copy file
        wb.save("temp.xlsx");
    }

    void test_Issue353()
    {
        xlnt::workbook wb1;
        wb1.load(path_helper::test_file("Issue353_first_row_empty_w_properties.xlsx"));
        wb1.save("temp_issue353.xlsx");

        xlnt::workbook wb2;
        wb2.load("temp_issue353.xlsx");
        auto ws = wb2.active_sheet();
        xlnt_assert_equals(ws.row_properties(1).spans.get(), "1:8");
        xlnt_assert_equals(ws.row_properties(17).spans.get(), "2:7");
    }

    void test_Issue494()
    {
        xlnt::workbook wb;
        wb.load(path_helper::test_file("Issue494_shared_string.xlsx"));
        auto ws = wb.active_sheet();
        xlnt_assert_equals(ws.cell(2, 1).to_string(), "V1.00");
        xlnt_assert_equals(ws.cell(2, 2).to_string(), "V1.00");
    }

    void test_Issue90()
    {
        // Test for Issue #90: Parsing Exception: bad cell coordinates for definedName with Whole-Column Reference
        // This test verifies that workbooks with definedName entries containing whole-column references
        // (e.g., $A:$I) can be loaded without throwing exceptions.

        xlnt::workbook wb;

        xlnt_assert_throws_nothing(wb.load(path_helper::test_file("issue90_debug_test_file.xlsx")));

        xlnt_assert(wb.sheet_count() > 0);

        auto ws = wb.active_sheet();
        xlnt_assert_throws_nothing(ws.title());
    }

    void test_Issue109()
    {
        // Test for Issue #109 (Community): Notebook with invalid relations containing relative paths starting with ..
        // This test checks for whether it can open the file with the invalid paths. This is liberal mode. XLNT will
        // throw on this file when THROW_ON_INVALID_XML is defined

        xlnt::workbook wb;

        xlnt_assert_throws_nothing(wb.load(path_helper::test_file("issue109_noncompliant_relations.xlsx")));

        xlnt_assert(wb.sheet_count() > 0);

        auto ws = wb.active_sheet();
        xlnt_assert_throws_nothing(ws.title());
    }

    // The relationship IDs in this file start with rId2, have gaps or do not begin with "rId",
    // as in files written by e.g. ClosedXML and the Open XML SDK. The titles of parts are empty.
    void test_save_arbitrary_relationship_ids()
    {
        xlnt::workbook wb;
        wb.load(path_helper::test_file("21_arbitrary_relationship_ids.xlsx"));

        temporary_file temp_file;
        xlnt_assert_throws_nothing(wb.save(temp_file.get_path()));

        xlnt::workbook saved;
        xlnt_assert_throws_nothing(saved.load(temp_file.get_path()));
        xlnt_assert_equals(saved.sheet_titles(), std::vector<std::string>({"First", "Second"}));

        auto first = saved.sheet_by_title("First");
        xlnt_assert_equals(first.cell("A1").value<std::string>(), "first text");
        xlnt_assert_equals(first.cell("A1").hyperlink().url(), "https://example.com/");
        xlnt_assert_equals(first.cell("A2").value<int>(), 1);

        auto second = saved.sheet_by_title("Second");
        xlnt_assert_equals(second.cell("A1").value<std::string>(), "second text");
        xlnt_assert_equals(second.cell("A2").value<int>(), 2);
    }

    void test_modify_arbitrary_relationship_ids()
    {
        xlnt::workbook wb;
        wb.load(path_helper::test_file("21_arbitrary_relationship_ids.xlsx"));

        const auto workbook_path = wb.manifest().relationship(xlnt::path("/"),
            xlnt::relationship_type::office_document).target().path();
        const auto relationship_count = wb.manifest().relationships(workbook_path).size();

        auto third = wb.create_sheet();
        third.title("Third");
        third.cell("A2").value(3);
        xlnt_assert_equals(wb.manifest().relationships(workbook_path).size(), relationship_count + 1);

        wb.remove_sheet(wb.sheet_by_title("First"));
        xlnt_assert_equals(wb.manifest().relationships(workbook_path).size(), relationship_count);

        temporary_file temp_file;
        xlnt_assert_throws_nothing(wb.save(temp_file.get_path()));

        xlnt::workbook saved;
        xlnt_assert_throws_nothing(saved.load(temp_file.get_path()));
        xlnt_assert_equals(saved.sheet_titles(), std::vector<std::string>({"Second", "Third"}));
        xlnt_assert_equals(saved.sheet_by_title("Second").cell("A1").value<std::string>(), "second text");
        xlnt_assert_equals(saved.sheet_by_title("Third").cell("A2").value<int>(), 3);
    }

    void test_unregister_relationship()
    {
        const xlnt::uri source("xl/workbook.xml");
        const xlnt::path part("xl/workbook.xml");

        xlnt::manifest m;
        for (const auto &id : {"rId1", "rId2", "rId3", "rId6", "R8ed5f7fd73964d11"})
        {
            m.register_relationship(xlnt::relationship(id, xlnt::relationship_type::worksheet, source,
                xlnt::uri(std::string(id) + ".xml"), xlnt::target_mode::internal));
        }

        // only the IDs directly following the deleted one are shifted down
        const auto id_map = m.unregister_relationship(source, "rId2");
        xlnt_assert_equals(id_map.size(), 1);
        xlnt_assert_equals(id_map.at("rId3"), "rId2");
        xlnt_assert_equals(m.relationship(part, "rId1").target().to_string(), "rId1.xml");
        xlnt_assert_equals(m.relationship(part, "rId2").target().to_string(), "rId3.xml");
        xlnt_assert(!m.has_relationship(part, "rId3"));
        xlnt_assert_equals(m.relationship(part, "rId6").target().to_string(), "rId6.xml");

        // IDs in another format are deleted without any shift
        xlnt_assert(m.unregister_relationship(source, "R8ed5f7fd73964d11").empty());
        xlnt_assert(!m.has_relationship(part, "R8ed5f7fd73964d11"));
        xlnt_assert_equals(m.relationships(part).size(), 3);

        // unknown IDs do not change anything
        xlnt_assert(m.unregister_relationship(source, "rId4").empty());
        xlnt_assert(m.unregister_relationship(source, "R8ed5f7fd73964d11").empty());
        xlnt_assert(m.unregister_relationship(xlnt::uri("xl/unknown.xml"), "rId1").empty());
        xlnt_assert_equals(m.relationships(part).size(), 3);
    }

    void test_style()
    {
        xlnt::workbook wb;
        const auto &wb_const = wb;
        xlnt_assert(!wb.has_style("my_custom_style"));
        xlnt_assert_throws(wb.style("my_custom_style"), xlnt::key_not_found);
        xlnt_assert_throws(wb_const.style("my_custom_style"), xlnt::key_not_found);
        wb.create_style("my_custom_style");
        xlnt_assert(wb.has_style("my_custom_style"));
        xlnt_assert_throws_nothing(wb.style("my_custom_style"));
        xlnt_assert_throws_nothing(wb_const.style("my_custom_style"));
    }

    void test_builtin_style()
    {
        xlnt::workbook wb;
        xlnt_assert_throws(wb.create_builtin_style(std::numeric_limits<std::size_t>::max()), xlnt::invalid_parameter);
    }

    void test_thumbnail()
    {
        xlnt::workbook wb;
        xlnt_assert(wb.has_thumbnail());
        xlnt_assert_throws_nothing(wb.thumbnail());
    }

    void test_sheet_moving()
    {
        xlnt::workbook testWorkbook;
        testWorkbook.create_sheet();
        testWorkbook.create_sheet();
        testWorkbook.create_sheet();
        testWorkbook.create_sheet();
        testWorkbook.create_sheet();

        auto movingSheet = testWorkbook.sheet_by_index(3);

        // move sheet to the beginning
        size_t newIndex = 0;
        xlnt_assert_throws_nothing(testWorkbook.move_sheet(movingSheet, newIndex));
        xlnt_assert_equals(testWorkbook.index(movingSheet), newIndex);

        // move sheet to the middle
        newIndex = 2;
        xlnt_assert_throws_nothing(testWorkbook.move_sheet(movingSheet, newIndex));
        xlnt_assert_equals(testWorkbook.index(movingSheet), newIndex);

        // move sheet to the end
        newIndex = testWorkbook.sheet_count() - 1;
        xlnt_assert_throws_nothing(testWorkbook.move_sheet(movingSheet, newIndex));
        xlnt_assert_equals(testWorkbook.index(movingSheet), newIndex);

        // try to move to incorrect position
        newIndex = testWorkbook.sheet_count() + 100;
        xlnt_assert_throws(testWorkbook.move_sheet(movingSheet, newIndex), xlnt::invalid_parameter);

        // try to move a sheet belonging to another workbook inside test workbook
        newIndex = 2;
        xlnt::workbook externalWorkbook;
        auto exterbalSheet = externalWorkbook.sheet_by_index(0);
        xlnt_assert_throws(testWorkbook.move_sheet(exterbalSheet, newIndex), xlnt::invalid_parameter);
    }

    void test_invalid_format_index()
    {
        xlnt::workbook wb;
        xlnt_assert_throws (wb.format(wb.format_count()), xlnt::invalid_parameter);

        const xlnt::workbook& wb_const = wb;
        xlnt_assert_throws (wb_const.format(wb.format_count()), xlnt::invalid_parameter);
    }
};
static workbook_test_suite x;
