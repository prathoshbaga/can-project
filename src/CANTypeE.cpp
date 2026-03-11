#include "CANTypeE.hpp"

CANTypeE::CANTypeE() noexcept:
    CANInterfaceBase(){}


bool CANTypeE::initializeHardware(){
    // Add actual logic here.
    return true;
}

bool CANTypeE::setBaudrateHardware(CANBaudrate baudrate){
    //Add actual logic here.
    return true;
}

bool CANTypeE::setStateHardware(CANState state){
    //Add actual logic here.
    return true;
}

// Hardware specific sending
bool CANTypeE::sendMessageHardware(const uint8_t* message, uint8_t length){

    // In real hardware: write to CAN controller
    // ... write data ...
    
    return true;
}


bool CANTypeE::handleMessage() {
    CANMessage receivedMsg;

    // Check hardware for messages
    // Now filling dummy data
    receivedMsg.id = 0x700;
    receivedMsg.length = 2;
    receivedMsg.data[0] = 1;
    receivedMsg.data[1] = 50;

    dispatchReceivedMessage(receivedMsg);
    return true;
}