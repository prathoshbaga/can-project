#include "CANTypeA.hpp"
#include "CANTypeB.hpp"
#include <iostream>
#include <iomanip>


void printSeparator() {
    std::cout << "\n" << std::string(70, '=') << "\n\n";
}


void example1_BasicSendReceive() {
    // std::cout << "EXAMPLE 1: Basic Send and Receive with Callbacks\n";
    printSeparator();
    
    // Create two CAN nodes
    CANTypeA node1;
    CANTypeB node2;
    
    // Initialize both nodes
    std::cout << "Initializing nodes...\n";
    node1.initialize();
    node1.setBaudrate(CANBaudrate::BAUD_500K);
    node1.setState(CANState::Active);
    
    
    node2.initialize();
    node2.setBaudrate(CANBaudrate::BAUD_500K);
    node2.setState(CANState::Active);
    
    printSeparator();
    
    // Register callbacks for receiving messages
    std::cout << "Registering receive callbacks...\n\n";
    
    int node1_received = 0;
    node1.registerReceiveCallback([&](const CANMessage& msg, CANResult result) {
        if (result == CANResult::Success) {
            node1_received++;
            std::cout << "  [NODE 1 CALLBACK] Received message!\n";
            std::cout << "    - ID: 0x" << std::hex << msg.id << std::dec << "\n";
            std::cout << "    - Length: " << (int)msg.length << "\n";
            std::cout << "    - Data: ";
            for (int i = 0; i < msg.length; i++) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') 
                          << (int)msg.data[i] << " ";
            }
            std::cout << std::dec << "\n\n";
        }
    });

    int node2_received = 0;
    node2.registerReceiveCallback([&](const CANMessage& msg, CANResult result) {
        if (result == CANResult::Success) {
            node2_received++;
            std::cout << "  [NODE 2 CALLBACK] Received message!\n";
            std::cout << "    - ID: 0x" << std::hex << msg.id << std::dec << "\n";
            std::cout << "    - Length: " << (int)msg.length << "\n";
            std::cout << "    - Data: ";
            for (int i = 0; i < msg.length; i++) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') 
                          << (int)msg.data[i] << " ";
            }
            std::cout << std::dec << "\n\n";
        }
    });
    
    printSeparator();
    
    // Node 1 sends a message
    std::cout << "Node 1 sending message to bus...\n";
    CANMessage msg1;
    msg1.id = 0x100;
    msg1.length = 8;
    for (int i = 0; i < 8; i++) {
        msg1.data[i] = 0x10 + i;
    }
    
    CANResult result = node1.sendMessage(msg1);
    if (result == CANResult::Success)
        std::cout << "[NODE 1]Message sent successfully\n\n";

    
    // Process messages on Node 2
    std::cout << "Node 2 checking for messages...\n";
    node2.processReceivedMessages();
    
    printSeparator();
    
    // Node 2 sends a message back
    std::cout << "Node 2 sending response message...\n";
    CANMessage msg2;
    msg2.id = 0x200;
    msg2.length = 4;
    msg2.data[0] = 0xAA;
    msg2.data[1] = 0xBB;
    msg2.data[2] = 0xCC;
    msg2.data[3] = 0xDD;
    
    result = node2.sendMessage(msg2);
    if (result == CANResult::Success) {
        std::cout << "[NODE 2]Message sent successfully\n\n";
    }
    
    // Process messages on Node 1
    std::cout << "Node 1 checking for messages...\n";
    node1.processReceivedMessages();
    
    printSeparator();
    
    std::cout << "Summary:\n";
    std::cout << "  Node 1 received: " << node1_received << " message(s)\n";
    std::cout << "  Node 2 received: " << node2_received << " message(s)\n";
}


int main() {
    example1_BasicSendReceive();
    return 0;
}