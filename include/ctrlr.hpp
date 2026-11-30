#ifndef CTRLR_HPP
#define CTRLR_HPP
#include "api.h" // IWYU pragma: keep

/**
 * @namespace ctrlr
 * @brief A namespace containing all controls and helper functions for the controller for easy readability.
*/
namespace ctrlr {
    // Joysticks

    constexpr pros::controller_analog_e_t RS_X = pros::E_CONTROLLER_ANALOG_RIGHT_X;
    constexpr pros::controller_analog_e_t RS_Y = pros::E_CONTROLLER_ANALOG_RIGHT_Y;
    constexpr pros::controller_analog_e_t LS_X = pros::E_CONTROLLER_ANALOG_LEFT_X;
    constexpr pros::controller_analog_e_t LS_Y = pros::E_CONTROLLER_ANALOG_LEFT_Y;
    
    // Triggers

    constexpr pros::controller_digital_e_t R1 = pros::E_CONTROLLER_DIGITAL_R1;
    constexpr pros::controller_digital_e_t R2 = pros::E_CONTROLLER_DIGITAL_R2;
    constexpr pros::controller_digital_e_t L1 = pros::E_CONTROLLER_DIGITAL_L1;
    constexpr pros::controller_digital_e_t L2 = pros::E_CONTROLLER_DIGITAL_L2;

    // D-Pad

    constexpr pros::controller_digital_e_t UP = pros::E_CONTROLLER_DIGITAL_UP;
    constexpr pros::controller_digital_e_t DOWN = pros::E_CONTROLLER_DIGITAL_DOWN;
    constexpr pros::controller_digital_e_t LEFT = pros::E_CONTROLLER_DIGITAL_LEFT;
    constexpr pros::controller_digital_e_t RIGHT = pros::E_CONTROLLER_DIGITAL_RIGHT;

    // Face buttons
    
    constexpr pros::controller_digital_e_t A = pros::E_CONTROLLER_DIGITAL_A;
    constexpr pros::controller_digital_e_t B = pros::E_CONTROLLER_DIGITAL_B;
    constexpr pros::controller_digital_e_t X = pros::E_CONTROLLER_DIGITAL_X;
    constexpr pros::controller_digital_e_t Y = pros::E_CONTROLLER_DIGITAL_Y;

    // Helper functions

    // Runs callback when detects that button was pressed
    bool pressed(pros::controller_digital_e_t button);
    bool pressing(pros::controller_digital_e_t button);
    int getStick(pros::controller_analog_e_t axis);
    int print(std::uint8_t line, std::uint8_t col, const std::string &str);
    int clear();
}

#endif