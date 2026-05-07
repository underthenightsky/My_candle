#include "../inc/motor.h"
#include <iostream>



// Note the updated .hpp extensions based on the MAB SDK files
#include "MD.hpp"
#include "candle.hpp"
#include "MDStatus.hpp"
#include "logger.hpp"

namespace robotics_layer {

Motor::Motor(int motorId, mab::Candle* busInstance)
    : m_id(motorId), m_isEnabled(false)
{
    m_driver = std::make_unique<mab::MD>(m_id, busInstance);
    // Note: Assuming Logger has static methods based on the header, otherwise use standard logging
}

Motor::~Motor() {
    stopAndDisable();
}

// =========================================================================
// 1. SETUP & STATE MANAGEMENT
// =========================================================================

bool Motor::initialize() {
    if (!m_driver) return false;

    // Timeout is an std::optional<u32> in the SDK
    m_driver->m_timeout = 2;

    // Evaluate the specific MAB Error_t enum
    return m_driver->init() == mab::MD::Error_t::OK;
}

bool Motor::readyForAction() {
    m_driver->zero();

    // Using the specific MAB enum for motion mode
    m_driver->setMotionMode(mab::MdMode_E::IMPEDANCE);

    if (m_driver->enable() == mab::MD::Error_t::OK) {
        m_isEnabled = true;
        return true;
    }
    return false;
}

void Motor::stopAndDisable() {
    if (m_isEnabled && m_driver) {
        m_driver->disable();
        m_isEnabled = false;
    }
}

// =========================================================================
// 2. SYNCHRONOUS CONTROL
// =========================================================================

bool Motor::setTargetPosition(float position) {
    return m_driver->setTargetPosition(position) == mab::MD::Error_t::OK;
}

float Motor::getPosition() {
    // The SDK returns std::pair<float, Error_t>. We extract the float (.first).
    return m_driver->getPosition().first;
}

// =========================================================================
// 3. ASYNCHRONOUS CONTROL
// =========================================================================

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

void Motor::testLatency() {
    // The SDK defines this as returning void
    m_driver->testLatency();
}

} // namespace robotics_layer