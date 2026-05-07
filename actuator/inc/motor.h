#ifndef MY_CANDLE_LIBRARY_H
#define MY_CANDLE_LIBRARY_H
#include "MD.hpp"
#pragma once

#include <memory>
#include <string>
#include <future>
#include <vector>

// Forward declarations
namespace mab {
    class MD;
    class Candle;
}

namespace robotics_layer {

    // A clean struct for user-facing telemetry
    struct MotorStatus {
        bool isEnabled;
        float position;
        float velocity;
        std::vector<std::string> activeFlags; // Human-readable status flags
    };

    class Motor {
    public:
        Motor(int motorId, mab::Candle* busInstance);
        ~Motor();

        // 1. SETUP & STATE MANAGEMENT
        bool initialize();
        bool readyForAction();
        void stopAndDisable();

        // 2. SYNCHRONOUS CONTROL
        bool setTargetPosition(float position);
        float getPosition();

        // 3. ASYNCHRONOUS CONTROL
        std::future<bool> setTargetPositionAsync(float position);

        // 4. DIAGNOSTICS & TELEMETRY
        MotorStatus getStatus();
        void testLatency();

    private:
        int m_id;
        bool m_isEnabled;
        std::unique_ptr<mab::MD> m_driver;
    };

} // namespace robotics_layer
#endif // MY_CANDLE_LIBRARY_H
