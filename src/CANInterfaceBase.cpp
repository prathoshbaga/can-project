#include "CANInterfaceBase.hpp"

CANInterfaceBase::CANInterfaceBase() noexcept:
        m_isInitialized(false), m_state(CANState::Passive), m_baudrate(CANBaudrate::BAUD_125K){ }


CANResult CANInterfaceBase::initialize(){
    if(initializeHardware()){
        setState(CANState::Active);
        m_isInitialized = true;
        return CANResult::Success;
    }

    return CANResult::ErrorNotInitialized;
}

CANResult CANInterfaceBase::setBaudrate(CANBaudrate baudrate){
    if(!setBaudrateHardware(baudrate)){
        return CANResult::ErrorBaudrateNotSet;
    }

    m_baudrate = baudrate;
    return CANResult::Success;
}

CANResult CANInterfaceBase::setState(CANState state){
    if(!setStateHardware(state)){
        return CANResult::ErrorStateSetFailed;
    }

    m_state = state;
    return CANResult::Success;
}

void CANInterfaceBase::registerReceiveCallback(ReceiveCallback callback) {
    m_receiveCallback = callback;
}


CANResult CANInterfaceBase::sendMessage(const CANMessage& message) {
    if (!m_isInitialized) {
        return CANResult::ErrorNotInitialized;
    }
    
    if (m_state != CANState::Active) {
        return CANResult::ErrorHardwareFailure;
    }
    
    if (message.length > 8) {
        return CANResult::ErrorInvalidParameter;
    }

    if (!sendMessageHardware(message.data, message.length)) {
        return CANResult::ErrorTransmitFailed;
    }

    return CANResult::Success;  
}


void CANInterfaceBase::dispatchReceivedMessage(const CANMessage& message) {
    if (!m_receiveCallback) {
        return;
    }
    
    // Invoke the registered callback with the received message
    m_receiveCallback(message, CANResult::Success);
}


void CANInterfaceBase::processReceivedMessages(){
    if (!m_isInitialized) {
        return;
    }
    
    // Call hardware-specific handler to check for messages
    handleMessage();
}