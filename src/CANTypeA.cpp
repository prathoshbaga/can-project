#include "CANTypeA.hpp"


CANTypeA::CANTypeA() noexcept:
    CANInterfaceBase(){}


// Hardware specific implementation
bool CANTypeA::initializeHardware(){
    // Add actual logic here.
    return true;
}

bool CANTypeA::setBaudrateHardware(CANBaudrate baudrate){
    //Add actual logic here.
    return true;
}

bool CANTypeA::setStateHardware(CANState state){
    //Add actual logic here.
    return true;
}

// Hardware specific sending
bool CANTypeA::sendMessageHardware(const uint8_t* message, uint8_t length){

    // In real hardware: write to CAN controller
    // ... write data ...

    return true;
}


bool CANTypeA::handleMessage() {
    CANMessage receivedMsg;

    // Check hardware for messages
    // Now filling dummy data
    receivedMsg.id = 0x300;
    receivedMsg.length = 2;
    receivedMsg.data[0] = 1;
    receivedMsg.data[1] = 10;

    dispatchReceivedMessage(receivedMsg);
    return true;
}