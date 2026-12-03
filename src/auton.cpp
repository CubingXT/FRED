#include "main.h"

void autonomous() {
    while(odom::inertialSensor.is_calibrating()) { pros::delay(2); }

}
