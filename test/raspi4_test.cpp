#include "DiffDrivePi.hpp"
#include <iostream>
#include <pigpiod_if2.h>

int main(){

    // Start the controller
    DiffDrivePi controller(true);

    // Use the default config
    auto config = controller.getDefaultConfig();
   // config.motors[1].pinForward = 5;
   // config.motors[1].pinReverse = 6;
    config.motors[0].pwm_freq = 1000;
    config.motors[1].pwm_freq = 1000;

    // Initialize the robot

    if(!controller.initialize(config)){
        return -1;
    }
    /*
    // Test Indivual Motors forward
    std::cout << "Left Moving Forward" << std::endl;
    controller.setMotorVel(DiffDrivePi::Motor::LEFT, 0.8f);
    time_sleep(3.0);

    controller.Stop();

    std::cout << "Right Moving Forward" << std::endl;
    controller.setMotorVel(DiffDrivePi::Motor::RIGHT, 0.8f);
    time_sleep(3.0);

    //controller.Stop();
*/
    // Test DiffDriveControl forward
    std::cout << "Moving Forward" << std::endl;
    controller.DiffDriveControl(0.8f, 0.8f);
    time_sleep(5.0);

    controller.Stop();

/*
    // Test DiffDriveControl forward
    std::cout << "Moving Reverse" << std::endl;
    controller.DiffDriveControl(-0.3f, -0.3f);
    time_sleep(5.0);

    controller.Stop();
*/
    // // Test DiffDriveControl right
    // std::cout << "Moving Left" << std::endl;
    // controller.DiffDriveControl(0.6f, 0.2f);
    // time_sleep(5.0);

    // controller.Stop();

    controller.shutdown();

    return 0;
}
