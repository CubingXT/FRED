#include "fredlibx.h"
#include "main.h"

void autonomous() {
    while(inertialSensor.is_calibrating()) { pros::delay(2); }
    
    fredlibx::forward(24, 100, 5000);
}
