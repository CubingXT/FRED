#include "main.h"

// if lifting -127. if down 72
void fredlibx::moveArm(int speed, uint32_t time) {
    arm::left.move(speed);
    
    arm::right.move(speed * 0.7) ? std::abs(speed) == speed : arm::right.move(speed);

    pros::delay(time);

    // Stop and hold arm position
    arm::left.brake();
    arm::right.brake();
}