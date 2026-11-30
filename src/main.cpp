#include "main.h"
#include "robot.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>

// ============================================================
 // CUSTOM 9065C BRAIN DASHBOARD
 // HOME | AUTON | ODOM | MOTORS
 // ============================================================

namespace brainui {

constexpr uint32_t BG = 0x101722;
constexpr uint32_t PANEL = 0x202D40;
constexpr uint32_t NAV = 0x26364C;
constexpr uint32_t BLUE = 0x2865C7;
constexpr uint32_t WHITE = 0xFFFFFF;
constexpr uint32_t MUTED = 0xB3C3D8;
constexpr uint32_t GREEN = 0x32B979;
constexpr uint32_t YELLOW = 0xE9B44C;
constexpr uint32_t RED = 0xE45C5C;

enum Page {
    HOME,
    AUTON,
    ODOM,
    MOTORS
};

std::atomic<int> page{HOME};
std::atomic<int> selectedAuton{0};
std::atomic<int> detailAuton{-1};

std::atomic<bool> toggles[4] = {
    true, true, true, true
};

std::atomic<bool> ready{false};
std::atomic<bool> driverActive{false};
std::atomic<bool> testRequested{false};
std::atomic<bool> testActive{false};
std::atomic<bool> testConfirm{false};
std::atomic<int> testCountdown{0};

std::atomic<bool> testTiming{false};
std::atomic<uint32_t> testStartedAt{0};
std::atomic<uint32_t> lastTestMs[5]{};
std::atomic<bool> hasLastTest[5]{};

const char* const autonNames[5] = {
    "RED LEFT",
    "RED RIGHT",
    "BLUE LEFT",
    "BLUE RIGHT",
    "SKILLS"
};

const char* const tabs[4] = {
    "HOME", "AUTON", "ODOM", "MOTORS"
};

const char* const descriptions[5] = {
    "CLEARED - Red Left autonomous",
    "CLEARED - Red Right autonomous",
    "CLEARED - Blue Left autonomous",
    "CLEARED - Blue Right autonomous",
    "CLEARED - Skills autonomous"
};

void rect(int x1, int y1,
          int x2, int y2,
          uint32_t color) {
    pros::screen::set_pen(color);
    pros::screen::fill_rect(x1, y1, x2, y2);
}

void txt(int x, int y,
         const char* value,
         uint32_t color = WHITE,
         pros::text_format_e_t size =
             pros::E_TEXT_SMALL) {
    pros::screen::set_pen(color);
    pros::screen::print(size, x, y, "%s", value);
}

void topbar() {
    rect(0, 0, 480, 240, BG);

    for (int i = 0; i < 4; i++) {
        int x = i * 120;

        rect(
            x + 2, 2,
            x + 118, 36,
            page.load() == i ? BLUE : NAV
        );

        txt(x + 25, 10, tabs[i]);
    }
}

void homePage() {
    txt(170, 52, "9065C",
        WHITE, pros::E_TEXT_LARGE);
    txt(163, 94, "ROBOT DASHBOARD", MUTED);

    rect(35, 127, 445, 188, PANEL);
    txt(51, 135, "SELECTED AUTONOMOUS", MUTED);

    int choice = selectedAuton.load();

    txt(
        51, 157,
        autonNames[choice],
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    if (choice < 4) {
        bool enabled = toggles[choice].load();

        txt(
            296, 164,
            enabled ? "TOGGLE: ON" : "TOGGLE: OFF",
            enabled ? GREEN : YELLOW
        );
    }

    char line[64];

    std::snprintf(
        line, sizeof(line),
        "BATTERY: %.0f%%",
        pros::battery::get_capacity()
    );

    txt(35, 204, line, MUTED);

    const char* status = "ROBOT READY";
    uint32_t color = GREEN;

    if (!ready.load()) {
        status = "CALIBRATING";
        color = YELLOW;
    } else if (testCountdown.load() > 0) {
        status = "STARTING SOON";
        color = YELLOW;
    } else if (testActive.load()) {
        status = "TEST RUNNING";
        color = YELLOW;
    }

    txt(298, 204, status, color);
}

void autonList() {
    txt(
        20, 45,
        "SELECT AUTONOMOUS",
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    txt(
        20, 65,
        "Tap a routine to open details",
        MUTED
    );

    for (int i = 0; i < 5; i++) {
        int y = 87 + i * 29;

        rect(
            18, y,
            462, y + 26,
            selectedAuton.load() == i ? BLUE : PANEL
        );

        txt(32, y + 5, autonNames[i]);
        txt(355, y + 5, "OPEN >");
    }
}

void autonDetail() {
    int i = detailAuton.load();

    if (i < 0 || i > 4) {
        autonList();
        return;
    }

    rect(18, 46, 106, 73, NAV);
    txt(30, 51, "< BACK");

    txt(
        137, 49,
        "AUTON DETAILS",
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    rect(18, 82, 462, 228, PANEL);

    txt(
        33, 90,
        autonNames[i],
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    txt(33, 116, descriptions[i], MUTED);

    if (i < 4) {
        bool enabled = toggles[i].load();

        rect(
            33, 154,
            57, 178,
            enabled ? GREEN : NAV
        );

        txt(39, 157, enabled ? "X" : " ");
        txt(70, 158, "OPTIONAL TOGGLE", MUTED);
    } else {
        txt(33, 157, "SKILLS - NO TOGGLE", MUTED);
    }

    char timeLine[64];

    if (
        testTiming.load() &&
        selectedAuton.load() == i
    ) {
        uint32_t elapsedMs =
            pros::millis() - testStartedAt.load();

        std::snprintf(
            timeLine, sizeof(timeLine),
            "TIME: %.2fs",
            elapsedMs / 1000.0
        );

        txt(270, 158, timeLine, YELLOW);

    } else if (hasLastTest[i].load()) {
        std::snprintf(
            timeLine, sizeof(timeLine),
            "LAST: %.2fs",
            lastTestMs[i].load() / 1000.0
        );

        txt(270, 158, timeLine, GREEN);

    } else {
        txt(270, 158, "NO TEST YET", MUTED);
    }

    if (testActive.load()) {
        rect(33, 188, 447, 219, NAV);
        txt(175, 195, "TEST RUNNING", YELLOW);
    } else {
        rect(33, 188, 447, 219, GREEN);
        txt(175, 195, "TEST AUTON", WHITE);
    }

    if (testCountdown.load() > 0) {
        rect(55, 76, 425, 193, NAV);

        txt(
            100, 89,
            "AUTON STARTING IN",
            WHITE,
            pros::E_TEXT_MEDIUM
        );

        char seconds[16];

        std::snprintf(
            seconds, sizeof(seconds),
            "%d", testCountdown.load()
        );

        txt(
            225, 119,
            seconds,
            YELLOW,
            pros::E_TEXT_LARGE
        );

        txt(
            98, 163,
            "CLEAR OF ROBOT - PLEASE WAIT",
            MUTED
        );

        return;
    }

    if (testConfirm.load()) {
        rect(55, 76, 425, 193, NAV);

        txt(
            82, 89,
            "CONFIRM AUTON TEST",
            WHITE,
            pros::E_TEXT_MEDIUM
        );

        txt(
            83, 116,
            "Clear the field before starting.",
            MUTED
        );

        rect(75, 144, 234, 182, GREEN);
        txt(105, 154, "START TEST");

        rect(245, 144, 405, 182, RED);
        txt(289, 154, "CANCEL");
    }
}

void odomPage() {
    auto pose = chassis.getPose();
    char line[80];

    txt(
        20, 45,
        "LIVE ODOMETRY",
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    rect(16, 75, 464, 233, PANEL);

    std::snprintf(
        line, sizeof(line),
        "X: %.2f in", pose.x
    );
    txt(34, 86, line, WHITE, pros::E_TEXT_MEDIUM);

    std::snprintf(
        line, sizeof(line),
        "Y: %.2f in", pose.y
    );
    txt(250, 86, line, WHITE, pros::E_TEXT_MEDIUM);

    std::snprintf(
        line, sizeof(line),
        "HEADING: %.2f deg", pose.theta
    );
    txt(34, 121, line, GREEN, pros::E_TEXT_MEDIUM);

    std::snprintf(
        line, sizeof(line),
        "LEFT TRACKER: %.2f deg",
        verticalLeft.get_position() / 100.0
    );
    txt(34, 157, line, MUTED);

    std::snprintf(
        line, sizeof(line),
        "RIGHT TRACKER: %.2f deg",
        verticalRight.get_position() / 100.0
    );
    txt(34, 179, line, MUTED);

    std::snprintf(
        line, sizeof(line),
        "HORIZONTAL: %.2f deg",
        horizontal_sensor.get_position() / 100.0
    );
    txt(34, 201, line, MUTED);
}

uint32_t temperatureColor(double t) {
    if (t >= 55) return RED;
    if (t >= 45) return YELLOW;
    return GREEN;
}

void motorPage() {
    txt(
        17, 43,
        "MOTOR TEMPERATURES",
        WHITE,
        pros::E_TEXT_MEDIUM
    );

    struct MotorEntry {
        const char* name;
        pros::Motor* motor;
    };

    MotorEntry motors[9] = {
        {"LEFT TOP", &leftTop},
        {"LEFT BOTTOM", &leftBottom},
        {"BACK LEFT", &backLeft},
        {"RIGHT TOP", &rightTop},
        {"RIGHT BOTTOM", &rightBottom},
        {"BACK RIGHT", &backRight},
        {"LEFT LIFT", &leftLift},
        {"RIGHT LIFT", &rightLift},
        {"2-BAR", &motor2bar}
    };

    for (int i = 0; i < 9; i++) {
        int x = 12 + (i % 3) * 158;
        int y = 75 + (i / 3) * 53;

        double temp = motors[i].motor->get_temperature();
        uint32_t color = temperatureColor(temp);

        rect(x, y, x + 150, y + 46, PANEL);
        rect(x, y, x + 7, y + 46, color);

        txt(x + 14, y + 4, motors[i].name);

        char reading[36];

        std::snprintf(
            reading, sizeof(reading),
            "%.1f C", temp
        );

        txt(x + 14, y + 24, reading, color);
    }
}

void handleTouch(int x, int y) {
    if (testCountdown.load() > 0) return;

    if (testConfirm.load()) {
        if (y >= 144 && y <= 183) {
            if (
                x >= 75 && x <= 234 &&
                !testActive.load() &&
                !testRequested.load() &&
                driverActive.load() &&
                !pros::competition::is_disabled() &&
                !pros::competition::is_connected()
            ) {
                selectedAuton.store(detailAuton.load());
                testRequested.store(true);
            }

            testConfirm.store(false);

        } else if (y >= 76 && y <= 193) {
            testConfirm.store(false);
        }

        return;
    }

    if (y >= 0 && y < 39) {
        page.store(std::min(3, std::max(0, x / 120)));
        return;
    }

    if (page.load() != AUTON) return;

    int detail = detailAuton.load();

    if (detail < 0) {
        if (y >= 87 && y < 232) {
            int i = (y - 87) / 29;

            if (i >= 0 && i < 5) {
                detailAuton.store(i);
                selectedAuton.store(i);
            }
        }

        return;
    }

    if (y >= 46 && y <= 75 && x <= 120) {
        detailAuton.store(-1);
        return;
    }

    if (
        y >= 150 && y <= 183 &&
        x >= 25 && x <= 240 &&
        detail < 4 &&
        !testActive.load() &&
        !testRequested.load()
    ) {
        toggles[detail].store(!toggles[detail].load());
        return;
    }

    if (
        y >= 188 && y <= 229 &&
        x >= 33 && x <= 447 &&
        !testActive.load() &&
        !testRequested.load()
    ) {
        if (
            driverActive.load() &&
            !pros::competition::is_disabled() &&
            !pros::competition::is_connected()
        ) {
            testConfirm.store(true);
        }
    }
}

void task(void*) {
    bool wasTouching = false;

    while (true) {
        auto touch = pros::screen::touch_status();

        bool touching =
            touch.touch_status != pros::E_TOUCH_RELEASED;

        if (touching && !wasTouching) {
            handleTouch(touch.x, touch.y);
        }

        wasTouching = touching;
        topbar();

        switch (page.load()) {
            case HOME:
                homePage();
                break;

            case AUTON:
                if (detailAuton.load() < 0) {
                    autonList();
                } else {
                    autonDetail();
                }
                break;

            case ODOM:
                odomPage();
                break;

            case MOTORS:
                motorPage();
                break;
        }

        pros::delay(120);
    }
}

} // namespace brainui

// ============================================================
// INITIALIZE
// ============================================================

void initialize() {
    leftTop.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    leftBottom.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    backLeft.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    rightTop.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    rightBottom.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    backRight.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

    leftLift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    rightLift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    leftLift.tare_position();
    rightLift.tare_position();

    motor2bar.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    motor2bar.tare_position();

    claw.set_value(false);
    intakePiston.set_value(false);

    verticalLeft.set_reversed(false);
    verticalRight.set_reversed(true);
    horizontal_sensor.set_reversed(false);

    verticalLeft.reset_position();
    verticalRight.reset_position();
    horizontal_sensor.reset_position();

    pros::screen::set_pen(brainui::BG);
    pros::screen::fill_rect(0, 0, 480, 240);
    pros::screen::set_pen(brainui::WHITE);
    pros::screen::print(pros::E_TEXT_MEDIUM, 120, 105, "9065C CALIBRATING...");

    chassis.calibrate();
    chassis.setPose(0, 0, 0);
    brainui::ready.store(true);

    static pros::Task dashboardTask(brainui::task, nullptr, "9065C Dashboard");
    static pros::Task testTask(autonTestWorker, nullptr, "Auton Test Worker");
    static pros::Task safetyTask(autonWatchdog, nullptr, "Auton Safety Timer");
}

void disabled() {
    brainui::driverActive.store(false);
    autonWatchExpired.store(true);
    stopAutonMotors();
}

void competition_initialize() {}
