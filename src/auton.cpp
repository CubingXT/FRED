#include "fredlibx/fredlibx.hpp"
#include "main.h"

void autonomous() {
    while(odom::inertialSensor.is_calibrating()) { pros::delay(2); }

    fredlibx::driveForward(-14.7, 63.5, 2500);
    fredlibx::turnToHeading(90.5, 63.5, 1000);
    fredlibx::moveArm(-127, 500);
    fredlibx::driveForward(16.75, 63.5, 2500);
    fredlibx::moveArm(72, 900);
    fred::openClaw();

    fredlibx::driveForward(-16.75, 63.5, 2500);
    fredlibx::turnToHeading(183, 63.5, 1000);
    fredlibx::driveForward(-25, 127, 2500);
    fredlibx::driveForward(15, 127, 2500);
    fredlibx::driveForward(-25, 127, 1300);
}
