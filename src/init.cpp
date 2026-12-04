#include "main.h"

static constexpr bool BLOCKING = true;

// Reset robot
void initialize() {
	ctrlr::clear();
	pros::delay(50);	// So displays the gear bc controllers update every 50 msec

	leftDrive.set_brake_mode_all(COAST);
	rightDrive.set_brake_mode_all(COAST);

	armLeft.set_brake_mode(HOLD);
	armRight.set_brake_mode(HOLD);

	odom::inertialSensor.reset(BLOCKING);
    odom::horizRot.reset_position();
    odom::vertSens.reset_position();

    pros::rtos::Task odom_task(fredlibx::odometry);
}
