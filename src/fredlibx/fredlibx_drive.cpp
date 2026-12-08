#include "main.h"
#include <sys/types.h>

double wrapDeg(double deg) {
    while (deg > 180.0) deg -= 360.0;
    while (deg < -180.0) deg += 360.0;
    return deg;
}

void brakeDrive() {
    drivetrain::left.brake();
    drivetrain::right.brake();
}

void fredlibx::driveForward(double targetInches, double maxSpeed, u_int32_t timeout) {
    double startPos = fredlibx::ticksToInches(odom::vertSens.get_position());
    double targetHeading = odom::inertialSensor.get_rotation(); // lock onto starting angle
    
    double prevError = targetInches;
    u_int32_t elapsed = 0;

    while (elapsed < timeout) {
        double currentDist = fredlibx::ticksToInches(odom::vertSens.get_position()) - startPos;
        double error = targetInches - currentDist;

        // Exit when within 0.3 inches
        if (std::abs(error) < 0.3) break;

        // pd math for forward speed
        double speed = (error * tuning::DRIVE_KP) + ((error - prevError) * tuning::DRIVE_KD);
        speed = std::clamp(speed, -maxSpeed, maxSpeed);

        // straight line correction using inertial to prevent fred tokyo drift
        double headingError = wrapDeg(targetHeading - odom::inertialSensor.get_rotation());
        double turnCorrection = headingError * tuning::HEADING_HOLD_KP;

        // inertial rotation is clockwise positive positive error means turn right
        drivetrain::left.move(speed + turnCorrection);
        drivetrain::right.move(speed - turnCorrection);

        prevError = error;
        elapsed += 10;
        pros::delay(10);
    }
    brakeDrive();
}

void fredlibx::turnToHeading(double targetDeg, double maxSpeed, u_int32_t timeout) {
    double prevError = wrapDeg(targetDeg - odom::inertialSensor.get_rotation());
    u_int32_t elapsed = 0;

    while (elapsed < timeout) {
        double error = wrapDeg(targetDeg - odom::inertialSensor.get_rotation());

        // exit if fred within 1 degree
        if (std::abs(error) < 1.0) break;

        // more freaking pd math for turning speed
        double turnSpeed = (error * tuning::TURN_KP) + ((error - prevError) * tuning::TURN_KD);
        turnSpeed = std::clamp(turnSpeed, -maxSpeed, maxSpeed);

        drivetrain::left.move(turnSpeed);
        drivetrain::right.move(-turnSpeed);

        prevError = error;
        elapsed += 10;
        pros::delay(10);
    }
    brakeDrive();
}
