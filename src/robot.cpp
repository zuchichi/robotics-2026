#include "robot.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <memory>

// ============================================================
// 9065C ROBOT CONFIGURATION
// ============================================================

pros::Controller Controller1(pros::E_CONTROLLER_MASTER);

// DRIVE MOTORS
pros::Motor leftTop(-2, pros::MotorGearset::blue,
                    pros::MotorUnits::degrees);
pros::Motor leftBottom(1, pros::MotorGearset::blue,
                       pros::MotorUnits::degrees);
pros::Motor backLeft(-15, pros::MotorGearset::blue,
                     pros::MotorUnits::degrees);

pros::Motor rightTop(10, pros::MotorGearset::blue,
                     pros::MotorUnits::degrees);
pros::Motor rightBottom(-8, pros::MotorGearset::blue,
                        pros::MotorUnits::degrees);
pros::Motor backRight(16, pros::MotorGearset::blue,
                      pros::MotorUnits::degrees);

pros::MotorGroup left_side_motors(
    {-2, 1, -15}, pros::MotorGearset::blue
);
pros::MotorGroup right_side_motors(
    {10, -8, 16}, pros::MotorGearset::blue
);

// MECHANISMS
pros::Motor leftLift(-14, pros::MotorGearset::green,
                     pros::MotorUnits::degrees);
pros::Motor rightLift(20, pros::MotorGearset::green,
                      pros::MotorUnits::degrees);
pros::Motor motor2bar(5, pros::MotorGearset::green,
                      pros::MotorUnits::degrees);

// PNEUMATICS
pros::adi::DigitalOut claw('G', false);
pros::adi::DigitalOut intakePiston('H', false);

// SENSORS
pros::Imu imu(12);
pros::Rotation verticalLeft(3);
pros::Rotation verticalRight(9);
pros::Rotation horizontal_sensor(19);

// LEMLIB TRACKING WHEELS
lemlib::TrackingWheel vertical_left(
    &verticalLeft, lemlib::Omniwheel::NEW_2, -2.0
);
lemlib::TrackingWheel vertical_right(
    &verticalRight, lemlib::Omniwheel::NEW_2, 2.0
);
lemlib::TrackingWheel horizontal(
    &horizontal_sensor, lemlib::Omniwheel::NEW_2, -3.0
);

lemlib::Drivetrain drivetrain(
    &left_side_motors,
    &right_side_motors,
    11.5,
    lemlib::Omniwheel::NEW_325,
    450,
    2
);

lemlib::ControllerSettings linear_controller(
    6, 0.50, 15, 1.0,
    0.5, 100, 1.5, 300, 0
);

lemlib::ControllerSettings angular_controller(
    3.25, 0.0001, 18.0, 1.0,
    1.5, 50, 3, 300, 0
);

lemlib::OdomSensors sensors(
    &vertical_left,
    &vertical_right,
    &horizontal,
    nullptr,
    &imu
);

lemlib::Chassis chassis(
    drivetrain,
    linear_controller,
    angular_controller,
    sensors
);

// ============================================================
// HELPERS
// ============================================================

double clampValue(double value,
                  double minimum,
                  double maximum) {
    return std::max(minimum, std::min(maximum, value));
}

double controllerAxisPercent(
    pros::controller_analog_e_t axis
) {
    return Controller1.get_analog(axis) * 100.0 / 127.0;
}

void spinMotorSigned(pros::Motor& motor, double power) {
    power = clampValue(power, -100, 100);
    motor.move_voltage(
        static_cast<int>(std::round(power * 120.0))
    );
}

void stopMotor(pros::Motor& motor, StopMode mode) {
    if (mode == hold) {
        motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    } else if (mode == brake) {
        motor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    } else {
        motor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    }

    motor.move_voltage(0);
}

void spinLift(double power) {
    spinMotorSigned(leftLift, power);
    spinMotorSigned(rightLift, power);
}

void stopLift(StopMode mode) {
    stopMotor(leftLift, mode);
    stopMotor(rightLift, mode);
}

void setDrive(double leftPower, double rightPower) {
    leftPower = clampValue(leftPower, -100, 100);
    rightPower = clampValue(rightPower, -100, 100);

    spinMotorSigned(leftTop, leftPower);
    spinMotorSigned(leftBottom, leftPower);
    spinMotorSigned(backLeft, leftPower);

    spinMotorSigned(rightTop, rightPower);
    spinMotorSigned(rightBottom, rightPower);
    spinMotorSigned(backRight, rightPower);
}

void holdBarHere() {
    motor2bar.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    motor2bar.move_absolute(motor2bar.get_position(), 100);
}

// ============================================================
// INDEPENDENT AUTONOMOUS SAFETY TIMER
// ============================================================

std::atomic<bool> autonWatchActive{false};
std::atomic<bool> autonWatchExpired{false};
std::atomic<uint32_t> autonWatchStart{0};
std::atomic<uint32_t> autonWatchLimit{14800};

void stopAutonMotors() {
    chassis.cancelAllMotions();
    left_side_motors.move_voltage(0);
    right_side_motors.move_voltage(0);
    stopLift(hold);
    stopMotor(motor2bar, hold);
}

void autonWatchdog(void*) {
    while (true) {
        if (autonWatchActive.load()) {
            if ((uint32_t)(pros::millis() -
                autonWatchStart.load()) >=
                autonWatchLimit.load()) {
                autonWatchExpired.store(true);
            }

            if (autonWatchExpired.load()) {
                stopAutonMotors();
            }
        }

        pros::delay(10);
    }
}

void beginAutonWatch(int selected) {
    autonWatchActive.store(false);
    autonWatchExpired.store(false);

    // Skills = 59.8 seconds
    // Other autonomous routines = 14.8 seconds
    autonWatchLimit.store(
        selected == 4 ? 59800 : 14800
    );

    autonWatchStart.store(pros::millis());
    autonWatchActive.store(true);
}

void endAutonWatch() {
    autonWatchActive.store(false);
    stopAutonMotors();
    autonWatchExpired.store(false);
}