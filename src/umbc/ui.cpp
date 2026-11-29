/**
 * @file umbc/ui.cpp
 *
 * Contains the implementation for the touchscreen UI used throughout the template.
 */

// standard libraries
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

// local header files
#include "api.h"
#include "liblvgl/lvgl.h"
#include "umbc/log.hpp"
#include "umbc/ui.hpp"
#include "umbc/ui_logo.hpp"

// namespaces used
using namespace pros;
using namespace umbc;
using namespace std;


// static UI state
umbc::UI::Colors umbc::UI::colors = umbc::UI::default_colors;
std::string umbc::UI::team_name = "VEX Robotics";
std::string umbc::UI::team_number = "Team Number";
umbc::UI::Competition umbc::UI::competition = umbc::UI::Competition::V5RC;
bool umbc::UI::is_logo_visible = false;
bool umbc::UI::has_custom_accent = false;
std::uint32_t umbc::UI::custom_accent = umbc::UI::no_custom_accent_color;
std::uint32_t umbc::UI::custom_accent_text = umbc::UI::no_custom_accent_color;
lv_obj_t* umbc::UI::screen = nullptr;


// user configuration
std::int16_t umbc::UI::header_x() {

    return umbc::UI::is_logo_visible
        ? umbc::UI::header_text_x : umbc::UI::header_text_without_logo_x;
}


std::uint32_t umbc::UI::active_accent() {

    return umbc::UI::has_custom_accent
        ? umbc::UI::custom_accent : umbc::UI::colors.accent;
}


std::uint32_t umbc::UI::active_accent_text() {

    return umbc::UI::has_custom_accent
        ? umbc::UI::custom_accent_text : umbc::UI::colors.accent_text;
}


void umbc::UI::set_team_name(const std::string& team_name) {

    // preserve the generic fallback when no team name is configured
    umbc::UI::team_name = team_name.empty() ? umbc::UI::team_name : team_name;
}


void umbc::UI::set_team_number(const std::string& team_number) {

    // preserve the generic fallback when no team number is configured
    umbc::UI::team_number = team_number.empty() ? umbc::UI::team_number : team_number;
}


void umbc::UI::set_competition(umbc::UI::Competition competition) {
    umbc::UI::competition = competition;
}


void umbc::UI::set_logo_visibility(bool show_logo) {
    umbc::UI::is_logo_visible = show_logo;
}


void umbc::UI::set_background_color(pros::Color color) {
    umbc::UI::colors.background = static_cast<std::uint32_t>(color);
}


void umbc::UI::set_surface_color(pros::Color color) {
    umbc::UI::colors.surface = static_cast<std::uint32_t>(color);
}


void umbc::UI::set_text_color(pros::Color color) {
    umbc::UI::colors.text = static_cast<std::uint32_t>(color);
}


void umbc::UI::set_text_secondary_color(pros::Color color) {
    umbc::UI::colors.text_secondary = static_cast<std::uint32_t>(color);
}


void umbc::UI::set_accent_color(pros::Color color) {
    umbc::UI::colors.accent = static_cast<std::uint32_t>(color);
}


void umbc::UI::set_accent_text_color(pros::Color color) {
    umbc::UI::colors.accent_text = static_cast<std::uint32_t>(color);
}


std::string umbc::UI::competition_name(umbc::UI::Competition competition) {

    switch (competition) {

        case umbc::UI::Competition::V5RC: {
            return "V5RC";
        }

        case umbc::UI::Competition::VEX_U: {
            return "VEX U";
        }

        default: {
            ERROR("cannot display competition; invalid competition");
            return std::string();
        }
    }
}


void umbc::UI::set_accent(std::uint32_t accent, std::uint32_t accent_text) {
    umbc::UI::has_custom_accent = true;
    umbc::UI::custom_accent = accent;
    umbc::UI::custom_accent_text = accent_text;
}


void umbc::UI::reset_accent() {
    umbc::UI::has_custom_accent = false;
}


