#ifndef FREDLIBX_TUNING_HPP
#define FREDLIBX_TUNING_HPP

namespace tuning {

    constexpr double VERT_OFFSET = 5.0;   // Do not change. Physical measurement.
    constexpr double HORIZ_OFFSET = 5.0;  // Do not change. Physical measurement.
    
    constexpr double DRIVE_KP = 4.0;
    constexpr double DRIVE_KD = 18.0;
    constexpr double HEADING_HOLD_KP = 2.0;

    constexpr double TURN_KP = 2.2;
    constexpr double TURN_KD = 6.0;

}

#endif