/**
 * @file umbc/ui.hpp
 *
 * Contains the prototype for the touchscreen UI used throughout the template.
 */

#ifndef _UMBC_UI_HPP_
#define _UMBC_UI_HPP_

// standard libraries
#include <cstdint>
#include <string>
#include <vector>

// local header files
#include "api.h"
#include "liblvgl/lvgl.h"

// namespaces used
using namespace pros;
using namespace std;


namespace umbc {

    /**
     * Draws menus and status information on the V5 Brain touchscreen
     */
    class UI {

        public:

            // duration in milliseconds to display a transient status message
            static constexpr std::uint32_t message_display_delay_ms = 1000;

            /**
             * VEX competition programs
             */
            enum class Competition : std::int32_t {
                V5RC = 0,
                VEX_U = 1
            };

            /**
             * Status message severity
             */
            enum class Tone : std::int32_t {
                NORMAL = 0,
                SUCCESS = 1,
                WARNING = 2,
                ERROR = 3,
                ACTIVE = 4,
                DISABLED = 5
            };

            /**
             * Touchscreen action card
             */
            struct Action {
                std::string label;
                std::string detail;
            };

        private:

            /**
             * Colors for the active UI theme
             */
            struct Colors {
                std::uint32_t background;
                std::uint32_t surface;
                std::uint32_t text;
                std::uint32_t text_secondary;
                std::uint32_t accent;
                std::uint32_t accent_text;
            };

            // interaction result values
            static constexpr std::size_t first_index = 0;
            static constexpr std::size_t cancelled_result = 0;
            static constexpr std::size_t saved_result = 1;
            static constexpr std::size_t last_result_offset = 1;
            static constexpr std::uint32_t no_custom_accent_color = 0;
            static constexpr std::uint32_t zero_value = 0;
            static constexpr std::uint32_t default_increment = 1;

            /**
             * State shared with LVGL event callbacks
             */
            struct Interaction {
                volatile bool finished = false;       // whether an interaction completed
                volatile std::size_t result = cancelled_result;  // final result returned to the caller
                std::size_t selected = first_index;               // currently selected option or value
                std::size_t back_result = cancelled_result;       // result returned by the Back action
                std::vector<lv_obj_t*> controls;      // controls participating in exclusive selection
                std::uint32_t minimum = zero_value;                // minimum adjustment value
                std::uint32_t maximum = zero_value;                // maximum adjustment value
                std::uint32_t increment = default_increment;       // amount changed per adjustment
                lv_obj_t* value_label = nullptr;       // label displaying an adjustment value
            };

            /**
             * Associates an LVGL event target with an interaction choice
             */
            struct EventBinding {
                umbc::UI::Interaction* interaction = nullptr;
                std::size_t index = first_index;
            };

            static constexpr std::int32_t default_style_selector = 0;
            static constexpr std::int16_t no_border_width = 0;
            static constexpr std::int16_t horizontal_padding_multiplier = 2;
            static constexpr std::int16_t circle_radius_divisor = 2;
            static constexpr std::int16_t list_padding = 6;
            static constexpr std::int16_t list_row_gap = 4;
            static constexpr std::int16_t full_percentage = 100;
            static constexpr std::uint16_t logo_flags = 0;
            static constexpr std::uint32_t logo_reserved = 0;

            // V5 Brain screen dimensions
            static constexpr std::int16_t screen_width = 480;
            static constexpr std::int16_t screen_height = 240;

            // layout dimensions
            static constexpr std::int16_t page_padding = 14;
            static constexpr std::int16_t logo_x = 14;
            static constexpr std::int16_t logo_y = 4;
            static constexpr std::int16_t header_text_x = 82;
            static constexpr std::int16_t header_text_without_logo_x = 14;
            static constexpr std::int16_t header_title_y = 8;
            static constexpr std::int16_t header_subtitle_x = 83;
            static constexpr std::int16_t header_subtitle_y = 39;
            static constexpr std::int16_t header_accent_x = 82;
            static constexpr std::int16_t header_accent_y = 58;
            static constexpr std::int16_t header_accent_height = 2;
            static constexpr std::int16_t card_padding = 12;
            static constexpr std::int16_t card_radius = 10;
            static constexpr std::int16_t card_height = 48;
            static constexpr std::int16_t card_gap = 6;