// LVGL drawing helpers
void umbc::UI::draw_card(std::int16_t x0, std::int16_t y0,
    std::int16_t x1, std::int16_t y1, std::uint32_t color) {

    lv_lock();
    lv_obj_t* card = lv_obj_create(umbc::UI::screen);
    lv_obj_remove_style_all(card);
    lv_obj_set_pos(card, x0, y0);
    lv_obj_set_size(card, x1 - x0, y1 - y0);
    lv_obj_set_style_bg_color(card, lv_color_hex(color),
        umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER,
        umbc::UI::default_style_selector);
    lv_obj_set_style_radius(card, umbc::UI::card_radius,
        umbc::UI::default_style_selector);
    lv_obj_set_style_border_width(card, umbc::UI::no_border_width,
        umbc::UI::default_style_selector);
    lv_unlock();
}


void umbc::UI::draw_background() {

    // rebuild the LVGL-owned screen so later kernel refreshes cannot erase the UI
    lv_lock();
    if (nullptr == umbc::UI::screen) {
        umbc::UI::screen = lv_obj_create(nullptr);
        lv_obj_remove_style_all(umbc::UI::screen);
    }
    else {
        lv_obj_clean(umbc::UI::screen);
    }
    lv_obj_set_size(umbc::UI::screen, umbc::UI::screen_width,
        umbc::UI::screen_height);
    lv_obj_set_style_bg_color(umbc::UI::screen,
        lv_color_hex(umbc::UI::colors.background),
        umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(umbc::UI::screen, LV_OPA_COVER,
        umbc::UI::default_style_selector);
    lv_screen_load(umbc::UI::screen);
    lv_unlock();
}


void umbc::UI::draw_text(std::int16_t x, std::int16_t y,
    const std::string& text, std::uint32_t color, const lv_font_t* font) {

    lv_lock();
    lv_obj_t* label = lv_label_create(umbc::UI::screen);
    lv_label_set_text(label, text.c_str());
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, lv_color_hex(color),
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_font(label, font, umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(label, LV_OPA_TRANSP,
        umbc::UI::default_style_selector);
    lv_unlock();
}


lv_obj_t* umbc::UI::draw_button(std::int16_t x, std::int16_t y,
    std::int16_t width, std::int16_t height, const std::string& text,
    bool primary, lv_event_cb_t callback, void* user_data) {

    lv_lock();
    lv_obj_t* button = lv_button_create(umbc::UI::screen);
    lv_obj_remove_style_all(button);
    lv_obj_set_pos(button, x, y);
    lv_obj_set_size(button, width, height);
    std::uint32_t accent = umbc::UI::active_accent();
    std::uint32_t accent_text = umbc::UI::active_accent_text();
    lv_obj_set_style_bg_color(button,
        lv_color_hex(primary ? accent : umbc::UI::colors.surface),
        umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER,
        umbc::UI::default_style_selector);
    lv_obj_set_style_radius(button, umbc::UI::card_radius,
        umbc::UI::default_style_selector);

    // secondary actions become accented while the touchscreen is held
    if (false == primary) {
        lv_obj_set_style_bg_color(button, lv_color_hex(accent), LV_STATE_PRESSED);
        lv_obj_set_style_text_color(button,
            lv_color_hex(accent_text),
            LV_STATE_PRESSED);
    }
    lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, user_data);

    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, text.c_str());
    lv_obj_center(label);
    lv_obj_set_style_text_color(label,
        lv_color_hex(primary ? accent_text : umbc::UI::colors.text),
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14,
        umbc::UI::default_style_selector);
    lv_unlock();
    return button;
}


void umbc::UI::draw_logo(std::int16_t x, std::int16_t y) {
    static const lv_image_dsc_t logo = {
        {
            LV_IMAGE_HEADER_MAGIC,
            LV_COLOR_FORMAT_XRGB8888,
            umbc::UI::logo_flags,
            umbc::UI::logo_width,
            umbc::UI::logo_height,
            umbc::UI::logo_width * static_cast<std::uint32_t>(
                sizeof(std::uint32_t)),
            umbc::UI::logo_reserved
        },
        umbc::UI::logo_width * umbc::UI::logo_height
            * static_cast<std::uint32_t>(sizeof(std::uint32_t)),
        reinterpret_cast<const std::uint8_t*>(umbc::ui_logo),
        nullptr
    };

    lv_lock();
    lv_obj_t* image = lv_image_create(umbc::UI::screen);
    lv_image_set_src(image, &logo);
    lv_obj_set_pos(image, x, y);
    lv_unlock();
}


