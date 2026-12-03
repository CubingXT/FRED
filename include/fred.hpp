#ifndef FRED_HPP
#define FRED_HPP

#include "devices.hpp"

/**
 * @namespace fred
 * @brief Holds all functions and constant expressions that operate directly on the bot
 */

namespace fred {
    void updateDrive();
    void updateClaw();
    void updateArm();

    inline void openClaw() { claw.set_value(true); }
    inline void closeClaw() { claw.set_value(false); }
}

#endif