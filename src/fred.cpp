#include "main.h" // IWYU pragma: keep

// Magic number for left motor
static constexpr double LEFT_MOTOR_NERF = 0.9;

// Magic number for right arm lowering
static constexpr double RIGHT_ARM_LOWER_NERF = 0.8;

static constexpr std::array<double, 4> GEAR_MULTIPLES = {
    3.0,
    2.0,
    1.5,
    1.0
};

int gear = 0;

// Decreases the gear
void gearDown() {
    gear--;
    if (gear <= 0) gear = 0;
    // Displays current gear to the user
    ctrlr::print(0, 0, "gear: " + std::to_string(gear + 1));
}

// Increases the gear
void gearUp() {
    gear++;
    if (gear >= 4) gear = 3;
    // Displays current gear to the user
    ctrlr::print(0, 0, "gear: " + std::to_string(gear + 1));
}

void openClaw() { claw.set_value(true); }

void closeClaw() { claw.set_value(false); }

// Moves wheels on robot based off of controller joysstick positions
void fred::updateDrive() {
    if(ctrlr::pressed(ctrlr::DOWN)) gearDown();
    if(ctrlr::pressed(ctrlr::UP)) gearUp();
    leftDrive.move(ctrlr::getStick(ctrlr::LS_Y) * LEFT_MOTOR_NERF / GEAR_MULTIPLES[gear]);
    rightDrive.move(ctrlr::getStick(ctrlr::RS_Y) / GEAR_MULTIPLES[gear]);
}

// Opens or closes claw
void fred::updateClaw() {
    if(ctrlr::pressed(ctrlr::L2)) closeClaw();
    if(ctrlr::pressed(ctrlr::R2)) openClaw();
}

// Controls arm
void fred::updateArm() {
    if (ctrlr::pressing(ctrlr::L1)) {
        armLeft.move(-127);
        armRight.move(-127 * RIGHT_ARM_LOWER_NERF);
    } else if (ctrlr::pressing(ctrlr::R1)) {
        armLeft.move(72);
        armRight.move(floor(72));
    } else {
        armLeft.brake();
        armRight.brake();
    }
}