void umbc::UI::draw_header(const std::string& title, const std::string& subtitle) {

    if (true == umbc::UI::is_logo_visible) {
        umbc::UI::draw_logo(umbc::UI::logo_x, umbc::UI::logo_y);
    }
    std::int16_t text_x = umbc::UI::header_x();
    umbc::UI::draw_text(text_x, umbc::UI::header_title_y,
        title, umbc::UI::colors.text, &lv_font_montserrat_24);
    umbc::UI::draw_text(text_x + (umbc::UI::header_subtitle_x
        - umbc::UI::header_text_x), umbc::UI::header_subtitle_y,
        subtitle, umbc::UI::colors.text_secondary,
        &lv_font_montserrat_12);

    // alliance accents override the configured accent without changing the palette
    umbc::UI::draw_card(text_x, umbc::UI::header_accent_y,
        umbc::UI::screen_width - umbc::UI::page_padding,
        umbc::UI::header_accent_y + umbc::UI::header_accent_height,
        umbc::UI::active_accent());
}


void umbc::UI::draw_action(std::int16_t x0, std::int16_t y0,
    std::int16_t x1, std::int16_t y1, const umbc::UI::Action& action,
    lv_event_cb_t callback, void* user_data) {

    std::uint32_t text_color = umbc::UI::colors.text;
    std::uint32_t detail_color = umbc::UI::colors.text_secondary;

    lv_lock();
    lv_obj_t* button = lv_button_create(umbc::UI::screen);
    lv_obj_remove_style_all(button);
    lv_obj_set_pos(button, x0, y0);
    lv_obj_set_size(button, x1 - x0, y1 - y0);
    lv_obj_set_style_bg_color(button, lv_color_hex(umbc::UI::colors.surface),
        umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER,
        umbc::UI::default_style_selector);
    lv_obj_set_style_radius(button, umbc::UI::card_radius,
        umbc::UI::default_style_selector);

    // navigation cards show their configured accent only while pressed
    lv_obj_set_style_bg_color(button,
        lv_color_hex(umbc::UI::active_accent()),
        LV_STATE_PRESSED);
    lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, user_data);

    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, action.label.c_str());
    lv_obj_set_pos(label, umbc::UI::card_padding,
        umbc::UI::action_title_y);
    lv_obj_set_width(label, x1 - x0
        - umbc::UI::horizontal_padding_multiplier * umbc::UI::card_padding);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_color(label, lv_color_hex(text_color),
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_color(label,
        lv_color_hex(umbc::UI::active_accent_text()),
        LV_STATE_PRESSED);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_18,
        umbc::UI::default_style_selector);

    if (false == action.detail.empty()) {
        lv_obj_t* detail = lv_label_create(button);
        lv_label_set_text(detail, action.detail.c_str());
        lv_obj_set_pos(detail, umbc::UI::card_padding,
            umbc::UI::action_detail_y);
        lv_obj_set_width(detail, x1 - x0
            - umbc::UI::horizontal_padding_multiplier * umbc::UI::card_padding);
        lv_obj_set_height(detail, y1 - y0 - umbc::UI::action_detail_y
            - umbc::UI::card_padding);
        lv_label_set_long_mode(detail, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_color(detail, lv_color_hex(detail_color),
            umbc::UI::default_style_selector);
        lv_obj_set_style_text_color(detail,
            lv_color_hex(umbc::UI::active_accent_text()),
            LV_STATE_PRESSED);
        lv_obj_set_style_text_font(detail, &lv_font_montserrat_10,
            umbc::UI::default_style_selector);
    }
    lv_unlock();
}


