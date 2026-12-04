#include "main.h"

const double DRIVE_KP = 8.0;
const double DRIVE_KD = 20.0;
const double HEADING_HOLD_KP = 1.5;

const double TURN_KP = 2.2;
const double TURN_KD = 12.0;

double wrap_deg(double deg) {
    while (deg > 180.0) deg -= 360.0;
    while (deg < -180.0) deg += 360.0;
    return deg;
}

void fredlibx::driveForward(double targetInches, double maxSpeed = 50.8, u_int32_t timeout = 2500) {
    double startPos = fredlibx::ticksToInches(odom::vertSens.get_position());
    double targetHeading = odom::inertialSensor.get_rotation(); // lock onto starting angle
    
    double prevError = 0.0;
    int elapsed = 0;

    while (elapsed < timeout) {
        double currentDist = fredlibx::ticksToInches(odom::vertSens.get_position()) - startPos;
        double error = targetInches - currentDist;

        // Exit when within 0.3 inches
        if (std::abs(error) < 0.3) break;

        // pd math for forward speed
        double speed = (error * DRIVE_KP) + ((error - prevError) * DRIVE_KD);
        speed = std::clamp(speed, -maxSpeed, maxSpeed);

        // straigt line correction using inertial to prevent fred tokyo drift
        double heading_error = wrap_deg(targetHeading - odom::inertialSensor.get_rotation());
        double turnCorrection = heading_error * HEADING_HOLD_KP;

        // inertial rotation is clockwise positive positive error means turn right
        drivetrain::left.move(speed + turnCorrection);
        drivetrain::right.move(speed - turnCorrection);

        prevError = error;
        elapsed += 10;
        pros::delay(10);
    }

    drivetrain::left.move(0);
    drivetrain::right.move(0);
}

void fredlibx::turnToHeading(double targetDeg, double maxSpeed = 50.8, u_int32_t timeout = 1500) {
    double prevError = 0.0;
    int elapsed = 0;

    while (elapsed < timeout) {
        double error = wrap_deg(targetDeg - odom::inertialSensor.get_rotation());

        // exit if fred within 1 degre
        if (std::abs(error) < 1.0) break;

        // more freaking pd math for turning speed
        double turnSpeed = (error * TURN_KP) + ((error - prevError) * TURN_KD);
        turnSpeed = std::clamp(turnSpeed, -maxSpeed, maxSpeed);

        drivetrain::left.move(turnSpeed);
        drivetrain::right.move(-turnSpeed);

        prevError = error;
        elapsed += 10;
        pros::delay(10);
    }

    drivetrain::left.move(0);
    drivetrain::right.move(0);
}
