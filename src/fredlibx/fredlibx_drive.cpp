#include "main.h"
#include "pros/rtos.hpp"

double wrapDeg(double deg) {
    while (deg > 180.0) deg -= 360.0;
    while (deg < -180.0) deg += 360.0;
    return deg;
}

inline void brakeDrive() {
    drivetrain::left.brake();
    drivetrain::right.brake();
}

void fredlibx::driveForward(double targetInches, double maxSpeed, uint32_t timeout) {
    constexpr double ERROR_MARGIN = 0.3; // inches
    double startPos = fredlibx::ticksToInches(odom::vertSens.get_position());
    double targetHeading = odom::inertialSensor.get_rotation(); // lock onto starting angle
    
    double prevError = targetInches;

    uint32_t startTime = pros::millis();
    while (pros::millis() - startTime < timeout) {
        double currentDist = fredlibx::ticksToInches(odom::vertSens.get_position()) - startPos;
        double error = targetInches - currentDist;

        // Exit when close enough
        if (std::abs(error) < ERROR_MARGIN) break;

        // pd math for forward speed
        double speed = (error * tuning::DRIVE_KP) + ((error - prevError) * tuning::DRIVE_KD);
        speed = std::clamp(speed, -maxSpeed, maxSpeed);

        // straight line correction using inertial to prevent fred tokyo drift
        double headingError = wrapDeg(targetHeading - odom::inertialSensor.get_rotation());
        double turnCorrection = headingError * tuning::HEADING_HOLD_KP;

        // inertial rotation is clockwise positive positive error means turn right
        drivetrain::left.move(speed + turnCorrection);
        drivetrain::right.move(speed - turnCorrection);

        pros::delay(10);
    }
    brakeDrive();
}

void fredlibx::turnToHeading(double targetDeg, double maxSpeed, uint32_t timeout) {
    constexpr double ERROR_MARGIN = 0.25; // deg
    double prevError = wrapDeg(targetDeg - odom::inertialSensor.get_rotation());

    uint32_t startTime = pros::millis();
    while (pros::millis() - startTime < timeout) {
        double error = wrapDeg(targetDeg - odom::inertialSensor.get_rotation());

        if (std::abs(error) < ERROR_MARGIN) break;

        // more freaking pd math for turning speed
        double turnSpeed = (error * tuning::TURN_KP) + ((error - prevError) * tuning::TURN_KD);
        turnSpeed = std::clamp(turnSpeed, -maxSpeed, maxSpeed);

        drivetrain::left.move(turnSpeed);
        drivetrain::right.move(-turnSpeed);

        prevError = error;
        pros::delay(10);
    }
    brakeDrive();
}