void umbc::UI::center_radio_content(lv_obj_t* option,
    const std::string& text, std::int16_t height) {

    lv_point_t text_size;
    lv_text_get_size(&text_size, text.c_str(), &lv_font_montserrat_14,
        umbc::UI::text_letter_space, umbc::UI::text_line_space,
        LV_COORD_MAX, LV_TEXT_FLAG_NONE);

    // retain left alignment while centering the combined content vertically
    std::int16_t content_height = static_cast<std::int16_t>(text_size.y);
    if (umbc::UI::radio_indicator_size > content_height) {
        content_height = umbc::UI::radio_indicator_size;
    }
    std::int16_t vertical_padding = (height - content_height)
        / umbc::UI::circle_radius_divisor;

    lv_obj_set_style_pad_left(option, umbc::UI::radio_horizontal_padding,
        LV_PART_MAIN);
    lv_obj_set_style_pad_right(option, umbc::UI::radio_horizontal_padding,
        LV_PART_MAIN);
    lv_obj_set_style_pad_top(option, vertical_padding,
        LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(option, vertical_padding,
        LV_PART_MAIN);
    lv_obj_set_style_pad_column(option,
        umbc::UI::radio_indicator_text_gap, LV_PART_MAIN);
}


void umbc::UI::style_radio_option(lv_obj_t* option,
    const std::string& text, std::int16_t height) {

    lv_obj_set_height(option, height);
    lv_obj_set_style_radius(option, umbc::UI::radio_indicator_size
        / umbc::UI::circle_radius_divisor, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(option, lv_color_hex(umbc::UI::colors.surface),
        LV_PART_MAIN);
    lv_obj_set_style_bg_opa(option, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(option, umbc::UI::card_radius, LV_PART_MAIN);
    lv_obj_set_style_text_color(option, lv_color_hex(umbc::UI::colors.text),
        LV_PART_MAIN);
    lv_obj_set_style_text_font(option, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_style_bg_color(option, lv_color_hex(umbc::UI::colors.accent),
        static_cast<lv_style_selector_t>(LV_PART_INDICATOR)
            | static_cast<lv_style_selector_t>(LV_STATE_CHECKED));
    umbc::UI::center_radio_content(option, text, height);
}


void umbc::UI::draw_navigation(umbc::UI::Interaction& interaction,
    const std::string& primary_label, lv_event_cb_t primary_callback,
    std::int16_t y0, std::int16_t y1) {

    std::int16_t button_height = y1 - y0;
    std::int16_t primary_x = umbc::UI::page_padding
        + umbc::UI::navigation_button_width
        + umbc::UI::navigation_gap;

    umbc::UI::draw_button(umbc::UI::page_padding, y0,
        umbc::UI::navigation_button_width, button_height,
        "Back", false, umbc::UI::back_event, &interaction);
    umbc::UI::draw_button(primary_x, y0,
        umbc::UI::navigation_button_width, button_height,
        primary_label, true, primary_callback, &interaction);
}


// LVGL event handlers
void umbc::UI::wait_for_interaction(umbc::UI::Interaction& interaction) {

    // LVGL callbacks update this state from the display task
    while (false == interaction.finished) {
        pros::Task::delay(umbc::UI::event_polling_delay_ms);
    }
}


void umbc::UI::selection_event(lv_event_t* event) {
    umbc::UI::EventBinding* binding = static_cast<umbc::UI::EventBinding*>(
        lv_event_get_user_data(event));
    binding->interaction->result = binding->index;
    binding->interaction->finished = true;
}


void umbc::UI::radio_event(lv_event_t* event) {
    umbc::UI::EventBinding* binding = static_cast<umbc::UI::EventBinding*>(
        lv_event_get_user_data(event));
    lv_obj_t* target = lv_event_get_current_target_obj(event);
    for (lv_obj_t* control : binding->interaction->controls) {
        lv_obj_remove_state(control, LV_STATE_CHECKED);
    }
    lv_obj_add_state(target, LV_STATE_CHECKED);
    binding->interaction->selected = binding->index;
}


void umbc::UI::continue_event(lv_event_t* event) {
    umbc::UI::Interaction* interaction = static_cast<umbc::UI::Interaction*>(
        lv_event_get_user_data(event));
    interaction->result = interaction->selected;
    interaction->finished = true;
}


void umbc::UI::back_event(lv_event_t* event) {
    umbc::UI::Interaction* interaction = static_cast<umbc::UI::Interaction*>(
        lv_event_get_user_data(event));
    interaction->result = interaction->back_result;
    interaction->finished = true;
}


void umbc::UI::adjust_decrease_event(lv_event_t* event) {
    umbc::UI::Interaction* interaction = static_cast<umbc::UI::Interaction*>(
        lv_event_get_user_data(event));
    interaction->selected = (interaction->selected - interaction->minimum
        >= interaction->increment)
        ? interaction->selected - interaction->increment : interaction->minimum;
    lv_label_set_text(interaction->value_label,
        std::to_string(interaction->selected).c_str());
}


void umbc::UI::adjust_increase_event(lv_event_t* event) {
    umbc::UI::Interaction* interaction = static_cast<umbc::UI::Interaction*>(
        lv_event_get_user_data(event));
    interaction->selected = (interaction->maximum - interaction->selected
        >= interaction->increment)
        ? interaction->selected + interaction->increment : interaction->maximum;
    lv_label_set_text(interaction->value_label,
        std::to_string(interaction->selected).c_str());
}


void umbc::UI::adjust_save_event(lv_event_t* event) {
    umbc::UI::Interaction* interaction = static_cast<umbc::UI::Interaction*>(
        lv_event_get_user_data(event));
    interaction->result = umbc::UI::saved_result;
    interaction->finished = true;
}


std::uint32_t umbc::UI::tone_color(umbc::UI::Tone tone) {

    switch (tone) {

        case umbc::UI::Tone::SUCCESS:
        case umbc::UI::Tone::ACTIVE: {
            return umbc::UI::status_active_color;
        }

        case umbc::UI::Tone::WARNING: {
            return umbc::UI::status_warning_color;
        }

        case umbc::UI::Tone::ERROR:
        case umbc::UI::Tone::DISABLED: {
            return umbc::UI::status_error_color;
        }

        case umbc::UI::Tone::NORMAL: {
            return umbc::UI::has_custom_accent
                ? umbc::UI::custom_accent : umbc::UI::colors.accent;
        }

        default: {
            ERROR("cannot determine status color; invalid tone");
            return umbc::UI::colors.accent;
        }
    }
}


// status screens
void umbc::UI::show_status(const std::string& title, const std::string& detail,
    umbc::UI::Tone tone) {

    umbc::UI::draw_background();
    umbc::UI::draw_header(umbc::UI::team_name, umbc::UI::team_number
        + " " + umbc::UI::competition_name(umbc::UI::competition));
    umbc::UI::draw_card(umbc::UI::status_x, umbc::UI::status_y,
        umbc::UI::screen_width - umbc::UI::page_padding,
        umbc::UI::status_bottom, umbc::UI::colors.surface);

    umbc::UI::draw_card(umbc::UI::status_dot_x - umbc::UI::status_dot_radius,
        umbc::UI::status_dot_y - umbc::UI::status_dot_radius,
        umbc::UI::status_dot_x + umbc::UI::status_dot_radius,
        umbc::UI::status_dot_y + umbc::UI::status_dot_radius,
        umbc::UI::tone_color(tone));
    umbc::UI::draw_text(umbc::UI::status_title_x, umbc::UI::status_title_y,
        title, umbc::UI::colors.text,
        &lv_font_montserrat_24);
    umbc::UI::draw_text(umbc::UI::status_detail_x, umbc::UI::status_detail_y,
        detail, umbc::UI::colors.text_secondary,
        &lv_font_montserrat_16);
    umbc::UI::draw_text(umbc::UI::status_footer_x, umbc::UI::status_footer_y,
        umbc::UI::team_number,
        umbc::UI::colors.text_secondary, &lv_font_montserrat_10);
}


// menu screens
std::size_t umbc::UI::choose(const std::string& title, const std::string& subtitle,
    const std::vector<umbc::UI::Action>& actions) {

    // navigation actions complete as soon as the user releases a card
    if (actions.empty()) {
        ERROR("cannot display UI menu; no actions provided");
        return umbc::UI::first_index;
    }
    if (umbc::UI::action_limit < actions.size()) {
        ERROR("cannot display UI menu; too many actions");
        return actions.size() - umbc::UI::last_result_offset;
    }

    umbc::UI::draw_background();
    umbc::UI::draw_header(title, subtitle);
    umbc::UI::Interaction interaction;
    std::vector<umbc::UI::EventBinding> bindings(actions.size());

    // lay out small action sets as stacked cards and larger sets as a compact grid
    for (std::size_t i = umbc::UI::first_index; actions.size() > i; ++i) {
        bindings[i] = {&interaction, i};
        std::int16_t column = static_cast<std::int16_t>(
            i % umbc::UI::action_column_count);
        std::int16_t row = static_cast<std::int16_t>(
            i / umbc::UI::action_column_count);
        std::int16_t x0 = umbc::UI::page_padding
            + column * (umbc::UI::action_column_width + umbc::UI::card_gap);
        std::int16_t y0 = umbc::UI::action_list_y
            + row * (umbc::UI::action_row_height + umbc::UI::card_gap);
        if (umbc::UI::actions_full_width_limit >= actions.size()) {
            x0 = umbc::UI::page_padding;
            y0 = umbc::UI::action_list_y + static_cast<std::int16_t>(i)
                * (umbc::UI::card_height + umbc::UI::card_gap);
        }
        std::int16_t width = (umbc::UI::actions_full_width_limit >= actions.size())
            ? umbc::UI::screen_width
                - umbc::UI::horizontal_padding_multiplier * umbc::UI::page_padding
            : umbc::UI::action_column_width;
        std::int16_t height = (umbc::UI::actions_full_width_limit >= actions.size())
            ? umbc::UI::card_height : umbc::UI::action_row_height;
        umbc::UI::draw_action(x0, y0, x0 + width, y0 + height, actions[i],
            umbc::UI::selection_event, &bindings[i]);
    }
    umbc::UI::wait_for_interaction(interaction);
    return interaction.result;
}


std::size_t umbc::UI::choose_radio(const std::string& title,
    const std::string& subtitle,
    const std::vector<umbc::UI::Action>& options) {

    if (options.empty()) {
        ERROR("cannot display UI radio menu; no options provided");
        return umbc::UI::first_index;
    }
    if (umbc::UI::radio_options_max < options.size()) {
        ERROR("cannot display UI radio menu; too many options");
        return options.size();
    }

    umbc::UI::draw_background();
    umbc::UI::draw_header(title, subtitle);
    umbc::UI::Interaction interaction;
    interaction.back_result = options.size();
    std::vector<umbc::UI::EventBinding> bindings(options.size());
    interaction.controls.reserve(options.size());

    lv_lock();
    // each checkbox represents one exclusive radio choice
    for (std::size_t i = umbc::UI::first_index; options.size() > i; ++i) {
        bindings[i] = {&interaction, i};
        lv_obj_t* option = lv_checkbox_create(umbc::UI::screen);
        interaction.controls.push_back(option);
        std::string option_text = options[i].label;
        if (false == options[i].detail.empty()) {
            option_text += "\n" + options[i].detail;
        }
        lv_checkbox_set_text(option, option_text.c_str());
        lv_obj_set_pos(option, umbc::UI::page_padding,
            umbc::UI::action_list_y + static_cast<std::int16_t>(i)
                * (umbc::UI::radio_row_height + umbc::UI::radio_row_gap));
        lv_obj_set_width(option, umbc::UI::radio_row_width);
        umbc::UI::style_radio_option(option, option_text,
            umbc::UI::radio_row_height);
        lv_obj_add_event_cb(option, umbc::UI::radio_event,
            LV_EVENT_CLICKED, &bindings[i]);
        if (umbc::UI::first_index == i) {
            lv_obj_add_state(option, LV_STATE_CHECKED);
        }
    }
    lv_unlock();

    umbc::UI::draw_navigation(interaction, "Continue",
        umbc::UI::continue_event, umbc::UI::navigation_y,
        umbc::UI::navigation_bottom);
    umbc::UI::wait_for_interaction(interaction);
    return interaction.result;
}


std::size_t umbc::UI::choose_list(const std::string& title, const std::string& subtitle,
    const std::vector<std::string>& items, std::size_t selected) {

    if (items.empty()) {
        ERROR("cannot display UI list; no items provided");
        return umbc::UI::first_index;
    }

    umbc::UI::draw_background();
    umbc::UI::draw_header(title, subtitle);
    umbc::UI::Interaction interaction;
    interaction.back_result = items.size();

    // restore the current configuration, falling back to the first available file
    interaction.selected = (items.size() > selected) ? selected
        : umbc::UI::first_index;
    std::vector<umbc::UI::EventBinding> bindings(items.size());
    interaction.controls.reserve(items.size());

    lv_lock();
    lv_obj_t* list = lv_obj_create(umbc::UI::screen);
    lv_obj_set_pos(list, umbc::UI::page_padding, umbc::UI::list_content_y);
    lv_obj_set_size(list, umbc::UI::screen_width
        - umbc::UI::horizontal_padding_multiplier * umbc::UI::page_padding,
        umbc::UI::list_content_height);
    lv_obj_set_style_bg_color(list, lv_color_hex(umbc::UI::colors.background),
        umbc::UI::default_style_selector);
    lv_obj_set_style_bg_opa(list, LV_OPA_COVER,
        umbc::UI::default_style_selector);
    lv_obj_set_style_border_width(list, umbc::UI::no_border_width,
        umbc::UI::default_style_selector);
    lv_obj_set_style_radius(list, umbc::UI::card_radius,
        umbc::UI::default_style_selector);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(list, umbc::UI::list_padding,
        umbc::UI::default_style_selector);
    lv_obj_set_style_pad_gap(list, umbc::UI::list_row_gap,
        umbc::UI::default_style_selector);

    // a vertical flex layout keeps arbitrary-length recording lists scrollable
    for (std::size_t i = umbc::UI::first_index; items.size() > i; ++i) {
        bindings[i] = {&interaction, i};
        lv_obj_t* option = lv_checkbox_create(list);
        interaction.controls.push_back(option);
        lv_checkbox_set_text(option, items[i].c_str());
        lv_obj_set_width(option, LV_PCT(umbc::UI::full_percentage));
        umbc::UI::style_radio_option(option, items[i],
            umbc::UI::radio_row_height);
        lv_obj_add_event_cb(option, umbc::UI::radio_event,
            LV_EVENT_CLICKED, &bindings[i]);
        if (interaction.selected == i) {
            lv_obj_add_state(option, LV_STATE_CHECKED);
        }
    }
    lv_unlock();

    umbc::UI::draw_navigation(interaction, "Continue",
        umbc::UI::continue_event, umbc::UI::list_button_y,
        umbc::UI::list_button_bottom);
    umbc::UI::wait_for_interaction(interaction);
    return interaction.result;
}


bool umbc::UI::adjust(const std::string& title, const std::string& subtitle,
    std::uint32_t& value, std::uint32_t minimum, std::uint32_t maximum,
    std::uint32_t increment, const std::string& unit) {

    if (minimum > maximum) {
        ERROR("cannot display UI adjustment; minimum exceeds maximum");
        return false;
    }
    if (umbc::UI::zero_value == increment) {
        ERROR("cannot display UI adjustment; increment is zero");
        return false;
    }
    value = std::max(minimum, std::min(value, maximum));

    umbc::UI::draw_background();
    umbc::UI::draw_header(title, subtitle);
    umbc::UI::draw_card(umbc::UI::adjust_panel_x, umbc::UI::adjust_panel_y,
        umbc::UI::adjust_panel_right, umbc::UI::adjust_panel_bottom,
        umbc::UI::colors.surface);

    umbc::UI::Interaction interaction;
    interaction.minimum = minimum;
    interaction.maximum = maximum;
    interaction.increment = increment;
    interaction.selected = value;
    interaction.back_result = umbc::UI::cancelled_result;

    lv_lock();
    lv_obj_t* value_label = lv_label_create(umbc::UI::screen);
    interaction.value_label = value_label;
    lv_label_set_text(value_label, std::to_string(value).c_str());
    lv_obj_set_pos(value_label, umbc::UI::adjust_value_x,
        umbc::UI::adjust_value_y);
    lv_obj_set_width(value_label, umbc::UI::adjust_value_width);
    lv_obj_set_style_text_color(value_label,
        lv_color_hex(umbc::UI::colors.text),
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_font(value_label, &lv_font_montserrat_30,
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_align(value_label, LV_TEXT_ALIGN_CENTER,
        umbc::UI::default_style_selector);

    lv_obj_t* unit_label = lv_label_create(umbc::UI::screen);
    lv_label_set_text(unit_label, unit.c_str());
    lv_obj_set_pos(unit_label, umbc::UI::adjust_unit_x,
        umbc::UI::adjust_unit_y);
    lv_obj_set_width(unit_label, umbc::UI::adjust_unit_width);
    lv_obj_set_style_text_color(unit_label,
        lv_color_hex(umbc::UI::colors.text_secondary),
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_font(unit_label, &lv_font_montserrat_14,
        umbc::UI::default_style_selector);
    lv_obj_set_style_text_align(unit_label, LV_TEXT_ALIGN_CENTER,
        umbc::UI::default_style_selector);

    lv_unlock();

    // arrow buttons adjust locally; only Save writes the result back to the caller
    umbc::UI::draw_button(umbc::UI::adjust_button_x,
        umbc::UI::adjust_decrease_y, umbc::UI::adjust_button_width,
        umbc::UI::adjust_button_height, LV_SYMBOL_LEFT, false,
        umbc::UI::adjust_decrease_event, &interaction);
    umbc::UI::draw_button(umbc::UI::adjust_increase_x,
        umbc::UI::adjust_decrease_y, umbc::UI::adjust_button_width,
        umbc::UI::adjust_button_height, LV_SYMBOL_RIGHT, false,
        umbc::UI::adjust_increase_event, &interaction);
    umbc::UI::draw_navigation(interaction, "Save",
        umbc::UI::adjust_save_event, umbc::UI::navigation_y,
        umbc::UI::navigation_bottom);
    umbc::UI::wait_for_interaction(interaction);
    if (umbc::UI::saved_result == interaction.result) {
        value = interaction.selected;
        return true;
    }
    return false;
}


bool umbc::UI::confirm(const std::string& title, const std::string& detail,
    const std::string& confirm_label, const std::string& cancel_label) {

    umbc::UI::draw_background();
    umbc::UI::draw_header(title, "Review the selection before continuing");
    umbc::UI::draw_card(umbc::UI::confirm_panel_x, umbc::UI::confirm_panel_y,
        umbc::UI::confirm_panel_right, umbc::UI::confirm_panel_bottom,
        umbc::UI::colors.surface);

    umbc::UI::draw_text(umbc::UI::confirm_text_x, umbc::UI::confirm_detail_y,
        detail, umbc::UI::colors.text,
        &lv_font_montserrat_16);
    umbc::UI::Interaction interaction;
    std::vector<umbc::UI::EventBinding> bindings = {
        {&interaction, umbc::UI::cancelled_result},
        {&interaction, umbc::UI::saved_result}
    };

    // cancel actions stay left of the accented confirmation action
    umbc::UI::draw_button(umbc::UI::confirm_panel_x,
        umbc::UI::confirm_button_y,
        umbc::UI::confirm_button_left_right - umbc::UI::confirm_panel_x,
        umbc::UI::confirm_button_bottom - umbc::UI::confirm_button_y,
        cancel_label, false, umbc::UI::selection_event,
        &bindings[umbc::UI::first_index]);
    umbc::UI::draw_button(umbc::UI::confirm_button_right_left,
        umbc::UI::confirm_button_y, umbc::UI::confirm_panel_right
            - umbc::UI::confirm_button_right_left,
        umbc::UI::confirm_button_bottom - umbc::UI::confirm_button_y,
        confirm_label, true, umbc::UI::selection_event,
        &bindings[umbc::UI::saved_result]);
    umbc::UI::wait_for_interaction(interaction);
    return umbc::UI::saved_result == interaction.result;
}
