/**
 * @file umbc/menu.cpp
 *
 * Contains the implementation for the Menu class. The Menu class contains
 * various sub-menus for putting the robot into different modes.
 */

// standard libraries
#include <cstdint>
#include <string>
#include <vector>

// local header files
#include "api.h"
#include "umbc.h"

// namespaces used
using namespace pros;
using namespace umbc;
using namespace std;


umbc::Robot::MatchType umbc::Menu::menu_match() {

    std::vector<umbc::UI::Action> actions = {
        {"Competition", "Tournament match"},
        {"Skills", "Skills challenge"},
        {"Utilities", "Autonomous, timing and appearance"}
    };
    std::size_t selection = umbc::UI::choose("Select Match Type",
        "Choose how the robot will run", actions);

    if (this->selection_first == selection) {
        INFO("tournament selected for match type");
        return umbc::Robot::MatchType::TOURNAMENT;
    }
    if (this->selection_second == selection) {
        INFO("skills selected for match type");
        return umbc::Robot::MatchType::SKILLS;
    }

    INFO("utilities selected");
    return umbc::Robot::MatchType::NONE;
}


umbc::Robot::AllianceColor umbc::Menu::menu_alliance() {

    std::vector<umbc::UI::Action> actions = {
        {"Red Alliance", "Competition side: red"},
        {"Blue Alliance", "Competition side: blue"}
    };
    std::size_t selection = umbc::UI::choose_radio("Alliance Color",
        "Choose the match alliance", actions);

    if (this->selection_first == selection) {
        INFO("red selected for alliance color");
        return umbc::Robot::AllianceColor::RED;
    }
    if (this->selection_second == selection) {
        INFO("blue selected for alliance color");
        return umbc::Robot::AllianceColor::BLUE;
    }

    INFO("no alliance color selected");
    return umbc::Robot::AllianceColor::NONE;
}


umbc::Robot::Mode umbc::Menu::menu_mode() {

    std::vector<umbc::UI::Action> actions = {
        {"Competition", "Run autonomous and driver control"},
        {"Train Autonomous", "Record controller input"}
    };
    std::size_t selection = umbc::UI::choose_radio("Select Mode",
        "Choose the robot's operating mode", actions);

    if (this->selection_first == selection) {
        INFO("competition selected for mode");
        return umbc::Robot::Mode::COMPETITION;
    }
    if (this->selection_second == selection) {
        INFO("train autonomous selected for mode");
        return umbc::Robot::Mode::TRAIN_AUTONOMOUS;
    }

    INFO("no mode selected");
    return umbc::Robot::Mode::NONE;
}


umbc::Menu::Utility umbc::Menu::menu_utilities() {

    std::vector<umbc::UI::Action> actions = {
        {"Select Autonomous", "Choose a programmed or recorded routine"},
        {"Match Time", "Set the autonomous duration"},
        {"Appearance", "Choose a display color theme"},
        {"Back", "Return to match type"}
    };
    std::size_t selection = umbc::UI::choose("Utilities",
        "Configure this robot", actions);

    if (this->selection_first == selection) {
        INFO("select autonomous selected for utility");
        return umbc::Menu::Utility::SELECT_AUTONOMOUS;
    }
    if (this->selection_second == selection) {
        INFO("match time selected for utility");
        return umbc::Menu::Utility::SET_MATCH_TIME;
    }
    if (this->selection_third == selection) {
        INFO("appearance selected for utility");
        this->menu_theme();
    }

    INFO("back selected");
    return umbc::Menu::Utility::NONE;
}


umbc::Robot::MatchType umbc::Menu::menu_autonomous_category() {

    std::vector<umbc::UI::Action> actions = {
        {"Competition", "Tournament autonomous"},
        {"Skills", "Skills autonomous"}
    };
    std::size_t selection = umbc::UI::choose_radio("Select Autonomous",
        "Choose a match category", actions);

    if (this->selection_first == selection) {
        INFO("competition selected for autonomous category");
        return umbc::Robot::MatchType::TOURNAMENT;
    }
    if (this->selection_second == selection) {
        INFO("skills selected for autonomous category");
        return umbc::Robot::MatchType::SKILLS;
    }

    INFO("back selected");
    return umbc::Robot::MatchType::NONE;
}


