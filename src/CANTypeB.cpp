#include "CANTypeB.hpp"

CANTypeB::CANTypeB() noexcept:
    CANInterfaceBase(){}


bool CANTypeB::initializeHardware(){
    // Add actual logic here.
    return true;
}

bool CANTypeB::setBaudrateHardware(CANBaudrate baudrate){
    //Add actual logic here.
    return true;
}

bool CANTypeB::setStateHardware(CANState state){
    //Add actual logic here.
    return true;
}

// Hardware specific sending
bool CANTypeB::sendMessageHardware(const uint8_t* message, uint8_t length){

    // In real hardware: write to CAN controller
    // ... write data ...
    
    return true;
}

void CANTypeB::reset(){
    auto result = setState(CANState::Passive);
}


bool CANTypeB::handleMessage() {
    CANMessage receivedMsg;

    // Check hardware for messages
    // Now filling dummy data
    receivedMsg.id = 0x400;
    receivedMsg.length = 2;
    receivedMsg.data[0] = 1;
    receivedMsg.data[1] = 20;

    dispatchReceivedMessage(receivedMsg);
    return true;
}