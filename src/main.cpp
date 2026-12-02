#include "main.h"
#include "pros/misc.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup leftDrive({14, -15, 16, -17, 18});
pros::MotorGroup rightDrive({-4, 5, -6, 7, -8});
pros::Motor claw(-1);
pros::MotorGroup lift({-2, 3});

bool driveDisabled = false;

int slew(int current, int target, int step = 8) {
  target = std::clamp(target, -127, 127);
  if (target > current + step)
    return current + step;
  if (target < current - step)
    return current - step;
  return target;
}

int leftOut = 0, rightOut = 0;

void initialize() {
  pros::lcd::initialize();
  leftDrive.set_current_limit_all(1800);
  rightDrive.set_current_limit_all(1800);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}


void opcontrol() {
  lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
  claw.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

  while (true) {

    // Lift
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
      lift.move(127);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
      lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
      lift.move(-127);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
      lift.move(-70);
      pros::delay(300);
      lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
      lift.brake();
      /*       const auto startTime = pros::millis();
            while (lift.get_torque() < 0.3 && pros::millis() - startTime < 1000)
         { pros::delay(20);
            }
            claw.move(-127);
            lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
            lift.brake(); */
      // mlift.move_relative(1000, 127);
    } else {
      lift.brake();
    }

    //
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
      claw.move(127);
    } else if (master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_Y)) {
      claw.move(0);
      lift.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
      claw.move(-127);
    } else if (master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_B)) {
      claw.move_relative(1000, 127);
    }

    // Arcade drive with slew
    int dir = master.get_analog(ANALOG_LEFT_Y);
    int turn = master.get_analog(ANALOG_RIGHT_X);
    if (!driveDisabled) {
      leftOut = slew(leftOut, dir + turn);
      rightOut = slew(rightOut, dir - turn);
      leftDrive.move(leftOut);
      rightDrive.move(rightOut);
    } else {
      leftOut = rightOut = 0;
    }

    pros::delay(20);
  }
}