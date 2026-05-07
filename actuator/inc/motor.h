#ifndef MY_CANDLE_LIBRARY_H
#define MY_CANDLE_LIBRARY_H
#include "MD.hpp"
#pragma once

#include <memory>
#include <string>
#include <future>
#include <vector>
/// @file motor.h
/// @brief Header file for Motor class, providing an interface for motor control using the MAB SDK.
/// @version 0.1
/// @date 2026-05-07
// Forward declarations
namespace mab {
    class MD;
    class Candle;
}
/// @brief The robotics_layer namespace encapsulates all classes and functions related to the motor control layer, providing a clean separation from other components of the system.
namespace robotics_layer {
    /// @brief A struct to represent the status of the motor, including whether it is enabled, its current position and velocity, and any active status flags. This struct is designed to provide a comprehensive overview of the motor's state for diagnostics and telemetry purposes.
    // A clean struct for user-facing telemetry
    struct MotorStatus {
        bool isEnabled;
        float position;
        float velocity;
        std::vector<std::string> activeFlags; // Human-readable status flags
    };
    /// @brief The Motor class provides a high-level interface for controlling a motor using the MAB SDK. It encapsulates the complexities of direct register manipulation and provides user-friendly methods for common motor operations such as initialization, control, and diagnostics.
    class Motor {
    public:
        /// @brief 
        /// @param motorId 
        /// @param busInstance 
        Motor(int motorId, mab::Candle* busInstance);
        /// @brief Destructor for the Motor class. Ensures that the motor is stopped and disabled before destruction to prevent any unintended behavior.
        ~Motor();

        // 1. SETUP & STATE MANAGEMENT
        /// @brief Initializes the motor by setting a timeout and checking communication with the device. Returns true if initialization is successful, false otherwise.
        /// @return bool indicating if initialization was successful
        bool initialize();
        /// @brief Checks if the motor is ready for action. Returns true if the motor is enabled and ready, false otherwise.
        /// @return bool indicating if the motor is ready for action
        bool readyForAction();
        /// @brief Stops the motor and disables it. This method checks if the motor is currently enabled before attempting to disable it, ensuring that it only performs actions when necessary.
        /// @return void
        void stopAndDisable();

        // 2. SYNCHRONOUS CONTROL
        /// @brief Sets the target position of the motor synchronously. Returns true if the operation is successful, false otherwise.
        /// @param position The desired target position for the motor.
        /// @return bool indicating if the operation was successful
        bool setTargetPosition(float position);
        /// @brief Retrieves the current position of the motor. The SDK returns a std::pair<float, Error_t>, and this method extracts and returns just the float value representing the position.
        /// @return The current position of the motor.
        float getPosition();

        // 3. ASYNCHRONOUS CONTROL
        /// @brief Sets the target position of the motor asynchronously. This method wraps the MAB SDK's asynchronous functionality, returning a std::future<bool> that indicates whether the operation was successful.
        /// @param position The desired target position for the motor.
        /// @return std::future<bool> indicating if the operation was successful    
        std::future<bool> setTargetPositionAsync(float position);

        // 4. DIAGNOSTICS & TELEMETRY
        /// @brief Retrieves the current status of the motor, including whether it is enabled, its position, velocity, and any active status flags. This method reads the quick status register directly into the driver's internal buffer and decodes it using the MDStatus structure to provide a comprehensive status report.
        /// @return MotorStatus struct containing the current status of the motor
        MotorStatus getStatus();
        /// @brief  Tests the latency of the motor control system. This method calls the corresponding testLatency function in the MAB SDK, which is defined to return void. It serves as a diagnostic tool to measure and report latency in motor control operations.
        /// @return void
        void testLatency();

    private:
        /// @brief Unique identifier for the motor, used for communication and control purposes.
        int m_id;
        /// @brief Flag to indicate whether the motor is currently enabled. This is used to manage the state of the motor and ensure that operations are only performed when appropriate.
        bool m_isEnabled;
        /// @brief A unique pointer to the MAB SDK's MD class, which provides the underlying functionality for motor control. This allows the Motor class to manage the lifecycle of the MD instance and abstract away the complexities of direct interaction with the SDK.
        std::unique_ptr<mab::MD> m_driver;
    };

} // namespace robotics_layer
#endif // MY_CANDLE_LIBRARY_H
