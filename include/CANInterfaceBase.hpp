#pragma once

#include "IAbstractCANHardwareBase.hpp"
#include <stdint.h>
#include <CANTypes.hpp>

class CANInterfaceBase: public IAbstractCANHardwareBase{
    public:
        explicit CANInterfaceBase() noexcept;

        CANResult initialize();
        CANResult setBaudrate(CANBaudrate baudrate);
        CANResult setState(CANState state);
        CANResult sendMessage(const CANMessage& message);
        CANState getState(){ return m_state; }
        void registerReceiveCallback(ReceiveCallback callback);

        // Purely for demo purpose
        void processReceivedMessages();
    
    protected:
        void dispatchReceivedMessage(const CANMessage&);


    private:
        bool m_isInitialized;
        CANState m_state;
        CANBaudrate m_baudrate;
        ReceiveCallback m_receiveCallback;

        virtual bool handleMessage() = 0;
};