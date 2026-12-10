#include "robot.hpp"

void runRedLeftAuton(bool autonToggleEnabled) {
    (void)autonToggleEnabled;

    // ============================================================
    // RED LEFT AUTONOMOUS - 9065C
    // ============================================================
    /*
    // Reset odometry to starting position.
    chassis.setPose(0, 0, 0);

    // Hold 2-bar position when stopped.
    motor2bar.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO CLEAR PINS
    // Timeout: 1200 ms
    // ============================================================

    chassis.moveToPoint(
        0, -13.3, 1200,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 2 - TURN TO FIRST PICKUP HEADING
    // Heading: 287 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        287, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // Move 2-bar to pickup position.
    motor2bar.move_absolute(120, 90);
    pros::delay(200);

    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 3 - DRIVE TO FIRST PICKUP
    // Target: (-29, -11)
    // Timeout: 2000 ms
    // ============================================================

    chassis.moveToPoint(
        -32, -11, 2000,
        {.forwards = true,
         .maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 4 - RAISE 2-BAR AND GRAB GAME OBJECT
    // ============================================================

    // Raise 2-bar.
    motor2bar.move_absolute(0, 90);

    // Allow 500 ms for movement.
    pros::delay(500);
    if (autonWatchExpired.load()) return;

    // Hold 2-bar and wait another 350 ms.
    stopMotor(motor2bar, hold);
    pros::delay(350);

    if (autonWatchExpired.load()) return;

    // Close claw to grab game object.
    claw.set_value(true);

    pros::delay(400);
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 5 - DRIVE TOWARD SCORING AREA
    // Target: (5, -13)
    // Timeout: 1500 ms
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        5, -13, 1500,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 60},
        true
    );
    */


    // actual end of red left

    /*Lower 2-bar while driving.
    motor2bar.move_absolute(1, 90);

    pros::delay(100);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 6 - TURN TOWARD SCORING POSITION
    // Heading: 6 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        10, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 7 - DRIVE FORWARD AND SCORE
    // Target: (12, 8)
    // Timeout: 1000 ms
    // ============================================================

    chassis.moveToPoint(
        14, 8, 1000,
        {.forwards = true,
         .maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // Open claw to release game object.
    claw.set_value(false);

    pros::delay(100);
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 8 - REVERSE AWAY FROM SCORING POSITION
    // Target: (9, -20)
    // Timeout: 1000 ms
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        9, -20, 1000,
        {.forwards = false,
         .maxSpeed = 80},
        true
    );

    // Wait 500 ms before raising 2-bar.
    pros::delay(500);
    if (autonWatchExpired.load()) return;

    // Raise 2-bar while robot finishes reversing.
    motor2bar.move_absolute(700, 72);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 9 - TURN TOWARD MIDFIELD
    // Heading: 55 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        55, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 10 - DRIVE BACKWARD TO MIDFIELD
    // Target: (-42, -42)
    // Timeout: 5000 ms
    // Early exit: 5 inches
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        -45, -45, 5000,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 50,
         .earlyExitRange = 5},
        true
    );

    // Raise both lift motors while driving.
    leftLift.move_absolute(490, 90);
    rightLift.move_absolute(490, 90);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 11 - TURN TO FINAL PICKUP HEADING
    // Heading: 105 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        120, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 12 - RESET ODOMETRY AND DRIVE TO FINAL PICKUP
    // Target: (0, -50)
    // Timeout: 2500 ms
    // ============================================================

    chassis.setPose(0, 0, 0);

    chassis.moveToPoint(
        0, -50, 2500,
        {.forwards = false,
         .maxSpeed = 70,
         .minSpeed = 60}
    );

    chassis.waitUntilDone();
    claw.set_value(true);
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 13 - CLOSE CLAW
    // ============================================================


    // ============================================================
    // END OF RED LEFT AUTONOMOUS
    // ============================================================
    */

    // thingy


    // Add Blue Left autonomous here.
        // ============================================================
    // SKILLS AUTONOMOUS - TIMED MOTOR CONTROL
    // ============================================================

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO FIRST PICKUP
    // Power: 50%
    // Time: 300 ms
    // ============================================================
    
    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

    pros::delay(300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Close claw.
    claw.set_value(true);
    pros::delay(800);

    // ============================================================
    // STEP 2 - DRIVE FORWARD TO SCORE
    // Power: 50%
    // Time: 600 ms
    // ============================================================

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(600);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Open claw.
    claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

        pros::delay(100);


        motor2bar.move_absolute(700, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR
    // ============================================================

    leftLift.move_absolute(525, 95);
    rightLift.move_absolute(525, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40%
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(280);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO SECOND PICKUP
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, -30);
    spinMotorSigned(leftBottom, -30);
    spinMotorSigned(backLeft, -30);

    spinMotorSigned(rightTop, -30);
    spinMotorSigned(rightBottom, -30);
    spinMotorSigned(backRight, -30);

    pros::delay(3500);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    pros::delay(1000);

    // Close claw to grab game object.
    claw.set_value(true);
    pros::delay(500);

    // ============================================================
    // STEP 7 - LOWER 2-BAR AND LIFT
    // ============================================================

    motor2bar.move_absolute(0, 72);
    pros::delay(1500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);
    (void)autonToggleEnabled;
    
}


// ============================================================
// RED RIGHT AUTONOMOUS
// ============================================================



void runRedRightAuton(bool autonToggleEnabled) {
    (void)autonToggleEnabled;

    // ============================================================
    // RED RIGHT AUTONOMOUS - 9065C
    // ============================================================

    // Reset odometry to starting position.
    chassis.setPose(0, 0, 0);

    chassis.moveToPoint(
        0, 15, 10000,
        {.forwards = true,
         .maxSpeed = 80,
         .minSpeed = 10}
    );

    chassis.waitUntilDone();


    /*

    // Hold 2-bar position when stopped.
    motor2bar.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO CLEAR PINS
    // Timeout: 1200 ms
    // ============================================================

    


    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 2 - TURN TO FIRST PICKUP HEADING
    // Mirrored heading: 73 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        73, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // Move 2-bar to pickup position.
    motor2bar.move_absolute(120, 90);
    pros::delay(200);

    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 3 - DRIVE TO FIRST PICKUP
    // Mirrored target: (29, -11)
    // Timeout: 2000 ms
    // ============================================================

    chassis.moveToPoint(
        29, -11, 2000,
        {.forwards = true,
         .maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 4 - RAISE 2-BAR AND GRAB GAME OBJECT
    // ============================================================

    // Raise 2-bar.
    motor2bar.move_absolute(0, 90);

    // Allow 500 ms for movement.
    pros::delay(500);
    if (autonWatchExpired.load()) return;

    // Hold 2-bar and wait another 350 ms.
    stopMotor(motor2bar, hold);
    pros::delay(350);

    if (autonWatchExpired.load()) return;

    // Close claw to grab game object.
    claw.set_value(true);

    pros::delay(400);
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 5 - DRIVE TOWARD SCORING AREA
    // Mirrored target: (-5, -13)
    // Timeout: 1500 ms
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        -5, -13, 1500,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 60},
        true
    );

    // Lower 2-bar while driving.
    motor2bar.move_absolute(1, 90);

    pros::delay(100);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 6 - TURN TOWARD SCORING POSITION
    // Mirrored heading: 354 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        354, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 7 - DRIVE FORWARD AND SCORE
    // Mirrored target: (-12, 8)
    // Timeout: 1000 ms
    // ============================================================

    chassis.moveToPoint(
        -12, 8, 1000,
        {.forwards = true,
         .maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // Open claw to release game object.
    claw.set_value(false);

    pros::delay(400);
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 8 - REVERSE AWAY FROM SCORING POSITION
    // Mirrored target: (-9, -20)
    // Timeout: 1000 ms
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        -9, -20, 1000,
        {.forwards = false,
         .maxSpeed = 80},
        true
    );

    // Wait 500 ms before raising 2-bar.
    pros::delay(500);
    if (autonWatchExpired.load()) return;

    // Raise 2-bar while robot finishes reversing.
    motor2bar.move_absolute(700, 72);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 9 - TURN TOWARD MIDFIELD
    // Mirrored heading: 305 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        305, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 10 - DRIVE BACKWARD TO MIDFIELD
    // Mirrored target: (42, -42)
    // Timeout: 5000 ms
    // Early exit: 5 inches
    // Async: true
    // ============================================================

    chassis.moveToPoint(
        42, -42, 5000,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 50,
         .earlyExitRange = 5},
        true
    );

    // Raise both lift motors while driving.
    leftLift.move_absolute(490, 90);
    rightLift.move_absolute(490, 90);

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 11 - TURN TO FINAL PICKUP HEADING
    // Mirrored heading: 255 degrees
    // Timeout: 1000 ms
    // ============================================================

    chassis.turnToHeading(
        255, 1000,
        {.maxSpeed = 60}
    );

    chassis.waitUntilDone();
    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 12 - RESET ODOMETRY AND DRIVE TO FINAL PICKUP
    // Target: (0, -50)
    // Timeout: 2500 ms
    // ============================================================

    chassis.setPose(0, 0, 0);

    chassis.moveToPoint(
        0, -50, 2500,
        {.forwards = false,
         .maxSpeed = 70,
         .minSpeed = 60}
    );

    chassis.waitUntilDone();

    // Close claw at final pickup, matching Red Left.
    claw.set_value(true);

    if (autonWatchExpired.load()) return;

    // ============================================================
    // STEP 13 - FINAL CLAW GRAB COMPLETE
    // ============================================================

    // ============================================================
    // END OF RED RIGHT AUTONOMOUS
    // ============================================================


    */
}


// ============================================================
// BLUE LEFT AUTONOMOUS
// ============================================================

void runBlueLeftAuton(bool autonToggleEnabled) {
    // Add Blue Left autonomous here.
        // ============================================================
    // SKILLS AUTONOMOUS - TIMED MOTOR CONTROL
    // ============================================================
    chassis.setPose(0, 0, 0);

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO FIRST PICKUP
    // Power: 50%
    // Time: 300 ms
    // ============================================================
    chassis.moveToPoint(
        0, 15, 12000,
        {.forwards = false,
         .maxSpeed = 80,
         .minSpeed = 10}
    );
    chassis.waitUntilDone();

    /*
    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

    pros::delay(300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Close claw, pick up the pin.
    claw.set_value(true);
    pros::delay(800);

    // ============================================================
    // STEP 2 - DRIVE FORWARD TO SCORE
    // Power: 50%
    // Time: 600 ms
    // ============================================================

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(600);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Open claw.
    claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -60);
    spinMotorSigned(leftBottom, -60);
    spinMotorSigned(backLeft, -60);

    spinMotorSigned(rightTop, -60);
    spinMotorSigned(rightBottom, -60);
    spinMotorSigned(backRight, -60);

        pros::delay(100);


        motor2bar.move_absolute(670, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR (This controls how high the lift will be to drop pin)
    // ============================================================

    leftLift.move_absolute(495, 95);
    rightLift.move_absolute(495, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40% (Change 50%)
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(285);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO SECOND PICKUP
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, -30);
    spinMotorSigned(leftBottom, -30);
    spinMotorSigned(backLeft, -30);

    spinMotorSigned(rightTop, -30);
    spinMotorSigned(rightBottom, -30);
    spinMotorSigned(backRight, -30);

    pros::delay(3500);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    pros::delay(1500);

    // Close claw to grab game object.
    claw.set_value(true);
    pros::delay(500);

    // ============================================================
    // STEP 7 - LOWER 2-BAR AND LIFT
    // ============================================================

    motor2bar.move_absolute(0, 72);
    pros::delay(500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);
    (void)autonToggleEnabled;
    */
}

void runBlueLeft2MidAuton(bool autonToggleEnabled) {
    // Add Blue Left autonomous here.
    // ============================================================
    // SKILLS AUTONOMOUS - TIMED MOTOR CONTROL
    // ============================================================

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO FIRST PICKUP
    // Power: 50%
    // Time: 300 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

    pros::delay(300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Close claw, pick up the pin.
    claw.set_value(true);
    pros::delay(800);

    // ============================================================
    // STEP 2 - DRIVE FORWARD TO SCORE
    // Power: 50%
    // Time: 600 ms
    // ============================================================

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(600);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Open claw.
    claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -60);
    spinMotorSigned(leftBottom, -60);
    spinMotorSigned(backLeft, -60);

    spinMotorSigned(rightTop, -60);
    spinMotorSigned(rightBottom, -60);
    spinMotorSigned(backRight, -60);

        pros::delay(100);


        motor2bar.move_absolute(685, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR (This controls how high the lift will be to drop pin)
    // ============================================================

    leftLift.move_absolute(505, 95);
    rightLift.move_absolute(505, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40% (Change 50%)
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(285);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO SECOND PICKUP
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    motor2bar.move_absolute(0, 72);
    pros::delay(500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);
    (void)autonToggleEnabled;

}
// ============================================================
// BLUE RIGHT AUTONOMOUS
// ============================================================

void runBlueRightAuton(bool autonToggleEnabled) {
    // Add Blue Right autonomous here.
    (void)autonToggleEnabled;
}

// ============================================================
// SKILLS AUTONOMOUS
// ============================================================


void runSkillsAuton() {

    // ============================================================
    // SKILLS AUTONOMOUS - TIMED MOTOR CONTROL
    // ============================================================

    // ============================================================
    // STEP 1 - DRIVE BACKWARD TO FIRST PICKUP
    // Power: 50%
    // Time: 300 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

    pros::delay(300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Close claw.
    claw.set_value(true);
    pros::delay(800);

    // ============================================================
    // STEP 2 - DRIVE FORWARD TO SCORE
    // Power: 50%
    // Time: 600 ms
    // ============================================================

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(600);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // Open claw.
    claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

        pros::delay(100);


        motor2bar.move_absolute(700, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR
    // ============================================================

    leftLift.move_absolute(525, 95);
    rightLift.move_absolute(525, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40%
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(285);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO RETRIEVE NEXT PIN
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, -30);
    spinMotorSigned(leftBottom, -30);
    spinMotorSigned(backLeft, -30);

    spinMotorSigned(rightTop, -30);
    spinMotorSigned(rightBottom, -30);
    spinMotorSigned(backRight, -30);

    pros::delay(3500);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    pros::delay(1000);

    // Close claw to grab game object.
    claw.set_value(true);
    pros::delay(500);

    // ============================================================
    // STEP 7 - LOWER 2-BAR AND LIFT
    // ============================================================

    motor2bar.move_absolute(0, 72);
    pros::delay(500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);

    // ============================================================
    // STEP 8 - DRIVE FORWARD TOWARD SCORING AREA
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(150);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(1420);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    
    spinMotorSigned(leftTop, -40);
    spinMotorSigned(leftBottom, -40);
    spinMotorSigned(backLeft, -40);

    spinMotorSigned(rightTop, 40);
    spinMotorSigned(rightBottom, 40);
    spinMotorSigned(backRight, 40);

    pros::delay(295);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);
    
    spinMotorSigned(leftTop, 30);
    spinMotorSigned(leftBottom, 30);
    spinMotorSigned(backLeft, 30);

    spinMotorSigned(rightTop, 30);
    spinMotorSigned(rightBottom, 30);
    spinMotorSigned(backRight, 30);

    pros::delay(3300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    //////// PART 2


    // Open claw.
     claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

        pros::delay(100);


        motor2bar.move_absolute(700, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR
    // ============================================================

    leftLift.move_absolute(1000, 95);
    rightLift.move_absolute(1000, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40%
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(282);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    leftLift.move_absolute(1000, 95);
    rightLift.move_absolute(1000, 95);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO SECOND PICKUP
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, -30);
    spinMotorSigned(leftBottom, -30);
    spinMotorSigned(backLeft, -30);

    spinMotorSigned(rightTop, -30);
    spinMotorSigned(rightBottom, -30);
    spinMotorSigned(backRight, -30);

    pros::delay(3500);
    leftLift.move_absolute(1000, 95);
    rightLift.move_absolute(1000, 95);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    pros::delay(1000);

    // Close claw to grab game object.
    claw.set_value(true);
    pros::delay(500);

    // ============================================================
    // STEP 7 - LOWER 2-BAR AND LIFT
    // ============================================================

    motor2bar.move_absolute(0, 72);
    pros::delay(500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);

    // ============================================================
    // STEP 8 - DRIVE FORWARD TOWARD SCORING AREA
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

     spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(150);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    spinMotorSigned(leftTop, 50);
    spinMotorSigned(leftBottom, 50);
    spinMotorSigned(backLeft, 50);

    spinMotorSigned(rightTop, 50);
    spinMotorSigned(rightBottom, 50);
    spinMotorSigned(backRight, 50);

    pros::delay(1380);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    
    spinMotorSigned(leftTop, -40);
    spinMotorSigned(leftBottom, -40);
    spinMotorSigned(backLeft, -40);

    spinMotorSigned(rightTop, 40);
    spinMotorSigned(rightBottom, 40);
    spinMotorSigned(backRight, 40);

    pros::delay(273);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);
    
    spinMotorSigned(leftTop, 30);
    spinMotorSigned(leftBottom, 30);
    spinMotorSigned(backLeft, 30);

    spinMotorSigned(rightTop, 30);
    spinMotorSigned(rightBottom, 30);
    spinMotorSigned(backRight, 30);

    pros::delay(3300);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);


    /////// PART 3??

    claw.set_value(false);
    pros::delay(500);

    // ============================================================
    // STEP 3 - DRIVE BACKWARD TOWARD MIDFIELD
    // Power: 50%
    // Time: 1200 ms
    // ============================================================

    spinMotorSigned(leftTop, -50);
    spinMotorSigned(leftBottom, -50);
    spinMotorSigned(backLeft, -50);

    spinMotorSigned(rightTop, -50);
    spinMotorSigned(rightBottom, -50);
    spinMotorSigned(backRight, -50);

        pros::delay(100);


        motor2bar.move_absolute(700, 72);


    pros::delay(700);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    // ============================================================
    // STEP 4 - RAISE LIFT AND 2-BAR
    // ============================================================

    leftLift.move_absolute(1700, 95);
    rightLift.move_absolute(1700, 95);

    // ============================================================
    // STEP 5 - TURN TOWARD SECOND PICKUP
    // Power: 40%
    // Time: 500 ms
    // ============================================================

    spinMotorSigned(leftTop, 40);
    spinMotorSigned(leftBottom, 40);
    spinMotorSigned(backLeft, 40);

    spinMotorSigned(rightTop, -40);
    spinMotorSigned(rightBottom, -40);
    spinMotorSigned(backRight, -40);

    pros::delay(270);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    leftLift.move_absolute(1700, 95);
    rightLift.move_absolute(1700, 95);

    // ============================================================
    // STEP 6 - DRIVE BACKWARD TO SECOND PICKUP
    // Power: 60%
    // Time: 2000 ms
    // ============================================================

    spinMotorSigned(leftTop, -30);
    spinMotorSigned(leftBottom, -30);
    spinMotorSigned(backLeft, -30);

    spinMotorSigned(rightTop, -30);
    spinMotorSigned(rightBottom, -30);
    spinMotorSigned(backRight, -30);

    pros::delay(3500);
    leftLift.move_absolute(1700, 95);
    rightLift.move_absolute(1700, 95);

    stopMotor(leftTop, brake);
    stopMotor(leftBottom, brake);
    stopMotor(backLeft, brake);

    stopMotor(rightTop, brake);
    stopMotor(rightBottom, brake);
    stopMotor(backRight, brake);

    pros::delay(1000);

    // Close claw to grab game object.
    claw.set_value(true);
    pros::delay(500);

    // ============================================================
    // STEP 7 - LOWER 2-BAR AND LIFT
    // ============================================================

    motor2bar.move_absolute(0, 72);
    pros::delay(500);

    leftLift.move_absolute(0, 95);
    rightLift.move_absolute(0, 95);

    // ============================================================
    // END OF SKILLS AUTONOMOUS
    // ============================================================
}


// ============================================================
// AUTONOMOUS SELECTOR + INDEPENDENT TIME LIMIT
// ============================================================

void runSelectedAuton(int selected, bool toggle) {
    beginAutonWatch(selected);

    switch (selected) {
        case 0:
            runRedLeftAuton(toggle);
            break;

        case 1:
            runRedRightAuton(toggle);
            break;

        case 2:
            runBlueLeftAuton(toggle);
            break;

        case 3:
            runBlueRightAuton(toggle);
            break;

        case 4:
            runSkillsAuton();
            break;

        default:
            break;
    }

    endAutonWatch();
}

void autonomous() {
    brainui::driverActive.store(false);

    int selected = brainui::selectedAuton.load();

    bool toggle =
        selected >= 0 && selected < 4
        ? brainui::toggles[selected].load()
        : false;

    runSelectedAuton(selected, toggle);
}

// ============================================================
// AUTONOMOUS TEST WORKER
// ============================================================


void autonTestWorker(void*) {
    while (true) {
        if (brainui::testRequested.exchange(false)) {
            if (
                !brainui::testActive.load() &&
                brainui::driverActive.load() &&
                !pros::competition::is_connected() &&
                !pros::competition::is_disabled()
            ) {
                brainui::testActive.store(true);

                // Stop previous driver commands.
                stopAutonMotors();

                pros::delay(50);

                // No countdown.
                brainui::testCountdown.store(0);

                // Verify it is still safe to start.
                if (
                    brainui::ready.load() &&
                    brainui::driverActive.load() &&
                    !pros::competition::is_connected() &&
                    !pros::competition::is_disabled()
                ) {
                    int selected =
                        brainui::selectedAuton.load();

                    bool toggle =
                        selected >= 0 && selected < 4
                        ? brainui::toggles[selected].load()
                        : false;

                    brainui::testStartedAt.store(
                        pros::millis()
                    );

                    brainui::testTiming.store(true);

                    // Runs selected autonomous with
                    // the independent safety timer.
                    runSelectedAuton(selected, toggle);

                    uint32_t elapsedMs =
                        pros::millis() -
                        brainui::testStartedAt.load();

                    brainui::lastTestMs[selected].store(
                        elapsedMs
                    );

                    brainui::hasLastTest[selected].store(true);
                    brainui::testTiming.store(false);
                }

                stopAutonMotors();

                brainui::testTiming.store(false);
                brainui::testCountdown.store(0);
                brainui::testActive.store(false);
            }
        }

        pros::delay(20);
    }
}