umbc::Robot::AutonomousType umbc::Menu::menu_autonomous_type(
    umbc::Robot::MatchType category) {

    std::string title = (umbc::Robot::MatchType::SKILLS == category)
        ? "Skills Autonomous" : "Competition Autonomous";
    std::vector<umbc::UI::Action> actions = {
        {"Recorded", "Replay controller input from a recording"},
        {"Programmed", "Run code from autonomous.cpp"}
    };
    std::size_t selection = umbc::UI::choose_radio(title,
        "Choose an autonomous source", actions);

    if (umbc::Menu::selection_first == selection) {
        INFO("recorded selected for autonomous type");
        return umbc::Robot::AutonomousType::RECORDED;
    }
    if (umbc::Menu::selection_second == selection) {
        INFO("programmed selected for autonomous type");
        return umbc::Robot::AutonomousType::PROGRAMMED;
    }

    INFO("back selected");
    return umbc::Robot::AutonomousType::NONE;
}


std::string umbc::Menu::menu_autonomous_recording(umbc::Robot::MatchType category) {

    // resolve extension and partner suffix once before filtering the directory
    std::string recording_name;
    std::string file_extension = std::string(umbc::Robot::autonomous_file_extension);
    std::string partner_suffix = std::string(umbc::Robot::autonomous_partner_suffix);

    if (this->sd_not_installed == pros::usd::is_installed()) {
        ERROR("cannot list autonomous recordings; no SD Card detected");
        umbc::UI::show_status("No SD Card Detected", "Insert an SD card and restart",
            umbc::UI::Tone::WARNING);
        pros::Task::delay(umbc::UI::message_display_delay_ms);
        return recording_name;
    }

    FileExplorer file_explorer = FileExplorer(
        umbc::Robot::get_autonomous_list_directory(category));
    std::vector<std::string> recordings;
    for (const std::string& file : file_explorer.get_files()) {

        // only primary controller recordings belong in the selection list
        if (file.size() <= file_extension.size()
            || this->string_compare_equal != file.compare(
                file.size() - file_extension.size(),
                file_extension.size(), file_extension)) {
            continue;
        }

        std::string name = file.substr(0, file.size() - file_extension.size());
        if (name.size() >= partner_suffix.size()
            && this->string_compare_equal == name.compare(
                name.size() - partner_suffix.size(),
                partner_suffix.size(), partner_suffix)) {
            continue;
        }

        recordings.push_back(name);
    }

    if (recordings.empty()) {
        WARN("no autonomous recordings found at "
            + umbc::Robot::get_autonomous_directory(category));
        umbc::UI::show_status("No Recordings Found",
            umbc::Robot::get_autonomous_directory(category),
            umbc::UI::Tone::WARNING);
        pros::Task::delay(umbc::UI::message_display_delay_ms);
        return recording_name;
    }

    // initialize the radio list with the recording currently stored in configuration
    std::size_t selected = this->selection_first;
    std::string current_recording = this->robot->get_autonomous_name(category);
    for (std::size_t i = this->selection_first; recordings.size() > i; ++i) {
        if (current_recording == recordings[i]) {
            selected = i;
            break;
        }
    }

    std::size_t selection = umbc::UI::choose_list("Select Recording",
        "Choose a recording and select Continue", recordings, selected);
    if (recordings.size() == selection) {
        INFO("back selected");
        return recording_name;
    }

    recording_name = recordings[selection];
    INFO(recording_name + " selected for recording");
    return recording_name;
}


umbc::Robot::MatchType umbc::Menu::menu_match_time_category() {

    std::vector<umbc::UI::Action> actions = {
        {"Competition", "Tournament match time"},
        {"Skills", "Skills match time"}
    };
    std::size_t selection = umbc::UI::choose_radio("Select Match Time",
        "Choose the match category", actions);

    if (this->selection_first == selection) {
        INFO("competition selected for match time category");
        return umbc::Robot::MatchType::TOURNAMENT;
    }
    if (this->selection_second == selection) {
        INFO("skills selected for match time category");
        return umbc::Robot::MatchType::SKILLS;
    }

    INFO("back selected");
    return umbc::Robot::MatchType::NONE;
}


