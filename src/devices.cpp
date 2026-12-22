#include "main.h"

pros::v5::Controller master(pros::E_CONTROLLER_MASTER);

pros::v5::Imu odom::inertialSensor(12);
pros::v5::Rotation odom::vertSens(-17);
pros::v5::Rotation odom::horizRot(19);

pros::adi::DigitalOut claw('A');

pros::v5::Motor arm::left(-14);
pros::v5::Motor arm::right(18);

pros::v5::MotorGroup drivetrain::left (
	{2, 11},
	pros::v5::MotorGears::blue,
	pros::v5::MotorUnits::degrees
);
pros::v5::MotorGroup drivetrain::right(
	{-20, -6},
	pros::v5::MotorGears::blue,
	pros::v5::MotorUnits::degrees
);