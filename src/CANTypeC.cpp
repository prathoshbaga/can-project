#include "CANTypeC.hpp"

CANTypeC::CANTypeC() noexcept:
    CANInterfaceBase(){}


bool CANTypeC::initializeHardware(){
    // Add actual logic here.
    return true;
}

bool CANTypeC::setBaudrateHardware(CANBaudrate baudrate){
    //Add actual logic here.
    return true;
}

bool CANTypeC::setStateHardware(CANState state){
    //Add actual logic here.
    return true;
}

// Hardware specific sending
bool CANTypeC::sendMessageHardware(const uint8_t* message, uint8_t length){

    // In real hardware: write to CAN controller
    // ... write data ...
    
    return true;
}

bool CANTypeC::handleMessage() {
    CANMessage receivedMsg;

    // Check hardware for messages
    // Now filling dummy data
    receivedMsg.id = 0x500;
    receivedMsg.length = 2;
    receivedMsg.data[0] = 1;
    receivedMsg.data[1] = 30;

    dispatchReceivedMessage(receivedMsg);
    return true;
}