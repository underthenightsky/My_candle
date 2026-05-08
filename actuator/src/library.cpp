/**
 * @file library.cpp    
 * @author your name (you@domain.com)
 * @brief cpp file for Motor class implementation, utilizing MAB SDK for motor control
 * @version 0.1
 * @date 2026-05-07
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "../inc/motor.h"
#include <iostream>



// Note the updated .hpp extensions based on the MAB SDK files
#include "MD.hpp"
#include "candle.hpp"
#include "MDStatus.hpp"
#include "logger.hpp"


/// @brief The Motor class provides a high-level interface for controlling a motor using the MAB SDK.
 /* The Motor class serves as a high-level abstraction for controlling a motor using the MAB SDK.
 * It encapsulates the complexities of direct register manipulation and provides a user-friendly
 * interface for common motor operations such as initialization, control, and diagnostics.
 * 
 * Key Features:
 * - Initialization and state management with error handling based on MAB's Error_t enum.
 * - Synchronous control methods for setting target position and retrieving current position.
 * - Asynchronous control using std::future for non-blocking operations.
 * - Diagnostics and telemetry retrieval, including status flag decoding from the MDStatus structure.
 * 
 * This implementation assumes that the underlying MAB SDK functions are correctly defined and that
 * the necessary headers are included. The Motor class is designed to be easily integrated into
 * larger robotics applications while abstracting away the low-level details of motor control.
 */
/// @brief Include necessary headers from the MAB SDK and standard library
/// Note: The actual paths may need to be adjusted based on the project structure and SDK organization
 #include <MD.hpp>
namespace robotics_layer {
/// @brief Constructor for the Motor class. Initializes the motor driver with the given motor ID and bus instance.
/// @param motorId Unique identifier for the motor, used for communication and control purposes.
/// @param busInstance Pointer to the Candle instance used for communication with the motor driver.
Motor::Motor(int motorId, mab::Candle* busInstance)
    : m_id(motorId), m_isEnabled(false)
{
    m_driver = std::make_unique<mab::MD>(m_id, busInstance);
    // Note: Assuming Logger has static methods based on the header, otherwise use standard logging
}
/// @brief Destructor for the Motor class. Ensures that the motor is stopped and disabled before destruction to prevent any unintended behavior.
/// @return void
Motor::~Motor() {
    stopAndDisable();
}

// =========================================================================
// 1. SETUP & STATE MANAGEMENT
// =========================================================================
/// @brief Initializes the motor by setting a timeout and checking communication with the device. Returns true if initialization is successful, false otherwise.
/// @return bool indicating if initialization was successful
bool Motor::initialize() {
    if (!m_driver) return false;

    // Timeout is an std::optional<u32> in the SDK
    m_driver->m_timeout = 2;

    // Evaluate the specific MAB Error_t enum
    return m_driver->init() == mab::MD::Error_t::OK;
}
/// @brief Zero out the position of the encoder. This method calls the corresponding zero function in the MAB SDK, which is defined to return an Error_t. It returns true if the operation was successful (i.e., if the result is OK), and false otherwise.
/// @return bool indicating if the operation was successful
bool Motor::zero() {
    if (!m_driver) return false;
    return m_driver->zero() == mab::MD::Error_t::OK;
}
/// @brief Checks if the motor is ready for action. Returns true if the motor is enabled and ready, false otherwise.
/// @return bool indicating if the motor is ready for action
bool Motor::readyForAction(std::string * workingMode) {
    m_driver->zero();
    std::string mode_str = *workingMode;
    // Using the specific MAB enum for motion mode
    m_driver->setMotionMode(mode_str == "position" ? mab::MdMode_E::POSITION_PID :
                             mode_str == "velocity" ? mab::MdMode_E::VELOCITY_PID :
                             mode_str == "impedance" ? mab::MdMode_E::IMPEDANCE :
                             mab::MdMode_E::IDLE);
    if (m_driver->enable() == mab::MD::Error_t::OK) {
        m_isEnabled = true;
        return true;
    }
    return false;
}
/// @brief Stops the motor and disables it. This method checks if the motor is currently enabled before attempting to disable it, ensuring that it only performs actions when necessary.
/// @return void
void Motor::stopAndDisable() {
    if (m_isEnabled && m_driver) {
        m_driver->disable();
        m_isEnabled = false;
    }
}

// =========================================================================
// 2. SYNCHRONOUS CONTROL
// =========================================================================
/// @brief Sets the target position of the motor synchronously. Returns true if the operation is successful, false otherwise.
/// @param position The desired target position for the motor.
/// @return bool indicating if the operation was successful
bool Motor::setTargetPosition(float position) {
    return m_driver->setTargetPosition(position) == mab::MD::Error_t::OK;
}
/// @brief Retrieves the current position of the motor. The SDK returns a std::pair<float, Error_t>, and this method extracts and returns just the float value representing the position.
/// @return The current position of the motor.
float Motor::getPosition() {
    // The SDK returns std::pair<float, Error_t>. We extract the float (.first).
    return m_driver->getPosition().first;
}
bool Motor::blink() {
  auto result = m_driver->blink();
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Blink Failed";
        return false;
    }
   cout <<"Blink Successful";
    return true;
}

