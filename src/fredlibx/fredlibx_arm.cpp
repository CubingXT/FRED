#include "main.h"

void moveArm(int speed, int time) {
    armLeft.move(speed);
    
    // If speed is positive (lifting), scale right motor to 70% to keep arm level;
    // otherwise (lowering), run both motors at full requested speed.
    if (std::abs(speed) == speed)
        armRight.move(speed * 0.7);
    else   
        armRight.move(speed);

    pros::delay(time);

    // Stop and hold arm position
    armLeft.brake();
    armRight.brake();
}