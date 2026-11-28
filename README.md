# UMBC VEX Template

A VEX V5 robot project template with reusable robot support in the `umbc` C++ namespace. The template provides a `Robot` framework and supporting classes for controller input, touchscreen menus, configuration, file navigation, and recorded autonomous routines.

## Getting started

1. Open the project in a PROS-enabled VS Code environment with the V5 toolchain installed.
2. Implement your robot-specific initialization, driver control, and autonomous routines in the files under `src/`.
3. Build and upload from the project root:

   ```sh
   pros make
   pros upload --slot 1
   ```

The template targets a VEX V5 Brain. Robot hardware configuration and behavior are intentionally left to the team.

## Project layout

```text
include/
  umbc.h                 Umbrella header for the UMBC framework
  umbc/                  UMBC class declarations
src/
  main.cpp               Robot lifecycle and mode selection entry points
  initialize.cpp         User initialization
  opcontrol.cpp          User driver-control loop
  autonomous.cpp         User competition and skills routines
  branding.cpp           User team name, number, logo, and default theme
  umbc/                  UMBC class implementations
```

Include `umbc.h` to use the framework. Add team-specific code to the user implementation files rather than editing the bundled framework unless you intend to change its behavior.

## Implement your robot

The main customization points are methods on `umbc::Robot`:

- `initialize()` in `src/initialize.cpp` — initialize motors, sensors, and other robot hardware.
- `opcontrol()` in `src/opcontrol.cpp` — implement the driver-control loop. The template exposes `controller_master` and `controller_partner` as `umbc::Controller*` pointers, so the same control code can read physical or virtual controller input.
- `autonomous_competition()` and `autonomous_skills()` in `src/autonomous.cpp` — implement the programmed routines for each match type.
- `configure_ui()` in `src/branding.cpp` — set the team name, VEX team number, whether the bundled logo is shown, and the default UI theme.

`src/main.cpp` contains the V5 lifecycle entry points and invokes the `Robot` framework. Set `is_partner_controller` there to `true` when training or replaying routines that use a partner controller; it defaults to `false`.

## Team branding

Edit `src/branding.cpp` before distributing the template to a team. Configure the team name and VEX team number with separate setters, then select `umbc::UI::Competition::V5RC` or `umbc::UI::Competition::VEX_U`. Set `set_logo_visibility(false)` for organizations that do not use the bundled Retriever Robotics logo. Create the UI theme with the six color setters, using named values from `pros::Color`.

The UMBC implementation is:

```cpp
umbc::UI::set_team_name("RETRIEVER ROBOTICS");
umbc::UI::set_team_number("UMBC");
umbc::UI::set_competition(umbc::UI::Competition::VEX_U);
umbc::UI::set_logo_visibility(true);
umbc::UI::set_background_color(pros::Color::black);
umbc::UI::set_surface_color(pros::Color::dim_gray);
umbc::UI::set_text_color(pros::Color::white_smoke);
umbc::UI::set_text_secondary_color(pros::Color::dark_gray);
umbc::UI::set_accent_color(pros::Color::gold);
umbc::UI::set_accent_text_color(pros::Color::black);
```

The framework uses generic fallback identity text and dark colors until branding is configured. Each team defines one palette at startup; there is no runtime preset-theme menu.

### Generate a team logo

The V5 UI expects an embedded 56×56 XRGB logo. From the project root, install the logo generator dependency and provide a PNG or another Pillow-supported image:

```sh
python -m pip install -r software/generate_ui_logo/requirements.txt
python software/generate_ui_logo/generate_ui_logo.py path/to/logo.png
```

The command automatically updates `src/umbc/ui_logo.cpp`. Use `--background #RRGGBB` to match `set_background_color()` so the logo has no visible background tile. The generator removes matching connected edge-background pixels, preserves transparent areas, and fits the logo content within the required canvas. Use `--keep-background` when the source background should be retained, or `--background-tolerance VALUE` to adjust edge-background removal.

## UMBC framework

