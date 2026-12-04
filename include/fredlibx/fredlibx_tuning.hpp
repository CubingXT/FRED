#ifndef FREDLIBX_TUNING_HPP
#define FREDLIBX_TUNING_HPP

namespace tuning {
    constexpr double VERT_OFFSET = 0; // TUNE PLS IN CLASS
    constexpr double HORIZ_OFFSET = 0; // ME TOOO
    
    constexpr double DRIVE_KP = 8.0;
    constexpr double DRIVE_KD = 20.0;
    constexpr double HEADING_HOLD_KP = 1.5;

    constexpr double TURN_KP = 2.2;
    constexpr double TURN_KD = 12.0;
}

#endif