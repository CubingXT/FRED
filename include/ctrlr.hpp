#ifndef CTRLR_HPP
#define CTRLR_HPP

#include "api.h"

namespace ctrlr {

    using Analog = pros::controller_analog_e_t;
    using Digital = pros::controller_digital_e_t;

    // Joysticks

    constexpr Analog RS_X = Analog::E_CONTROLLER_ANALOG_RIGHT_X;
    constexpr Analog RS_Y = Analog::E_CONTROLLER_ANALOG_RIGHT_Y;
    constexpr Analog LS_X = Analog::E_CONTROLLER_ANALOG_LEFT_X;
    constexpr Analog LS_Y = Analog::E_CONTROLLER_ANALOG_LEFT_Y;
    
    // Triggers

    constexpr Digital R1 = Digital::E_CONTROLLER_DIGITAL_R1;
    constexpr Digital R2 = Digital::E_CONTROLLER_DIGITAL_R2;
    constexpr Digital L1 = Digital::E_CONTROLLER_DIGITAL_L1;
    constexpr Digital L2 = Digital::E_CONTROLLER_DIGITAL_L2;

    // D-Pad

    constexpr Digital UP = Digital::E_CONTROLLER_DIGITAL_UP;
    constexpr Digital DOWN = Digital::E_CONTROLLER_DIGITAL_DOWN;
    constexpr Digital LEFT = Digital::E_CONTROLLER_DIGITAL_LEFT;
    constexpr Digital RIGHT = Digital::E_CONTROLLER_DIGITAL_RIGHT;

    // Face buttons
    
    constexpr Digital A = Digital::E_CONTROLLER_DIGITAL_A;
    constexpr Digital B = Digital::E_CONTROLLER_DIGITAL_B;
    constexpr Digital X = Digital::E_CONTROLLER_DIGITAL_X;
    constexpr Digital Y = Digital::E_CONTROLLER_DIGITAL_Y;

    // Helper functions

    bool pressed(Digital button);
    bool pressing(Digital button);
    int getStick(Analog axis);
    int print(std::uint8_t line, std::uint8_t col, const std::string &str);
    int clear();
}

#endif