| Class | Purpose |
| --- | --- |
| `umbc::Robot` | Tracks match type, alliance, and robot mode; coordinates driver control, programmed or recorded autonomous routines, and persistent selections. |
| `umbc::Controller` | Common interface used by physical (`PController`) and virtual (`VController`) controllers. |
| `umbc::ControllerRecorder` and `umbc::ControllerInput` | Capture controller states at a configured polling interval and save them for later playback. |
| `umbc::VController` | Replays controller input from a recording through the same interface used for a physical controller. |
| `umbc::Menu` and `umbc::UI` | Provide touch-based selection menus, status views, theming, and the custom V5 Brain interface. |
| `umbc::Json` | Parses and writes JSON while preserving unrelated values in the document. |
| `umbc::FileExplorer` | Lists files and navigates directories on the robot's SD card. |

Individual declarations are in `include/umbc/`; `include/umbc.h` includes the framework headers.

## Using the touchscreen menu

The menu appears on the Brain's touchscreen during competition initialization. Navigation screens use tappable cards that show the configured accent while pressed. Setting screens use circular radio selections with **Continue** and **Back** actions. Recording names appear in a scrollable radio list, and match time uses left/right arrow buttons for precise adjustments. `src/branding.cpp` defines the UI color palette once at startup.

The initial flow is:

1. From **Robot Setup**, choose **Competition**, **Skills**, or **Utilities**.
2. For a match, select **Competition** or **Train Autonomous** mode.
3. For tournament matches, select **Red** or **Blue** alliance. Skills matches skip alliance selection.

When the robot is in Competition mode, the selected autonomous routine is used when the autonomous period runs. The menu selection flow ends after the required match, mode, and (for tournament) alliance choices are made.

Status screens use a theme-independent indicator: red while disabled or reporting an error, and green while active or after a successful save. After configuration completes, the UI returns to **Robot Disabled / Waiting for competition control**.

### Utilities

Choose **Utilities** from the Robot Setup screen to configure autonomous selection or match time.

- **Select Autonomous:** Choose the Competition or Skills category, then choose **Recorded** or **Programmed** with the radio selection. Programmed selections call the corresponding `autonomous_competition()` or `autonomous_skills()` implementation. For a recorded selection, scroll the radio list, tap a recording, then select **Continue**. **Back** returns to autonomous type selection. The menu only lists `.auto` recordings and hides partner-controller files.
- **Match Time:** Choose Competition or Skills, then use the left and right arrow buttons to adjust by five seconds. Tap **Save** to keep it or **Back** to discard changes. Values are bounded from 0 to 3600 seconds.

The currently saved recording is selected when its list opens. Confirmation dialogs place the cancel action on the left and the accented save/confirm action on the right.

Autonomous selections and both match times are stored in `/usd/config.json` on the Brain's SD card and loaded at startup. Saving a setting updates the relevant values while preserving unrelated JSON settings already in the file.

### Training an autonomous routine

To record a routine, choose the desired match type and **Train Autonomous** mode in the initial menu. When operator control starts, the framework records the physical controller input for the configured match duration and saves it to that match type's autonomous directory. Training requires an SD card and the category directory described below. The default configuration records the master controller; set `is_partner_controller` to `true` in `src/main.cpp` if the routine should also record partner-controller input. The program exits after training finishes.

## Recorded autonomous routines

Recorded routines are stored on the Brain's SD card under:

```text
/usd/autonomous/competition/
/usd/autonomous/skills/
```

Create these directories on the SD card before using recording or playback; the robot does not create them. The menu lists available recordings for the selected category. The `Robot` framework also provides a training flow that records controller input and plays it back through virtual controllers.

Recording files use the `.auto` extension. When partner-controller recording is enabled, the partner input is saved as a separate recording with a `-partner` suffix.

## Where to look next

- Start with `include/umbc/robot.hpp` for the robot's modes, selections, and public operations.
- See `src/main.cpp` for how the framework is connected to the V5 program lifecycle.
- See `src/umbc/menu.cpp` for the touchscreen menu flow and `src/umbc/robot.cpp` for autonomous selection, training, and match-time behavior.
- See `src/umbc/ui.cpp` for screen layout, touch handling, status views, and color themes.
- See the corresponding files in `src/umbc/` for the implementation of each framework class.
