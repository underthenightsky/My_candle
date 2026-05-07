//
// Created by joseph on 5/7/26.
//

#include <iostream>
#include <vector>
#include "candle.hpp"   // From MAB SDK
#include "inc/motor.h"      // Your class header

int main() {
    // 1. Initialize the Hardware Bus (Candle)
    // Adjust the path to your specific USB device or serial port
    auto candle = mab::attachCandle(mab::CANdleDatarate_E::CAN_DATARATE_1M,
                                    mab::candleTypes::busTypes_t::USB);

   auto motor =  robotics_layer::Motor(12,candle);

    return 0;
}
