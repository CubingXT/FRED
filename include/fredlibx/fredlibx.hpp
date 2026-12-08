#ifndef FREDLIBX_H
#define FREDLIBX_H

#include <sys/types.h>

namespace fredlibx {
    /**
     * Odometry global task
     */
    void odometry();

    /**
     * Converts centidegrees to inches
     * @param centidegrees the number of centidegrees outputted by odom
     */
    double ticksToInches(int32_t centidegrees);

    /**
     * Drives the robot x inches and then waits y msec
     * @param targetInches how many inches forward the robot drives
     * @param maxSpeed how fast fred scoots his ahh
     * @param timeout how long robot waits
     */
    void driveForward(double targetInches, double maxSpeed = 50.8, u_int32_t timeout = 2500);

    /**
     * turns robot x degrees and waits y msec
     * @param targetDeg how many degrees fred turns
     * @param maxSpeed at the speed of fred
     * @param timeout how long waits
     */
    void turnToHeading(double targetDeg, double maxSpeed = 50.8, u_int32_t timeout = 2500);

    /**
     * Moves the robot's arm motors for a fixed duration, compensating for 
     * mechanical differences when lifting upward.
     * 
     * @param speed Motor power (-127 to 127). Positive moves up, negative moves down.
     * @param time  Duration to run the motors in milliseconds.
     */
    void moveArm(int speed, u_int32_t time);
}

#endif
