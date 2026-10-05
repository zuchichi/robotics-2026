#include "main.h"

// Booleans
bool intake_running = false;
bool outtake_running = false;

bool intake_piston_running = false;
bool claw_piston_running = false;


// Motor groups
// Left motor groups (Bottom: 1)
pros::MotorGroup left_motors({1, -2, -13}, pros::MotorGearset::red);

// Right motor groups
pros::MotorGroup right_motors({-8, 10, 20}, pros::MotorGearset::blue);

// Two bar motor group 
// pros::MotorGroup two_bar_motors({-, +}, pros::MotorGearset::red);

// Intake motor
pros::MotorGroup intake_motor({4}, pros::MotorGearset::red);

// Other motor
// pros::MotorGroup lift_motor({13});

// Vertical Odom sensors
pros::Rotation vertical_odom_pod(3);
pros::Rotation vertical_odom_pod_2(9);
pros::Rotation horizontal_odom_pods(19);


// Pneumatics definitions
pros::adi::DigitalOut intake_piston('A');
pros::adi::DigitalOut claw_piston('B');
pros::adi::DigitalOut toggle_piston('C');


// IMU
pros::Imu imu_sensor({12});


void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}


// ------------ Intakes and outtakes -----------
void intaking() {
	if (!intake_running) {
		intake_motor.move(127);
		intake_running = true;
		outtake_running = false;
	} else {
		intake_motor.move(0);
		intake_running = false;
	}
}

void outtaking() {
	if (!outtake_running) {
		intake_motor.move(-127);
		outtake_running = true;
	} else {
		intake_motor.move(0);
		outtake_running = false;
	}
}

// ------------ Pneumatic functions -------------
void toggle_intake_pistons() {
	intake_piston_running = !intake_piston_running;
	intake_piston.set_value(intake_piston_running);
}

void toggle_claw_pistons() {
	claw_piston_running = !claw_piston_running;
	claw_piston.set_value(claw_piston_running);
}


void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");

	pros::lcd::register_btn1_cb(on_center_button);
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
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
void autonomous() {}


void opcontrol() {
	pros::Controller master(pros::E_CONTROLLER_MASTER);


	while (true) {
		pros::lcd::print(0, "%d %d %d", (pros::lcd::read_buttons() & LCD_BTN_LEFT) >> 2,
		                 (pros::lcd::read_buttons() & LCD_BTN_CENTER) >> 1,
		                 (pros::lcd::read_buttons() & LCD_BTN_RIGHT) >> 0);  // Prints status of the emulated screen LCDs

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
		left_motors.move(dir + turn);                      // Sets left motor voltage
		right_motors.move(dir - turn);
		
		while (true) {
			if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
				intake_motor.move(127);
			} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
				intake_motor.move(-127);
			} else {
				intake_motor.move(0);
			}

		// Toggle intake piston
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
			toggle_intake_pistons();
		}

		// Toggle outtake piston

		// Sets right motor voltage
		pros::delay(20);                               // Run for 20 ms then update
	}
}

