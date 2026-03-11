#pragma once

#include "CANInterfaceBase.hpp"

class CANTypeE: public CANInterfaceBase{
    public:
    explicit CANTypeE() noexcept;


    private:
    virtual bool initializeHardware() override;
    virtual bool setBaudrateHardware(CANBaudrate) override;
    virtual bool setStateHardware(CANState) override;
    virtual bool sendMessageHardware(const uint8_t* message, const uint8_t length) override; 
    virtual bool handleMessage() override;
};