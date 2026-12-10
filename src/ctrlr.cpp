#include "main.h"

bool ctrlr::pressed(Digital button) { 
    return master.get_digital_new_press(button); 
}

bool ctrlr::pressing(Digital button) {
    return master.get_digital(button); 
} 
int ctrlr::getStick(Analog axis) {
    return master.get_analog(axis);  
} 

int ctrlr::print(std::uint8_t line, std::uint8_t col, const std::string &str) {
    return master.set_text(line, col, str); 
} 

int ctrlr::clear() {
    return master.clear(); 
} 
