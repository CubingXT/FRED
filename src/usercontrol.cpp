#include "main.h"

// User control
void opcontrol() {
	while (true) {
		fred::updateDrive();
		fred::updateClaw();
		fred::updateArm();
		pros::delay(20);
	}
}