            // action menu dimensions
            static constexpr std::size_t action_column_count = 2;
            static constexpr std::size_t action_limit = 4;
            static constexpr std::size_t actions_full_width_limit = 2;
            static constexpr std::int16_t action_column_width = 220;
            static constexpr std::int16_t action_row_height = 72;
            static constexpr std::int16_t action_title_y = 5;
            static constexpr std::int16_t action_detail_y = 29;
            static constexpr std::int16_t action_list_y = 72;

            // radio selection dimensions
            static constexpr std::size_t radio_options_max = 3;
            static constexpr std::int16_t radio_row_height = 34;
            static constexpr std::int16_t radio_row_gap = 6;
            static constexpr std::int16_t radio_row_width = 452;
            static constexpr std::int16_t radio_indicator_size = 20;
            static constexpr std::int16_t radio_indicator_text_gap = 8;
            static constexpr std::int16_t radio_horizontal_padding = 10;
            static constexpr std::int32_t text_line_space = 0;
            static constexpr std::int32_t text_letter_space = 0;

            // bottom navigation dimensions
            static constexpr std::int16_t navigation_y = 194;
            static constexpr std::int16_t navigation_bottom = 232;
            static constexpr std::int16_t navigation_button_width = 216;
            static constexpr std::int16_t navigation_gap = 20;

            // status screen dimensions
            static constexpr std::int16_t status_x = 14;
            static constexpr std::int16_t status_y = 78;
            static constexpr std::int16_t status_bottom = 232;
            static constexpr std::int16_t status_dot_x = 32;
            static constexpr std::int16_t status_dot_y = 104;
            static constexpr std::int16_t status_dot_radius = 10;
            static constexpr std::int16_t status_title_x = 64;
            static constexpr std::int16_t status_title_y = 88;
            static constexpr std::int16_t status_detail_x = 32;
            static constexpr std::int16_t status_detail_y = 142;
            static constexpr std::int16_t status_footer_x = 32;
            static constexpr std::int16_t status_footer_y = 210;

            // list dimensions
            static constexpr std::int16_t list_content_y = 72;
            static constexpr std::int16_t list_button_y = 190;
            static constexpr std::int16_t list_button_bottom = 230;
            static constexpr std::int16_t list_content_height = 108;

            // numeric adjustment dimensions
            static constexpr std::int16_t adjust_panel_x = 28;
            static constexpr std::int16_t adjust_panel_right = 452;
            static constexpr std::int16_t adjust_panel_y = 78;
            static constexpr std::int16_t adjust_panel_bottom = 176;
            static constexpr std::int16_t adjust_button_x = 52;
            static constexpr std::int16_t adjust_button_width = 72;
            static constexpr std::int16_t adjust_button_height = 58;
            static constexpr std::int16_t adjust_decrease_y = 98;
            static constexpr std::int16_t adjust_increase_x = 356;
            static constexpr std::int16_t adjust_value_x = 140;
            static constexpr std::int16_t adjust_value_width = 200;
            static constexpr std::int16_t adjust_value_y = 102;
            static constexpr std::int16_t adjust_unit_x = 140;
            static constexpr std::int16_t adjust_unit_width = 200;
            static constexpr std::int16_t adjust_unit_y = 140;

