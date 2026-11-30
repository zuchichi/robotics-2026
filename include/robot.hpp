#pragma once

#include "main.h"
#include "lemlib/api.hpp"

#include <atomic>
#include <cstdint>

extern pros::Controller Controller1;

extern pros::Motor leftTop;
extern pros::Motor leftBottom;
extern pros::Motor backLeft;
extern pros::Motor rightTop;
extern pros::Motor rightBottom;
extern pros::Motor backRight;
extern pros::MotorGroup left_side_motors;
extern pros::MotorGroup right_side_motors;

extern pros::Motor leftLift;
extern pros::Motor rightLift;
extern pros::Motor motor2bar;
extern pros::adi::DigitalOut claw;
extern pros::adi::DigitalOut intakePiston;
extern pros::Imu imu;
extern pros::Rotation verticalLeft;
extern pros::Rotation verticalRight;
extern pros::Rotation horizontal_sensor;

extern lemlib::Chassis chassis;

enum class StopMode {
    Coast,
    Brake,
    Hold
};

constexpr StopMode coast = StopMode::Coast;
constexpr StopMode brake = StopMode::Brake;
constexpr StopMode hold = StopMode::Hold;

double clampValue(double value, double minimum, double maximum);
double controllerAxisPercent(pros::controller_analog_e_t axis);
void spinMotorSigned(pros::Motor& motor, double power);
void stopMotor(pros::Motor& motor, StopMode mode);
void spinLift(double power);
void stopLift(StopMode mode);
void setDrive(double leftPower, double rightPower);
void holdBarHere();

extern std::atomic<bool> autonWatchActive;
extern std::atomic<bool> autonWatchExpired;
extern std::atomic<uint32_t> autonWatchStart;
extern std::atomic<uint32_t> autonWatchLimit;

void stopAutonMotors();
void autonWatchdog(void*);
void beginAutonWatch(int selected);
void endAutonWatch();

void runSelectedAuton(int selected, bool toggle);
void autonomous();
void autonTestWorker(void*);

namespace brainui {
extern std::atomic<int> page;
extern std::atomic<int> selectedAuton;
extern std::atomic<int> detailAuton;
extern std::atomic<bool> toggles[4];
extern std::atomic<bool> ready;
extern std::atomic<bool> driverActive;
extern std::atomic<bool> testRequested;
extern std::atomic<bool> testActive;
extern std::atomic<bool> testConfirm;
extern std::atomic<int> testCountdown;
extern std::atomic<bool> testTiming;
extern std::atomic<uint32_t> testStartedAt;
extern std::atomic<uint32_t> lastTestMs[5];
extern std::atomic<bool> hasLastTest[5];

void task(void*);
}