bool Motor::reset() {
   auto result = m_driver->reset();
    if (result != mab::MD::Error_t::OK)
    {

        cout<<"Driver Reset Unsuccessful";
        return false;
    }
    cout<<"Driver Reset Successful";
    return true;
}
    bool Motor::clearErrors() {

    auto result = m_driver->clearErrors();
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Failed to clear driver Errors";
        return false;
    }
    cout<<"Driver errors are cleared";
    return true;
}
    bool Motor::save() {
    auto result = m_driver->save();
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Failed to save";
        return false;
    }
    cout<<"Saved Successfully";
    return true;
}

    bool Motor::setCurrentLimit(float currentLimit) {
    auto result = m_driver->setCurrentLimit(currentLimit);
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Failed to set current limit";
        return false;
    }
    cout<<"Successfully set current limit";
    return true;
    }

    bool Motor::setTorqueBandwidth(u16 torqueBandwidth) {
    auto result = m_driver->setTorqueBandwidth(torqueBandwidth);
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Failed to set torque bandwidth ";
        return false;
    }
    cout<<"Successfully set torque bandwidth";
    return true;
    }
    bool Motor::setMotionMode(std::string * actionMode) {
    mab::mdMode_E mabActionMode= *actionMode;
    auto result = m_driver->setMotionMode(mabActionMode);
    if (result != mab::MD::Error_t::OK)
    {
        cout<<"Failed to set Action Mode ";
        return false;
    }
    cout<<"Successfully set Action Mode";
    return true;

}

    // =========================================================================
// 3. ASYNCHRONOUS CONTROL
// =========================================================================
/// @brief Sets the target position of the motor asynchronously. This method wraps the MAB SDK's asynchronous functionality, returning a std::future<bool> that indicates whether the operation was successful.
/// @param position The desired target position for the motor.
/// @return std::future<bool> indicating if the operation was successful
std::future<bool> Motor::setTargetPositionAsync(float position) {
    // We wrap the MAB SDK's future<Error_t> into a cleaner future<bool>
    // so the end-user doesn't have to include or understand MD::Error_t.

    return std::async(std::launch::deferred, [this, position]() {
        // We use the driver's internal register buffer (m_mdRegisters)
        // Note: Assuming 'targetPosition' is the register name in MDRegisters_S
        auto rawFuture = m_driver->writeRegistersAsync(
            m_driver->m_mdRegisters.targetPosition = position
        );

        return rawFuture.get() == mab::MD::Error_t::OK;
    });
}

// =========================================================================
// 4. DIAGNOSTICS & TELEMETRY
// =========================================================================
/// @brief Retrieves the current status of the motor, including whether it is enabled, its position, velocity, and any active status flags. This method reads the quick status register directly into the driver's internal buffer and decodes it using the MDStatus structure to provide a comprehensive status report.
/// @return MotorStatus struct containing the current status of the motor
MotorStatus Motor::getStatus() {
    MotorStatus status;
    status.isEnabled = m_isEnabled;
    status.position = m_driver->getPosition().first;
    status.velocity = m_driver->getVelocity().first;

    // Read the quick status register directly into the driver's internal buffer
    if (m_driver->readRegisters(m_driver->m_mdRegisters.quickStatus) == mab::MD::Error_t::OK) {
        mab::MDStatus statuses;

        // Use the decoder to populate the statuses map
        mab::MDStatus::decode(m_driver->m_mdRegisters.quickStatus.value, statuses.quickStatus);

        // Iterate through the map and push human-readable names of active flags
        for (const auto& [bit, stat] : statuses.quickStatus) {
            if (stat.isSet()) {
                status.activeFlags.push_back(stat.name);
            }
        }
    }

    return status;
}
/// @brief Tests the latency of the motor control system. This method calls the corresponding testLatency function in the MAB SDK, which is defined to return void. It serves as a diagnostic tool to measure and report latency in motor control operations.
/// @return void
void Motor::testLatency() {
    // The SDK defines this as returning void
    m_driver->testLatency();
}

} // namespace robotics_layer