            // confirmation dimensions
            static constexpr std::int16_t confirm_panel_x = 28;
            static constexpr std::int16_t confirm_panel_right = 452;
            static constexpr std::int16_t confirm_panel_y = 82;
            static constexpr std::int16_t confirm_panel_bottom = 176;
            static constexpr std::int16_t confirm_text_x = 48;
            static constexpr std::int16_t confirm_detail_y = 108;
            static constexpr std::int16_t confirm_button_y = 194;
            static constexpr std::int16_t confirm_button_bottom = 232;
            static constexpr std::int16_t confirm_button_left_right = 238;
            static constexpr std::int16_t confirm_button_right_left = 250;

            // semantic status colors
            static constexpr std::uint32_t status_active_color = 0x0046D27A;
            static constexpr std::uint32_t status_warning_color = 0x00FFC000;
            static constexpr std::uint32_t status_error_color = 0x00FF5353;

            // generic dark theme used until the team palette is configured
            static constexpr umbc::UI::Colors default_colors = {
                0x00101010, 0x00202020, 0x00FFFFFF,
                0x00C0C0C0, 0x00FFC000, 0x00000000
            };

            // embedded logo dimensions
            static constexpr std::int16_t logo_width = 56;
            static constexpr std::int16_t logo_height = 56;

            // event polling delay in milliseconds
            static constexpr std::uint32_t event_polling_delay_ms = 10;

            static umbc::UI::Colors colors;
            static std::string team_name;
            static std::string team_number;
            static umbc::UI::Competition competition;
            static bool is_logo_visible;
            static bool has_custom_accent;
            static std::uint32_t custom_accent;
            static std::uint32_t custom_accent_text;
            static lv_obj_t* screen;

            /**
             * @brief Retrieves the left coordinate for header text
             *
             * @return Header text coordinate for the current logo visibility
             */
            static std::int16_t header_x();

            /**
             * @brief Retrieves the active accent color
             *
             * @return Configured accent or current alliance override
             */
            static std::uint32_t active_accent();

            /**
             * @brief Retrieves the text color for the active accent
             *
             * @return Configured accent text or current alliance override
             */
            static std::uint32_t active_accent_text();

            /**
             * @brief Draws text on the UI screen
             *
             * @param x: Horizontal position of the text
             * @param y: Vertical position of the text
             * @param text: Text to draw
             * @param color: Text color
             * @param font: LVGL font to use
             */
            static void draw_text(std::int16_t x, std::int16_t y,
                const std::string& text, std::uint32_t color, const lv_font_t* font);

            /**
             * @brief Creates a styled LVGL button
             *
             * @param x: Horizontal position of the button
             * @param y: Vertical position of the button
             * @param width: Button width
             * @param height: Button height
             * @param text: Button label
             * @param primary: Whether the button should use the accent color
             * @param callback: Function called when the button is clicked
             * @param user_data: Data passed to the callback
             *
             * @return Created button
             */
            static lv_obj_t* draw_button(std::int16_t x, std::int16_t y,
                std::int16_t width, std::int16_t height, const std::string& text,
                bool primary, lv_event_cb_t callback, void* user_data);

            /**
             * @brief Draws a filled rectangle with rounded corners
             *
             * @param x0: Left coordinate
             * @param y0: Top coordinate
             * @param x1: Right coordinate
             * @param y1: Bottom coordinate
             * @param color: Fill color
             */
            static void draw_card(std::int16_t x0, std::int16_t y0,
                std::int16_t x1, std::int16_t y1, std::uint32_t color);

            /**
             * @brief Draws the application header
             *
             * @param title: Header title
             * @param subtitle: Header subtitle
             */
            static void draw_header(const std::string& title, const std::string& subtitle);

            /**
             * @brief Draws the embedded team logo
             *
             * @param x: Horizontal position of the logo
             * @param y: Vertical position of the logo
             */
            static void draw_logo(std::int16_t x, std::int16_t y);