bool umbc::Menu::menu_match_time(umbc::Robot::MatchType category,
    std::uint32_t& match_time_s) {

    match_time_s = this->robot->get_match_time(category);
    bool saved = umbc::UI::adjust("Match Time",
        "Adjust the autonomous duration", match_time_s,
        umbc::Robot::match_time_min_s, umbc::Robot::match_time_max_s,
        umbc::Robot::match_time_increment_s, "seconds");
    if (true == saved) {
        INFO("save selected for match time of " << match_time_s << " seconds");
    }
    else {
        INFO("back selected; match time was not changed");
    }
    return saved;
}


bool umbc::Menu::menu_theme() {

    std::vector<umbc::UI::Action> actions = {
        {"Retriever", "UMBC black and gold"},
        {"Ocean", "Dark blue and cyan"},
        {"High Contrast", "Black, white and yellow"}
    };
    std::size_t selection = umbc::UI::choose_radio("Appearance",
        "Select a touchscreen theme", actions);

    switch (selection) {

        case umbc::Menu::selection_first: {
            umbc::UI::set_theme(umbc::UI::Theme::RETRIEVER);
            INFO("retriever UI theme selected");
            return true;
        }

        case umbc::Menu::selection_second: {
            umbc::UI::set_theme(umbc::UI::Theme::OCEAN);
            INFO("ocean UI theme selected");
            return true;
        }

        case umbc::Menu::selection_third: {
            umbc::UI::set_theme(umbc::UI::Theme::HIGH_CONTRAST);
            INFO("high contrast UI theme selected");
            return true;
        }

        default: {
            INFO("back selected");
            return false;
        }
    }
}


umbc::Menu::Menu(umbc::Robot* robot) {
    this->robot = robot;
}


