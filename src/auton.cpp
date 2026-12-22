#include "fredlibx/fredlibx.hpp"
#include "main.h"
#include "pros/rtos.hpp"

void autonomous() {
    int i = 0;
    while(odom::inertialSensor.is_calibrating() && i < 500) { pros::delay(2); i++; }

    fredlibx::driveForward(-14.7, 63.5, 2500);
    pros::delay(50); // 30msec to ensure braked before continuing

    fredlibx::turnToHeading(90.5, 63.5, 1000);
    pros::delay(30);

    // upon completion, will destroy task automatically
    pros::Task([](){fredlibx::moveArm(-127, 500);});
    pros::delay(300);
    fredlibx::driveForward(16.75, 63.5, 2500);
    pros::delay(50);

    fredlibx::moveArm(72, 900);
    pros::delay(50);
    fred::openClaw();
    pros::delay(100);

    fredlibx::driveForward(-16.75, 63.5, 2500);
    pros::delay(50);

    fredlibx::turnToHeading(183, 63.5, 1000);
    pros::delay(30);

    drivetrain::left.move(-110);
    drivetrain::right.move(-110);
    pros::delay(800);

    drivetrain::left.brake();
    drivetrain::right.brake();

    pros::delay(50);
    fredlibx::driveForward(15, 127, 2500);

}