            /**
             * @brief Draws a selectable action card
             *
             * @param x0: Left coordinate
             * @param y0: Top coordinate
             * @param x1: Right coordinate
             * @param y1: Bottom coordinate
             * @param action: Action labels to display
             * @param callback: Function called when the action is clicked
             * @param user_data: Data passed to the callback
             */
            static void draw_action(std::int16_t x0, std::int16_t y0,
                std::int16_t x1, std::int16_t y1, const umbc::UI::Action& action,
                lv_event_cb_t callback, void* user_data);

            /**
             * @brief Vertically centers a checkbox indicator and its text in a radio row
             *
             * @param option: Radio checkbox to style
             * @param text: Text displayed beside the indicator
             * @param height: Available radio row height
             */
            static void center_radio_content(lv_obj_t* option,
                const std::string& text, std::int16_t height);

            /**
             * @brief Applies the standard visual style to a radio option
             *
             * @param option: Radio checkbox to style
             * @param text: Text displayed beside the indicator
             * @param height: Radio row height
             */
            static void style_radio_option(lv_obj_t* option,
                const std::string& text, std::int16_t height);

            /**
             * @brief Creates Back and Continue buttons for a screen
             *
             * @param interaction: Interaction state to complete
             * @param primary_label: Label for the right primary action
             * @param primary_callback: Callback for the primary action
             * @param y0: Top coordinate of the buttons
             * @param y1: Bottom coordinate of the buttons
             */
            static void draw_navigation(umbc::UI::Interaction& interaction,
                const std::string& primary_label, lv_event_cb_t primary_callback,
                std::int16_t y0, std::int16_t y1);

            /**
             * @brief Draws the active theme's base screen
             */
            static void draw_background();

            /**
             * @brief Waits until an LVGL interaction callback completes
             *
             * @param interaction: Interaction state updated by LVGL callbacks
             */
            static void wait_for_interaction(umbc::UI::Interaction& interaction);

            /**
             * @brief Handles immediate selection of an LVGL control
             *
             * @param event: LVGL click event
             */
            static void selection_event(lv_event_t* event);

            /**
             * @brief Handles selection of a radio-style checkbox
             *
             * @param event: LVGL click event
             */
            static void radio_event(lv_event_t* event);

            /**
             * @brief Handles the Continue action
             *
             * @param event: LVGL click event
             */
            static void continue_event(lv_event_t* event);

            /**
             * @brief Handles a Back action
             *
             * @param event: LVGL click event
             */
            static void back_event(lv_event_t* event);

            /**
             * @brief Decreases an adjustment value
             *
             * @param event: LVGL click event
             */
            static void adjust_decrease_event(lv_event_t* event);

            /**
             * @brief Increases an adjustment value
             *
             * @param event: LVGL click event
             */
            static void adjust_increase_event(lv_event_t* event);

            /**
             * @brief Saves an adjustment value
             *
             * @param event: LVGL click event
             */
            static void adjust_save_event(lv_event_t* event);

            /**
             * @brief Calculates the status accent for a tone
             *
             * @param tone: Status severity or state
             *
             * @return Accent color for the tone
             */
            static std::uint32_t tone_color(umbc::UI::Tone tone);

            /**
             * @brief Converts a competition enum to its UI string
             *
             * @param competition: VEX competition program
             *
             * @return Display text for the competition
             */
            static std::string competition_name(
                umbc::UI::Competition competition);


        public:

            /**
             * @brief Sets the team name displayed by the touchscreen UI
             *
             * @param team_name: Organization or team name
             */
            static void set_team_name(const std::string& team_name);

            /**
             * @brief Sets the team number displayed by the touchscreen UI
             *
             * @param team_number: VEX team number
             */
            static void set_team_number(const std::string& team_number);

            /**
             * @brief Sets the competition displayed by the touchscreen UI
             *
             * @param competition: VEX competition program
             */
            static void set_competition(umbc::UI::Competition competition);

