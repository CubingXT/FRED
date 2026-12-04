#include "main.h"

constexpr double WHEEL_DIAMETER = 2.75;
constexpr double WHEEL_CIRCUMFERENCE = WHEEL_DIAMETER * M_PI;
constexpr double VERT_OFFSET = 0; // TUNE PLS IN CLASS
constexpr double HORIZ_OFFSET = 0; // ME TOOO

double globalX = 0.0;
double globalY = 0.0;
double globalTheta = 0.0;

// Centidegrees to inches
double fredlibx::ticksToInches(int32_t centidegrees) { return (centidegrees / 36000.0) * WHEEL_CIRCUMFERENCE; }

void fredlibx::odometry() {
    double prevVert = fredlibx::ticksToInches(odom::vertSens.get_position());
    double prevHoriz = fredlibx::ticksToInches(odom::horizRot.get_position());
    double prevTheta = -odom::inertialSensor.get_rotation() * (M_PI / 180.0);
    while (true) {
        double currentVert = fredlibx::ticksToInches(odom::vertSens.get_position());
        double currentHoriz = fredlibx::ticksToInches(odom::horizRot.get_position());
        double currentTheta = -odom::inertialSensor.get_rotation() * (M_PI / 180.0);

        double deltaVert = currentVert - prevVert;
        double deltaHoriz = currentHoriz - prevHoriz;
        double deltaTheta = currentTheta - prevTheta;

        prevVert = currentVert;
        prevHoriz = currentHoriz;
        prevTheta = currentTheta;

        double localX = 0.0;
        double localY = 0.0;

        if (std::abs(deltaTheta) < 1e-6) {
            localX = deltaHoriz;
            localY = deltaVert;
        } else {
            double sinHalf = 2.0 * std::sin(deltaTheta / 2.0);
            localX = sinHalf * ((deltaHoriz / deltaTheta) + HORIZ_OFFSET);
            localY = sinHalf * ((deltaVert / deltaTheta) + VERT_OFFSET);
        }

        double meanTheta = prevTheta - (deltaTheta / 2.0);
        
        // 2d rotation matrix
        globalX += localY * std::cos(meanTheta) + localX * std::sin(meanTheta);
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hatedshfa;jewbjahklsljdk;fmy life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my lifeafu;hwjsdlb nfhlfhawliufe;waiajksdklfhewhiauf;o'aate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i sdfsjah;awejf.jhwja;hfkweajfaw life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my lifasfnjan.ejfjwekafjwani hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i safiw;n fasndjkkfjwelyfa;wje my life i hate my life 
        // i hate my life i hate my life i hatsafjajfn.jawnsknlife i hate my life i hateaf iajfwe;hv alhfkagwgfkhsjhakgh hafglweyhfkjsad,fe i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life idsfnaj;jef;jwafjwklnfkhaswf my life i hate my asfhiwae;filfkjihewhijidewa;i hate my life i hate my life i hate my life 
        // i hate my life i hate sdna;fjweajk;jfsle my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        // i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life i hate my life 
        globalY += localY * std::sin(meanTheta) - localX * std::cos(meanTheta);
        globalTheta = currentTheta;

        pros::delay(10);
    }
}
