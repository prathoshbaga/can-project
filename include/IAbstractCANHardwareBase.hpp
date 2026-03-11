#pragma once

#include "CANTypes.hpp"

class IAbstractCANHardwareBase{
    public:
    explicit IAbstractCANHardwareBase() noexcept = default;

    protected:
    virtual bool initializeHardware() = 0; // Method to initialize hardware specific details
    virtual bool setBaudrateHardware(CANBaudrate) = 0; // Method to set baudrate specific to hardware
    virtual bool setStateHardware(CANState) = 0; // Method to set state specific to hardware
    virtual bool sendMessageHardware(const uint8_t* message, uint8_t length) = 0; // Method to send messages hardware specific

};