#include "fredlibx.h"
#include "main.h"

void autonomous() {
    while(inertialSensor.is_calibrating()) { pros::delay(2); }
    
    fredlibx::drive_straight(-20, 100);
    fredlibx::turn_to_angle(183, 100);
    fredlibx::drive_straight(-25, 6000);
    fredlibx::drive_straight(20, 100);
    fredlibx::drive_straight(-25, 1000);
}