void umbc::Menu::robot_menu() {

    umbc::Menu::SubMenu current_sub_menu = umbc::Menu::SubMenu::MATCH;
    umbc::Robot::MatchType autonomous_category = umbc::Robot::MatchType::NONE;
    umbc::Robot::MatchType match_time_category = umbc::Robot::MatchType::NONE;

    if (false == this->robot->stop_outputs()) {
        ERROR("cannot display robot menu; could not stop all motors");
        umbc::UI::show_status("Motor Stop Failed", "Do not approach the robot",
            umbc::UI::Tone::ERROR);
        return;
    }

    while (umbc::Menu::SubMenu::NONE != current_sub_menu) {

        switch (current_sub_menu) {

            case umbc::Menu::SubMenu::MATCH: {
                umbc::Robot::MatchType match_type = this->menu_match();
                this->robot->set_match_type(match_type);
                current_sub_menu = (umbc::Robot::MatchType::NONE == match_type)
                    ? umbc::Menu::SubMenu::UTILITIES : umbc::Menu::SubMenu::MODE;
                break;
            }

            case umbc::Menu::SubMenu::ALLIANCE: {
                umbc::Robot::AllianceColor alliance_color = this->menu_alliance();
                this->robot->set_alliance_color(alliance_color);
                current_sub_menu = (umbc::Robot::AllianceColor::NONE == alliance_color)
                    ? umbc::Menu::SubMenu::MODE : umbc::Menu::SubMenu::NONE;
                break;
            }

            case umbc::Menu::SubMenu::MODE: {
                umbc::Robot::Mode mode = this->menu_mode();
                this->robot->set_mode(mode);

                if (umbc::Robot::Mode::NONE == mode) {
                    current_sub_menu = umbc::Menu::SubMenu::MATCH;
                }
                else if (umbc::Robot::MatchType::TOURNAMENT == this->robot->get_match_type()) {
                    current_sub_menu = umbc::Menu::SubMenu::ALLIANCE;
                }
                else {
                    this->robot->set_alliance_color(umbc::Robot::AllianceColor::NONE);
                    current_sub_menu = umbc::Menu::SubMenu::NONE;
                }
                break;
            }

            case umbc::Menu::SubMenu::UTILITIES: {
                umbc::Menu::Utility utility = this->menu_utilities();
                if (umbc::Menu::Utility::SELECT_AUTONOMOUS == utility) {
                    current_sub_menu = umbc::Menu::SubMenu::AUTONOMOUS_CATEGORY;
                }
                else if (umbc::Menu::Utility::SET_MATCH_TIME == utility) {
                    current_sub_menu = umbc::Menu::SubMenu::MATCH_TIME_CATEGORY;
                }
                else {
                    current_sub_menu = umbc::Menu::SubMenu::MATCH;
                }
                break;
            }

            case umbc::Menu::SubMenu::AUTONOMOUS_CATEGORY: {
                autonomous_category = this->menu_autonomous_category();
                current_sub_menu = (umbc::Robot::MatchType::NONE == autonomous_category)
                    ? umbc::Menu::SubMenu::UTILITIES
                    : umbc::Menu::SubMenu::AUTONOMOUS_TYPE;
                break;
            }

            case umbc::Menu::SubMenu::AUTONOMOUS_TYPE: {
                umbc::Robot::AutonomousType autonomous_type =
                    this->menu_autonomous_type(autonomous_category);

                if (umbc::Robot::AutonomousType::NONE == autonomous_type) {
                    current_sub_menu = umbc::Menu::SubMenu::AUTONOMOUS_CATEGORY;
                }
                else if (umbc::Robot::AutonomousType::RECORDED == autonomous_type) {
                    current_sub_menu = umbc::Menu::SubMenu::AUTONOMOUS_RECORDING;
                }
                else {
                    bool selection_saved = this->robot->set_autonomous(autonomous_category,
                        umbc::Robot::AutonomousType::PROGRAMMED, std::string());
                    umbc::UI::show_status(
                        selection_saved ? "Selection Saved" : "Selection Save Failed",
                        std::string(), selection_saved
                            ? umbc::UI::Tone::SUCCESS : umbc::UI::Tone::ERROR);
                    pros::Task::delay(umbc::UI::message_display_delay_ms);
                    current_sub_menu = umbc::Menu::SubMenu::UTILITIES;
                }
                break;
            }

            case umbc::Menu::SubMenu::AUTONOMOUS_RECORDING: {
                std::string recording_name =
                    this->menu_autonomous_recording(autonomous_category);

                if (recording_name.empty()) {
                    current_sub_menu = umbc::Menu::SubMenu::AUTONOMOUS_TYPE;
                    break;
                }

                bool selection_saved = this->robot->set_autonomous(autonomous_category,
                    umbc::Robot::AutonomousType::RECORDED, recording_name);
                umbc::UI::show_status(
                    selection_saved ? "Selection Saved" : "Selection Save Failed",
                    recording_name, selection_saved
                        ? umbc::UI::Tone::SUCCESS : umbc::UI::Tone::ERROR);
                pros::Task::delay(umbc::UI::message_display_delay_ms);
                current_sub_menu = umbc::Menu::SubMenu::UTILITIES;
                break;
            }

            case umbc::Menu::SubMenu::MATCH_TIME_CATEGORY: {
                match_time_category = this->menu_match_time_category();
                current_sub_menu = (umbc::Robot::MatchType::NONE == match_time_category)
                    ? umbc::Menu::SubMenu::UTILITIES : umbc::Menu::SubMenu::MATCH_TIME;
                break;
            }

            case umbc::Menu::SubMenu::MATCH_TIME: {

                // Back leaves the saved match time unchanged
                std::uint32_t match_time_s = umbc::Robot::match_time_min_s;
                if (true == this->menu_match_time(match_time_category, match_time_s)) {
                    this->robot->set_match_time(match_time_category, match_time_s);
                    umbc::UI::show_status("Match Time Saved",
                        std::to_string(match_time_s) + " seconds",
                        umbc::UI::Tone::SUCCESS);
                    pros::Task::delay(umbc::UI::message_display_delay_ms);
                }
                current_sub_menu = umbc::Menu::SubMenu::UTILITIES;
                break;
            }

            default: {
                ERROR("invalid sub-menu");
                current_sub_menu = umbc::Menu::SubMenu::NONE;
                break;
            }
        }
    }

    umbc::UI::show_status("Selection Complete", "Robot configuration is ready",
        umbc::UI::Tone::SUCCESS);
    pros::Task::delay(umbc::UI::message_display_delay_ms);
    umbc::UI::show_status("Robot Disabled", "Waiting for competition control",
        umbc::UI::Tone::DISABLED);
    INFO("menu selections completed");
}
