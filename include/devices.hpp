#ifndef DEVICES_HPP
#define DEVICES_HPP

#include "api.h"

// Stops motors and holds their current position
constexpr pros::v5::MotorBrake HOLD = pros::v5::MotorBrake::hold;

// Gradually slows motors to a stop
constexpr pros::v5::MotorBrake COAST = pros::v5::MotorBrake::coast;

extern pros::v5::Controller master;

extern pros::adi::DigitalOut claw;

// Double reverse 4 bar
namespace arm {
    extern pros::v5::Motor left;
    extern pros::v5::Motor right;
}

// Drivetrain
namespace drivetrain {
    extern pros::v5::MotorGroup left;
    extern pros::v5::MotorGroup right;
}

// Odometry wheels and inertial
namespace odom {
    extern pros::v5::Imu inertialSensor;
    extern pros::v5::Rotation vertSens;
    extern pros::v5::Rotation horizRot;
}

#endif
