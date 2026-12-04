#include "main.h"

void fredlibx::moveArm(int speed, int time) {
    arm::left.move(speed);
    
    // If speed is positive (lifting), scale right motor to 70% to keep arm level;
    // otherwise (lowering), run both motors at full requested speed.
    if (std::abs(speed) == speed)
        arm::right.move(speed * 0.7);
    else   
        arm::right.move(speed);

    pros::delay(time);

    // Stop and hold arm position
    arm::left.brake();
    arm::right.brake();
}