            /**
             * @brief Sets whether the bundled Retriever Robotics logo is displayed
             *
             * @param show_logo: Whether to display the bundled Retriever Robotics logo
             */
            static void set_logo_visibility(bool show_logo);

            /**
             * @brief Sets the screen background color
             *
             * @param color: Background color
             */
            static void set_background_color(pros::Color color);

            /**
             * @brief Sets the card and button surface color
             *
             * @param color: Surface color
             */
            static void set_surface_color(pros::Color color);

            /**
             * @brief Sets the primary text color
             *
             * @param color: Text color
             */
            static void set_text_color(pros::Color color);

            /**
             * @brief Sets the secondary text color
             *
             * @param color: Secondary text color
             */
            static void set_text_secondary_color(pros::Color color);

            /**
             * @brief Sets the primary accent color
             *
             * @param color: Accent color
             */
            static void set_accent_color(pros::Color color);

            /**
             * @brief Sets the text color drawn over the primary accent
             *
             * @param color: Accent text color
             */
            static void set_accent_text_color(pros::Color color);

            /**
             * @brief Overrides the current theme's accent color
             *
             * @param accent: Accent color
             * @param accent_text: Text color used over the accent
             */
            static void set_accent(std::uint32_t accent, std::uint32_t accent_text);

            /**
             * @brief Restores the active theme's default accent color
             */
            static void reset_accent();

            /**
             * @brief Displays a status screen
             *
             * @param title: Status title
             * @param detail: Optional supporting detail
             * @param tone: Status severity
             */
            static void show_status(const std::string& title, const std::string& detail = std::string(),
                umbc::UI::Tone tone = umbc::UI::Tone::NORMAL);

            /**
             * @brief Displays action cards and waits for one to be selected
             *
             * @param title: Menu title
             * @param subtitle: Optional menu subtitle
             * @param actions: Action cards to display
             *
             * @return Index of the selected action
             */
            static std::size_t choose(const std::string& title, const std::string& subtitle,
                const std::vector<umbc::UI::Action>& actions);

            /**
             * @brief Displays a radio selection screen with Continue and Back actions
             *
             * @param title: Selection title
             * @param subtitle: Optional selection subtitle
             * @param options: Options to display
             *
             * @return Selected option index. Otherwise options.size() for Back
             */
            static std::size_t choose_radio(const std::string& title,
                const std::string& subtitle,
                const std::vector<umbc::UI::Action>& options);

            /**
             * @brief Displays a scrollable list and waits for an item or Back to be selected
             *
             * @param title: List title
             * @param subtitle: Optional list subtitle
             * @param items: Items to display
             * @param selected: Index of the initially selected item
             *
             * @return Selected item index. Otherwise items.size() for Back
             */
            static std::size_t choose_list(const std::string& title, const std::string& subtitle,
                const std::vector<std::string>& items, std::size_t selected = 0);

            /**
             * @brief Displays a bounded numeric adjustment control
             *
             * @param title: Control title
             * @param subtitle: Optional control subtitle
             * @param value: Starting value and selected value when saved
             * @param minimum: Minimum accepted value
             * @param maximum: Maximum accepted value
             * @param increment: Amount changed by each adjustment
             * @param unit: Unit shown beside the value
             *
             * @return True if Save was selected. Otherwise false for Back
             */
            static bool adjust(const std::string& title, const std::string& subtitle,
                std::uint32_t& value, std::uint32_t minimum, std::uint32_t maximum,
                std::uint32_t increment, const std::string& unit);

            /**
             * @brief Displays a two-action confirmation prompt
             *
             * @param title: Prompt title
             * @param detail: Prompt detail
             * @param confirm_label: Primary action label
             * @param cancel_label: Secondary action label
             *
             * @return True if the primary action was selected. Otherwise false
             */
            static bool confirm(const std::string& title, const std::string& detail,
                const std::string& confirm_label, const std::string& cancel_label);
    };
}

#endif // _UMBC_UI_HPP_
