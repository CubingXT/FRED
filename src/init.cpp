#include "main.h"

void disabled() {}
void competition_initialize() {}

// Reset robot
void initialize() {
	ctrlr::clear();
	pros::delay(50);	// So displays the gear bc controllers update every 50 msec

	drivetrain::left.set_brake_mode_all(COAST);
	drivetrain::right.set_brake_mode_all(COAST);

	arm::left.set_brake_mode(HOLD);
	arm::right.set_brake_mode(HOLD);

	odom::inertialSensor.reset(true);
    odom::horizRot.reset_position();
    odom::vertSens.reset_position();

    pros::rtos::Task odom_task(fredlibx::odometry);
}
