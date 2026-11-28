/**
 * @file main.cpp
 *
 * Contains the main functions for the robot for the Vex Robotics
 * Competition.
 */

// standard libraries
#include <iostream>
#include <cstdlib>

// local header files
#include "main.h"
#include "api.h"
#include "umbc.h"

// namespaces used
using namespace pros;
using namespace umbc;
using namespace std;

// whether the partner controller should be used during autonomous recording and playback
static constexpr bool is_partner_controller = false;

// global robot object
umbc::Robot robot = Robot();


/**
 * @brief Runs initialization code. This occurs as soon as the program is started
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {

	INFO("initializing robot...");

	// initialize the custom touchscreen UI
	umbc::UI::set_theme(umbc::UI::Theme::RETRIEVER);
	umbc::UI::show_status("Initializing Robot", "Loading configuration...");

	// load autonomous selections from the configuration file
	robot.load_autonomous_selections();

	// load match times from the configuration file
	robot.load_match_times();

	// warn about autonomous directories missing on the SD card
	robot.check_autonomous_directories();

	// perform user program initialization
	robot.initialize();

	INFO("robot initialized");
}


/**
 * @brief Runs while the robot is in the disabled state
 * 
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {

	INFO("disabling robot...");

	// display disabled status on the touchscreen
	umbc::UI::show_status("Robot Disabled", "Waiting for competition control",
		umbc::UI::Tone::DISABLED);

	// stop motors without changing solenoid outputs
	if (false == robot.stop_outputs()) {
		ERROR("could not stop all motors while disabling robot");
		umbc::UI::show_status("Motor Stop Failed", "Do not approach the robot",
			umbc::UI::Tone::ERROR);
	}

	INFO("robot disabled");
}


/**
 * @brief Runs after the robot is enabled, and autonomous is selected
 * 
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
	
	INFO("performing competition initialization...");

	// display robot menu for selecting match type, mode and alliance color
	Menu menu = Menu(&robot);
	menu.robot_menu();

	INFO("competition initialization completed");
}


/**
 * @brief Runs the user autonomous code
 * 
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {

	INFO("performing autonomous routine...");

	// perform selected autonomous routine
	umbc::UI::show_status("Autonomous Active", "Running selected autonomous routine",
		umbc::UI::Tone::ACTIVE);
	robot.autonomous(is_partner_controller);
	
	INFO("autonomous routine completed");
}


/**
 * @brief Runs the operator control code
 * 
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {

	// stop motors before displaying any training messages
	if (false == robot.stop_outputs()) {
		ERROR("cannot start opcontrol; could not stop all motors");
		umbc::UI::show_status("Motor Stop Failed", "Do not approach the robot",
			umbc::UI::Tone::ERROR);
		std::exit(EXIT_FAILURE);
	}

	// main opcontrol loop
	while (true) {

		// set robot controllers to physical controllers
		INFO("setting robot controllers to physical controllers...");
		robot.set_controllers_to_physical();
		INFO("robot controllers set to physical controllers");

		// autonomous training mode
		if (umbc::Robot::Mode::TRAIN_AUTONOMOUS == robot.get_mode()) {

			INFO("autonomous training starting...");
			
			// check that an SD card is installed
			if (0 == pros::usd::is_installed()) {
				ERROR("autonomous training failed; no SD Card detected");
				umbc::UI::show_status("No SD Card Detected",
					"Power off the V5 Brain and insert an SD card",
					umbc::UI::Tone::WARNING);
				return;
			}

			// check that the autonomous directory for the match type exists
			if (false == umbc::Robot::has_autonomous_directory(robot.get_match_type())) {
				std::string directory = umbc::Robot::get_autonomous_list_directory(robot.get_match_type());
				ERROR("autonomous training failed; " + directory + " is missing on the SD card");
				umbc::UI::show_status("Missing Autonomous Folder",
					"Create " + directory + " on the SD card",
					umbc::UI::Tone::WARNING);
				return;
			}

			// train autonomous routine
			umbc::UI::show_status("Autonomous Training Active",
				"Drive the robot to begin recording", umbc::UI::Tone::ACTIVE);
			bool training_completed = robot.train_autonomous(is_partner_controller);
			INFO("autonomous training ended; exiting program");
			pros::Task::delay(umbc::UI::message_display_delay_ms);

			// PROS requests exit to the V5 Brain's program screen
			std::exit(training_completed ? EXIT_SUCCESS : EXIT_FAILURE);
		}
		
		// normal opcontrol mode
		else {
			umbc::UI::show_status("Opcontrol Active", "Physical controllers are connected",
				umbc::UI::Tone::ACTIVE);
			INFO("opcontrol active");
			robot.opcontrol();
		}
	}
}
