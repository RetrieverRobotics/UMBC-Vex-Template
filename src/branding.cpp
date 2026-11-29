/**
 * @file branding.cpp
 *
 * Contains the user-editable team branding displayed by the touchscreen UI.
 */

// standard libraries
#include <string>

// local header files
#include "api.h"
#include "umbc.h"

// namespaces used
using namespace pros;
using namespace umbc;
using namespace std;


void umbc::Robot::configure_ui() {

    // set the team name and number displayed in the UI
    umbc::UI::set_team_name("RETRIEVER ROBOTICS");
    umbc::UI::set_team_number("UMBC");

    // determine if the logo should be visible
    umbc::UI::set_logo_visibility(true);

    // select the VEX competition
    umbc::UI::set_competition(umbc::UI::Competition::VEX_U);

    // select colors from pros/colors.hpp to create the UI theme
    umbc::UI::set_background_color(pros::Color::black);
    umbc::UI::set_surface_color(pros::Color::dim_gray);
    umbc::UI::set_text_color(pros::Color::white_smoke);
    umbc::UI::set_text_secondary_color(pros::Color::dark_gray);
    umbc::UI::set_accent_color(pros::Color::gold);
    umbc::UI::set_accent_text_color(pros::Color::black);
}
