#include "robot.hpp"

void opcontrol() {
    brainui::driverActive.store(true);

    const int DEADBAND = 5;

    // ========================================================
    // TWO-BAR SETTINGS
    // ========================================================

    // Encoder is zeroed at startup.
    // Verify the actual safe mechanical range.
    const double BAR_MIN_POS = 0;
    const double BAR_MAX_POS = 950;
    const double BAR_STOP_BUFFER = 20;

    const double BAR_MAX_RPM = 90;
    const double BAR_ACCEL_RPM = 4.0;
    const double BAR_DECEL_RPM = 5.0;
    const double BAR_SLOW_ZONE = 260;
    const double BAR_STOP_LOOKAHEAD = 0.20;
    const double BAR_MIN_RPM = 5;

    // Faster automatic 2-bar return.
    const double BAR_AUTO_MAX_RPM = 95;
    const double BAR_AUTO_HOME_TOL = 8;

    // Coordination between lift and 2-bar.
    const double BAR_FOLLOW_TAIL = 0.04;
    const double BAR_FOLLOW_KP = 0.12;
    const double BAR_FOLLOW_MAX_LEAD = 0.02;

    double barCommandRPM = 0;
    double filteredBarRPM = 0;

    bool barHolding = false;
    bool barWasManual = false;

    // ========================================================
    // LIFT RESET SETTINGS
    // ========================================================

    const double LIFT_HOME = 0;
    const double LIFT_HOME_TOL = 10;

    // Faster lift return.
    const double LIFT_RESET_MAX = 60;
    const double LIFT_RESET_MIN = 30;

    // Additional lift movement when A is pressed.
    const double RESET_EXTRA_LIFT_DEG = 500;

    // Lift power while raising before reset.
    const double RESET_LIFT_RAISE_POWER = 85;

    // Retract 2-bar this far before lowering lift.
    const double RESET_BAR_LEAD_DEG = 70;

    // Initial 2-bar retraction speed.
    const double RESET_BAR_LEAD_RPM = 75;

    // Unverified software ceiling.
    // Adjust after measuring physical clearance.
    const double RESET_MAX_LIFT_POSITION = 1500;

    const int RESET_TIMEOUT_CYCLES = 600;

    double liftResetSpeed = 0;
    double liftResetStartPos = 0;
    double barResetStartPos = 0;

    double resetLiftTarget = 0;
    double resetBarLeadTarget = 0;

    int liftStableCycles = 0;
    int resetCycles = 0;

    // Reset phases:
    // 0 = Raise lift
    // 1 = Start retracting 2-bar
    // 2 = Lower lift and retract 2-bar together
    int resetPhase = 0;

    bool liftHomeReady = false;
    bool resetActive = false;
    bool lastResetButton = false;

    // ========================================================
    // LEFT DOUBLE-CLICK AUTONOMOUS TEST
    // ========================================================

    const uint32_t LEFT_DOUBLE_CLICK_MS = 350;

    uint32_t lastLeftClickAt = 0;
    bool lastLeftButton = false;

    // ========================================================
    // PNEUMATICS
    // ========================================================

    bool clawClosed = false;
    bool intakeExtended = false;

    bool lastClawButton = false;
    bool lastIntakeButton = false;

    // ========================================================
    // INITIAL TWO-BAR HOLD
    // ========================================================

    motor2bar.set_brake_mode(
        pros::E_MOTOR_BRAKE_HOLD
    );

    motor2bar.move_absolute(
        motor2bar.get_position(),
        100
    );

    barHolding = true;

    // ========================================================
    // MAIN DRIVER LOOP
    // ========================================================

    while (true) {

        // ====================================================
        // PAUSE DRIVER CONTROL DURING AUTONOMOUS TEST
        // ====================================================

        if (brainui::testActive.load()) {
            barCommandRPM = 0;
            filteredBarRPM = 0;
            barHolding = false;
            barWasManual = false;

            resetActive = false;
            resetPhase = 0;
            liftResetSpeed = 0;

            pros::delay(20);
            continue;
        }

        // ====================================================
        // DOUBLE-CLICK LEFT TO RUN SELECTED AUTON
        // ====================================================

        bool leftButton =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_LEFT
            );

        if (leftButton && !lastLeftButton) {
            uint32_t now = pros::millis();

            if (
                lastLeftClickAt != 0 &&
                (uint32_t)(now - lastLeftClickAt)
                    <= LEFT_DOUBLE_CLICK_MS
            ) {
                if (
                    brainui::ready.load() &&
                    brainui::driverActive.load() &&
                    !brainui::testActive.load() &&
                    !brainui::testRequested.load() &&
                    !brainui::testConfirm.load() &&
                    !pros::competition::is_connected() &&
                    !pros::competition::is_disabled()
                ) {
                    // Reuses the existing 5-second
                    // autonomous test countdown.
                    brainui::testRequested.store(true);
                }

                lastLeftClickAt = 0;

            } else {
                lastLeftClickAt = now;
            }
        }

        lastLeftButton = leftButton;

        // ====================================================
        // ARCADE DRIVE
        // ====================================================

        double forwardInput =
            controllerAxisPercent(
                pros::E_CONTROLLER_ANALOG_LEFT_Y
            );

        double turnInput =
            controllerAxisPercent(
                pros::E_CONTROLLER_ANALOG_RIGHT_X
            );

        if (std::fabs(forwardInput) < DEADBAND) {
            forwardInput = 0;
        }

        if (std::fabs(turnInput) < DEADBAND) {
            turnInput = 0;
        }

        double finalForward =
            std::pow(forwardInput, 3) / 10000.0;

        double finalTurn =
            std::pow(turnInput, 3) / 10000.0;

        double leftSpeed =
            finalForward + finalTurn;

        double rightSpeed =
            finalForward - finalTurn;

        double largest = std::max(
            std::fabs(leftSpeed),
            std::fabs(rightSpeed)
        );

        if (largest > 100) {
            leftSpeed =
                leftSpeed / largest * 100;

            rightSpeed =
                rightSpeed / largest * 100;
        }

        setDrive(leftSpeed, rightSpeed);

        // ====================================================
        // CLAW - R1
        // ====================================================

        bool clawButton =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_R1
            );

        if (clawButton && !lastClawButton) {
            clawClosed = !clawClosed;
            claw.set_value(clawClosed);
        }

        lastClawButton = clawButton;

        // ====================================================
        // INTAKE PISTON - DOWN
        // ====================================================

        bool intakeButton =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_DOWN
            );

        if (intakeButton && !lastIntakeButton) {
            intakeExtended = !intakeExtended;
            intakePiston.set_value(intakeExtended);
        }

        lastIntakeButton = intakeButton;

        // ====================================================
        // AUTOMATIC RESET - A
        // ====================================================

        bool resetButton =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_A
            );

        if (
            resetButton &&
            !lastResetButton &&
            !resetActive
        ) {
            resetActive = true;
            resetPhase = 0;

            liftHomeReady = false;
            liftStableCycles = 0;
            liftResetSpeed = 0;
            resetCycles = 0;

            liftResetStartPos =
                leftLift.get_position();

            barResetStartPos =
                motor2bar.get_position();

            resetLiftTarget = std::min(
                RESET_MAX_LIFT_POSITION,
                liftResetStartPos +
                    RESET_EXTRA_LIFT_DEG
            );

            resetBarLeadTarget = std::max(
                BAR_MIN_POS,
                barResetStartPos -
                    RESET_BAR_LEAD_DEG
            );

            // Release any previous velocity command.
            barCommandRPM = 0;
            filteredBarRPM = 0;
        }

        lastResetButton = resetButton;

        // ====================================================
        // MANUAL OVERRIDE
        // ====================================================

        bool manualLift =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_R2
            ) ||
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_B
            );

        bool manualBar =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_L1
            ) ||
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_L2
            );

        if (
            resetActive &&
            (manualLift || manualBar)
        ) {
            resetActive = false;
            resetPhase = 0;

            liftHomeReady = false;
            liftResetSpeed = 0;
        }

        // ====================================================
        // RESET TIMEOUT
        // ====================================================

        if (resetActive) {
            resetCycles++;

            if (
                resetCycles >=
                RESET_TIMEOUT_CYCLES
            ) {
                resetActive = false;
                resetPhase = 0;

                liftHomeReady = false;
                liftResetSpeed = 0;
                barCommandRPM = 0;

                motor2bar.move_absolute(
                    motor2bar.get_position(),
                    100
                );

                barHolding = true;
                stopLift(hold);
            }
        }

        // ====================================================
        // DUAL LIFT CONTROL
        //
        // R2 = UP
        // B  = DOWN
        // A  = AUTOMATIC RESET
        // ====================================================

        double liftPos =
            leftLift.get_position();

        if (resetActive) {

            // ================================================
            // PHASE 0 - RAISE LIFT AN ADDITIONAL AMOUNT
            // ================================================

            if (resetPhase == 0) {
                double raiseError =
                    resetLiftTarget - liftPos;

                if (raiseError > LIFT_HOME_TOL) {
                    spinLift(
                        RESET_LIFT_RAISE_POWER
                    );
                } else {
                    stopLift(hold);
                    liftResetSpeed = 0;

                    // The 2-bar starts moving only
                    // after the lift finishes raising.
                    resetPhase = 1;
                }
            }

            // ================================================
            // PHASE 1 - HOLD LIFT WHILE 2-BAR STARTS
            // ================================================

            else if (resetPhase == 1) {
                stopLift(hold);
                liftResetSpeed = 0;
            }

            // ================================================
            // PHASE 2 - FASTER COORDINATED RETURN
            // ================================================

            else if (resetPhase == 2) {
                double liftError =
                    LIFT_HOME - liftPos;

                if (
                    std::fabs(liftError) >
                    LIFT_HOME_TOL
                ) {
                    liftHomeReady = false;
                    liftStableCycles = 0;

                    double desiredLiftSpeed =
                        clampValue(
                            std::fabs(liftError) * 0.25,
                            LIFT_RESET_MIN,
                            LIFT_RESET_MAX
                        );

                    double startLiftTravel =
                        std::fabs(
                            liftResetStartPos -
                            LIFT_HOME
                        );

                    double startBarTravel =
                        std::max(
                            1.0,
                            barResetStartPos -
                                BAR_MIN_POS
                        );

                    if (
                        startLiftTravel > LIFT_HOME_TOL &&
                        startBarTravel > BAR_AUTO_HOME_TOL
                    ) {
                        double liftProgress =
                            clampValue(
                                (liftResetStartPos -
                                 liftPos) /
                                (liftResetStartPos -
                                 LIFT_HOME),
                                0.0,
                                1.0
                            );

                        double barProgress =
                            clampValue(
                                (barResetStartPos -
                                 motor2bar.get_position()) /
                                startBarTravel,
                                0.0,
                                1.0
                            );

                        // Keep the lift from getting
                        // too far ahead of the 2-bar.
                        if (
                            liftProgress > 0.80 &&
                            liftProgress >
                                barProgress + 0.15
                        ) {
                            desiredLiftSpeed =
                                std::min(
                                    desiredLiftSpeed,
                                    45.0
                                );
                        }
                    }

                    // Faster acceleration than before.
                    if (
                        liftResetSpeed <
                        desiredLiftSpeed
                    ) {
                        liftResetSpeed += 6;

                        if (
                            liftResetSpeed >
                            desiredLiftSpeed
                        ) {
                            liftResetSpeed =
                                desiredLiftSpeed;
                        }

                    } else if (
                        liftResetSpeed >
                        desiredLiftSpeed
                    ) {
                        liftResetSpeed -= 8;

                        if (
                            liftResetSpeed <
                            desiredLiftSpeed
                        ) {
                            liftResetSpeed =
                                desiredLiftSpeed;
                        }
                    }

                    if (liftError > 0) {
                        spinLift(liftResetSpeed);
                    } else {
                        spinLift(-liftResetSpeed);
                    }

                } else {
                    stopLift(hold);
                    liftResetSpeed = 0;

                    if (
                        std::fabs(
                            leftLift.get_actual_velocity()
                        ) < 8
                    ) {
                        if (liftStableCycles < 6) {
                            liftStableCycles++;
                        }
                    } else {
                        liftStableCycles = 0;
                    }

                    if (liftStableCycles >= 6) {
                        liftHomeReady = true;
                    }
                }
            }

        } else {

            // ================================================
            // MANUAL LIFT CONTROL
            // ================================================

            if (
                Controller1.get_digital(
                    pros::E_CONTROLLER_DIGITAL_R2
                )
            ) {
                spinLift(100);

            } else if (
                Controller1.get_digital(
                    pros::E_CONTROLLER_DIGITAL_B
                )
            ) {
                spinLift(-100);

            } else {
                stopLift(hold);
            }
        }

        // ====================================================
        // TWO-BAR CONTROL
        //
        // L1 = FORWARD
        // L2 = REVERSE
        // A  = AUTOMATIC RESET
        // ====================================================

        const double barPos =
            motor2bar.get_position();

        const double barRPM =
            motor2bar.get_actual_velocity();

        filteredBarRPM =
            0.75 * filteredBarRPM +
            0.25 * barRPM;

        const double lowLimit =
            BAR_MIN_POS + BAR_STOP_BUFFER;

        const double highLimit =
            BAR_MAX_POS - BAR_STOP_BUFFER;

        const bool forwardPressed =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_L1
            );

        const bool reversePressed =
            Controller1.get_digital(
                pros::E_CONTROLLER_DIGITAL_L2
            );

        const bool manualMoving =
            forwardPressed != reversePressed;

        double targetRPM = 0;

        // ====================================================
        // AUTOMATIC TWO-BAR RESET
        // ====================================================

        if (resetActive) {

            // ================================================
            // PHASE 0 - HOLD BAR WHILE LIFT RAISES
            // ================================================

            if (resetPhase == 0) {
                targetRPM = 0;
            }

            // ================================================
            // PHASE 1 - RETRACT BAR FIRST
            // ================================================

            else if (resetPhase == 1) {

                if (
                    barPos >
                    resetBarLeadTarget +
                        BAR_AUTO_HOME_TOL
                ) {
                    targetRPM =
                        -RESET_BAR_LEAD_RPM;

                    // Slow down near lead target.
                    double remaining =
                        barPos - resetBarLeadTarget;

                    if (remaining < 40) {
                        targetRPM =
                            -RESET_BAR_LEAD_RPM *
                            clampValue(
                                remaining / 40.0,
                                0.0,
                                1.0
                            );
                    }

                } else {
                    targetRPM = 0;

                    // Begin lowering lift once the
                    // 2-bar has moved its head start.
                    resetPhase = 2;

                    liftResetStartPos =
                        leftLift.get_position();

                    barResetStartPos =
                        motor2bar.get_position();

                    liftResetSpeed = 0;
                }
            }

            // ================================================
            // PHASE 2 - COORDINATED BAR RETURN
            // ================================================

            else if (resetPhase == 2) {

                if (
                    barPos >
                    BAR_MIN_POS + BAR_AUTO_HOME_TOL
                ) {
                    const double liftTravel =
                        std::fabs(
                            liftResetStartPos -
                            LIFT_HOME
                        );

                    const double barTravel =
                        std::max(
                            1.0,
                            barResetStartPos -
                                BAR_MIN_POS
                        );

                    const double liftProgress =
                        liftTravel > LIFT_HOME_TOL
                        ? clampValue(
                            (liftResetStartPos -
                             liftPos) /
                            (liftResetStartPos -
                             LIFT_HOME),
                            0.0,
                            1.0
                        )
                        : 1.0;

                    const double barProgress =
                        clampValue(
                            (barResetStartPos -
                             barPos) /
                            barTravel,
                            0.0,
                            1.0
                        );

                    const double desiredPosition =
                        barResetStartPos -
                        barTravel * clampValue(
                            liftProgress *
                            (1.0 - BAR_FOLLOW_TAIL),
                            0.0,
                            1.0
                        );

                    double requestedRPM =
                        clampValue(
                            5.0 +
                            BAR_FOLLOW_KP *
                            (barPos - desiredPosition),
                            0.0,
                            BAR_AUTO_MAX_RPM
                        );

                    if (liftHomeReady) {
                        requestedRPM =
                            BAR_AUTO_MAX_RPM;

                    } else if (
                        barProgress >
                        liftProgress +
                            BAR_FOLLOW_MAX_LEAD
                    ) {
                        requestedRPM = 0;
                    }

                    double remaining =
                        std::max(
                            0.0,
                            barPos -
                            BAR_MIN_POS -
                            BAR_AUTO_HOME_TOL
                        );

                    double predictedTravel =
                        std::max(
                            0.0,
                            -filteredBarRPM
                        ) *
                        6.0 *
                        BAR_STOP_LOOKAHEAD;

                    double available =
                        std::max(
                            0.0,
                            remaining -
                                predictedTravel
                        );

                    double fraction =
                        clampValue(
                            available /
                                BAR_SLOW_ZONE,
                            0.0,
                            1.0
                        );

                    double allowedRPM =
                        BAR_AUTO_MAX_RPM *
                        std::sqrt(fraction);

                    targetRPM =
                        -std::min(
                            requestedRPM,
                            allowedRPM
                        );
                }
            }
        }

        // ====================================================
        // MANUAL TWO-BAR MOVEMENT
        // ====================================================

        else if (manualMoving) {

            const int direction =
                forwardPressed ? 1 : -1;

            const double endpoint =
                direction > 0
                ? highLimit
                : lowLimit;

            const double remaining =
                direction *
                (endpoint - barPos);

            if (remaining > 0) {

                const double towardRPM =
                    std::max(
                        0.0,
                        direction * filteredBarRPM
                    );

                const double predictedTravel =
                    towardRPM *
                    6.0 *
                    BAR_STOP_LOOKAHEAD;

                const double available =
                    std::max(
                        0.0,
                        remaining -
                            predictedTravel
                    );

                const double fraction =
                    clampValue(
                        available /
                            BAR_SLOW_ZONE,
                        0.0,
                        1.0
                    );

                const double speedFraction =
                    std::sqrt(fraction);

                double allowedRPM =
                    BAR_MAX_RPM *
                    speedFraction;

                if (
                    available > 50 &&
                    allowedRPM < BAR_MIN_RPM
                ) {
                    allowedRPM = BAR_MIN_RPM;
                }

                targetRPM =
                    direction *
                    std::min(
                        BAR_MAX_RPM,
                        allowedRPM
                    );
            }
        }

        // ====================================================
        // CONTROLLED RPM ACCELERATION / DECELERATION
        // ====================================================

        const bool slowingDown =
            std::fabs(targetRPM) <
                std::fabs(barCommandRPM) ||
            targetRPM * barCommandRPM < 0;

        const double rpmStep =
            slowingDown
            ? BAR_DECEL_RPM
            : BAR_ACCEL_RPM;

        barCommandRPM += clampValue(
            targetRPM - barCommandRPM,
            -rpmStep,
            rpmStep
        );

        if (
            std::fabs(barCommandRPM) < 0.5
        ) {
            barCommandRPM = 0;
        }

        // ====================================================
        // SOFTWARE POSITION LIMITS
        // ====================================================

        const double lowerStop =
            resetActive
            ? BAR_MIN_POS +
                BAR_AUTO_HOME_TOL
            : lowLimit;

        if (
            (barPos >= highLimit &&
             barCommandRPM > 0) ||
            (barPos <= lowerStop &&
             barCommandRPM < 0)
        ) {
            barCommandRPM = 0;
        }

        // ====================================================
        // ACTIVE HOLD ON BUTTON RELEASE
        // ====================================================

        const bool justReleased =
            barWasManual && !manualMoving;

        barWasManual = manualMoving;

        if (
            justReleased &&
            !resetActive
        ) {
            barCommandRPM = 0;

            motor2bar.set_brake_mode(
                pros::E_MOTOR_BRAKE_HOLD
            );

            motor2bar.move_absolute(
                barPos,
                100
            );

            barHolding = true;

        } else if (
            barCommandRPM != 0
        ) {
            motor2bar.set_brake_mode(
                pros::E_MOTOR_BRAKE_HOLD
            );

            motor2bar.move_velocity(
                static_cast<int>(
                    std::round(barCommandRPM)
                )
            );

            barHolding = false;

        } else if (!barHolding) {
            motor2bar.set_brake_mode(
                pros::E_MOTOR_BRAKE_HOLD
            );

            motor2bar.move_absolute(
                barPos,
                100
            );

            barHolding = true;
        }

        // ====================================================
        // AUTOMATIC RESET COMPLETED
        // ====================================================

        if (
            resetActive &&
            resetPhase == 2 &&
            liftHomeReady &&
            barPos <=
                BAR_MIN_POS +
                    BAR_AUTO_HOME_TOL
        ) {
            resetActive = false;
            resetPhase = 0;

            liftResetSpeed = 0;
            barCommandRPM = 0;

            stopLift(hold);

            motor2bar.set_brake_mode(
                pros::E_MOTOR_BRAKE_HOLD
            );

            motor2bar.move_absolute(
                barPos,
                100
            );

            barHolding = true;
        }

        pros::delay(20);
    }
}
