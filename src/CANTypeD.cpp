#include "CANTypeD.hpp"

CANTypeD::CANTypeD() noexcept:
    CANInterfaceBase(){}


bool CANTypeD::initializeHardware(){
    // Add actual logic here.
    return true;
}

bool CANTypeD::setBaudrateHardware(CANBaudrate baudrate){
    //Add actual logic here.
    return true;
}

bool CANTypeD::setStateHardware(CANState state){
    //Add actual logic here.
    return true;
}

// Hardware specific sending
bool CANTypeD::sendMessageHardware(const uint8_t* message, uint8_t length){

    // In real hardware: write to CAN controller
    // ... write data ...
    
    return true;
}

bool CANTypeD::reset(){
    return true ? setState(CANState::Passive) == CANResult::Success: false;
}

bool CANTypeD::handleMessage() {
    CANMessage receivedMsg;

    // Check hardware for messages
    // Now filling dummy data
    receivedMsg.id = 0x600;
    receivedMsg.length = 2;
    receivedMsg.data[0] = 1;
    receivedMsg.data[1] = 40;

    dispatchReceivedMessage(receivedMsg);
    return true;
}