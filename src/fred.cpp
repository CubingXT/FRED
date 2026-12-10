#include "main.h"

// // Magic number for left motor
// static constexpr double LEFT_MOTOR_NERF = 0.9;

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

// Moves wheels on robot based off of controller joystick positions
void fred::updateDrive() {
    if(ctrlr::pressed(ctrlr::DOWN)) gearDown();
    if(ctrlr::pressed(ctrlr::UP)) gearUp();
    drivetrain::left.move(ctrlr::getStick(ctrlr::LS_Y) /** LEFT_MOTOR_NERF*/ / GEAR_MULTIPLES[gear]);
    drivetrain::right.move(ctrlr::getStick(ctrlr::RS_Y) / GEAR_MULTIPLES[gear]);
}

// Opens or closes claw
void fred::updateClaw() {
    if(ctrlr::pressed(ctrlr::L2)) fred::closeClaw();
    if(ctrlr::pressed(ctrlr::R2)) fred::openClaw();
}

// Controls arm
void fred::updateArm() {
    if (ctrlr::pressing(ctrlr::L1)) {
        arm::left.move(-127);
        arm::right.move(-127);
    } else if (ctrlr::pressing(ctrlr::R1)) {
        arm::left.move(72);
        arm::right.move(72 * RIGHT_ARM_LOWER_NERF);
    } else {
        arm::left.brake();
        arm::right.brake();
    }
}

// User control
void opcontrol() {
	while (true) {
		fred::updateDrive();
		fred::updateClaw();
		fred::updateArm();
		pros::delay(20);
	}
}
