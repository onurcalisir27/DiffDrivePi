
#include "DiffDrivePi.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>

int main() {
    std::cout << "=== DiffDrivePi Encoder Test ===" << std::endl;
    std::cout << "Lift your robot and manually rotate wheels to test encoders" << std::endl;
    std::cout << "Press Ctrl+C to exit" << std::endl << std::endl;

    // Create controller instance
    DiffDrivePi robot(false); // Enable verbose debugging

    // Create your custom config with your actual pin assignments
    DiffDrivePi::RobotConfig test_config = DiffDrivePi::getDefaultConfig();
    
    // TODO: Update these with YOUR actual pin assignments!
    // Example - adjust these to match your wiring:
    test_config.encoders[0] = {23, 24, 1920, 0.205};    // Left Front
    test_config.encoders[1] = {25, 8, 1920, 0.205};     // Left Back  
    test_config.encoders[2] = {17, 4,  1920, 0.205};     // Right Front
    test_config.encoders[3] = {22, 27, 1920, 0.205};    // Right Back

    // Initialize robot (this will setup encoders)
    if (!robot.initialize(test_config)) {
        std::cerr << "Failed to initialize robot!" << std::endl;
        std::cerr << "Make sure pigpiod daemon is running: sudo pigpiod" << std::endl;
        return -1;
    }

    std::cout << "Encoders initialized successfully!" << std::endl;
    std::cout << "Now manually rotate your wheels and watch the counts..." << std::endl << std::endl;

    // Reset all encoder counts to start from zero
    robot.resetEncoderCounts(DiffDrivePi::Encoder::LEFT_FRONT);
    robot.resetEncoderCounts(DiffDrivePi::Encoder::LEFT_BACK);
    robot.resetEncoderCounts(DiffDrivePi::Encoder::RIGHT_FRONT);
    robot.resetEncoderCounts(DiffDrivePi::Encoder::RIGHT_BACK);

    // Store previous counts for velocity calculation
    std::array<int32_t, 4> prev_counts = {0, 0, 0, 0};
    auto prev_time = std::chrono::steady_clock::now();

    // Main test loop
    while (true) {
        auto current_time = std::chrono::steady_clock::now();
        auto dt = std::chrono::duration<double>(current_time - prev_time);
        
        // Read current encoder counts
        int32_t lf_count = robot.getEncoderCounter(DiffDrivePi::Encoder::LEFT_FRONT);
        int32_t lb_count = robot.getEncoderCounter(DiffDrivePi::Encoder::LEFT_BACK);
        int32_t rf_count = robot.getEncoderCounter(DiffDrivePi::Encoder::RIGHT_FRONT);
        int32_t rb_count = robot.getEncoderCounter(DiffDrivePi::Encoder::RIGHT_BACK);

        // Calculate distances
        double lf_distance = robot.getDistance(DiffDrivePi::Encoder::LEFT_FRONT);
        double lb_distance = robot.getDistance(DiffDrivePi::Encoder::LEFT_BACK);
        double rf_distance = robot.getDistance(DiffDrivePi::Encoder::RIGHT_FRONT);
        double rb_distance = robot.getDistance(DiffDrivePi::Encoder::RIGHT_BACK);

        // Calculate velocities (if enough time has passed)
        double lf_velocity = 0.0, lb_velocity = 0.0, rf_velocity = 0.0, rb_velocity = 0.0;
        if (dt.count() > 0.1) { // Only calculate if 100ms have passed
            lf_velocity = robot.getVelocity(DiffDrivePi::Encoder::LEFT_FRONT, prev_counts[0], dt);
            lb_velocity = robot.getVelocity(DiffDrivePi::Encoder::LEFT_BACK, prev_counts[1], dt);
            rf_velocity = robot.getVelocity(DiffDrivePi::Encoder::RIGHT_FRONT, prev_counts[2], dt);
            rb_velocity = robot.getVelocity(DiffDrivePi::Encoder::RIGHT_BACK, prev_counts[3], dt);
            
            // Store current counts for next iteration
            prev_counts[0] = lf_count;
            prev_counts[1] = lb_count;
            prev_counts[2] = rf_count;
            prev_counts[3] = rb_count;
            prev_time = current_time;
        }

        // Clear screen and display results
        system("clear"); // Use "cls" on Windows
        
        std::cout << "=== ENCODER READINGS ===" << std::endl;
        std::cout << std::fixed << std::setprecision(3);
        
        std::cout << "\nCounts:" << std::endl;
        std::cout << "  LF: " << std::setw(8) << lf_count 
                  << "  LB: " << std::setw(8) << lb_count << std::endl;
        std::cout << "  RF: " << std::setw(8) << rf_count 
                  << "  RB: " << std::setw(8) << rb_count << std::endl;

        std::cout << "\nDistance (meters):" << std::endl;
        std::cout << "  LF: " << std::setw(8) << lf_distance 
                  << "  LB: " << std::setw(8) << lb_distance << std::endl;
        std::cout << "  RF: " << std::setw(8) << rf_distance 
                  << "  RB: " << std::setw(8) << rb_distance << std::endl;

        std::cout << "\nVelocity (m/s):" << std::endl;
        std::cout << "  LF: " << std::setw(8) << lf_velocity 
                  << "  LB: " << std::setw(8) << lb_velocity << std::endl;
        std::cout << "  RF: " << std::setw(8) << rf_velocity 
                  << "  RB: " << std::setw(8) << rb_velocity << std::endl;

        std::cout << "\n--- Test Instructions ---" << std::endl;
        std::cout << "1. Rotate LEFT wheels forward  -> LF/LB counts should INCREASE" << std::endl;
        std::cout << "2. Rotate RIGHT wheels forward -> RF/RB counts should INCREASE" << std::endl;
        std::cout << "3. Rotate wheels backward      -> counts should DECREASE" << std::endl;
        std::cout << "4. Check that front/back wheels on same side give similar readings" << std::endl;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    return 0;
}
