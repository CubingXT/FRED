#include "ctrlr.hpp"
#include "devices.h"

bool ctrlr::pressed(pros::controller_digital_e_t button) {
    return master.get_digital_new_press(button);
}

bool ctrlr::pressing(pros::controller_digital_e_t button) {
    return master.get_digital(button); 
} 

int ctrlr::getStick(pros::controller_analog_e_t axis) { 
    return master.get_analog(axis); 
} 

int ctrlr::print(std::uint8_t line, std::uint8_t col, const std::string &str) { 
    return master.set_text(line, col, str); 
} 
int ctrlr::clear() {
    return master.clear(); 
} 