#include <gtest/gtest.h>
#include "CANTypeA.hpp"
#include "CANTypeB.hpp"
#include "CANTypeC.hpp"
#include "CANTypeD.hpp"
#include "CANTypeE.hpp"


// ============================================================================
// CANTypeA Tests
// ============================================================================

TEST(CANTypeATest, Initialization) {
    CANTypeA can;
    EXPECT_EQ(can.initialize(), CANResult::Success);
    EXPECT_EQ(can.getState(), CANState::Active);
}

TEST(CANTypeATest, SendMessage) {
    CANTypeA can;
    ASSERT_EQ(can.initialize(), CANResult::Success);
    
    CANMessage msg;
    msg.id = 0x123;
    msg.length = 8;
    for (int i = 0; i < 8; i++) {
        msg.data[i] = i;
    }
    
    EXPECT_EQ(can.sendMessage(msg), CANResult::Success);
}

TEST(CANTypeATest, ReceiveCallback) {
    CANTypeA sender;
    CANTypeA receiver;
    
    sender.initialize();
    receiver.initialize();
    
    bool callbackInvoked = false;
    CANMessage receivedMsg;
    
    receiver.registerReceiveCallback([&](const CANMessage& msg, CANResult result) {
        callbackInvoked = true;
        receivedMsg = msg;
        EXPECT_EQ(result, CANResult::Success);
    });
    
    receiver.processReceivedMessages();
    
    EXPECT_TRUE(callbackInvoked);
    EXPECT_EQ(receivedMsg.id, 0x300);
    EXPECT_EQ(receivedMsg.length, 2);
}

TEST(CANTypeATest, ErrorBeforeInit) {
    CANTypeA can;
    
    CANMessage msg;
    msg.id = 0x123;
    msg.length = 8;
    
    EXPECT_EQ(can.sendMessage(msg), CANResult::ErrorNotInitialized);
}

// ============================================================================
// CANTypeB Tests
// ============================================================================

TEST(CANTypeBTest, Initialization) {
    CANTypeB can;
    EXPECT_EQ(can.initialize(), CANResult::Success);
    EXPECT_EQ(can.getState(),  CANState::Active);
}

TEST(CANTypeBTest, ResetFunction) {
    CANTypeB can;
    can.initialize();
    EXPECT_EQ(can.getState(),  CANState::Active);
    
    can.reset();
    EXPECT_EQ(can.getState(),  CANState::Passive);
}

TEST(CANTypeBTest, SendAndReceive) {
    CANTypeB node1;
    CANTypeB node2;
    
    node1.initialize();
    node2.initialize();
    
    bool received = false;
    node2.registerReceiveCallback([&](const CANMessage&, CANResult result) {
        if (result == CANResult::Success) {
            received = true;
        }
    });
    
    CANMessage msg;
    msg.id = 0x200;
    msg.length = 2;
    msg.data[0] = 0xFF;
    msg.data[1] = 0xEE;
    
    node1.sendMessage(msg);
    node2.processReceivedMessages();
    
    EXPECT_TRUE(received);
}

// ============================================================================
// CANTypeC Tests
// ============================================================================

TEST(CANTypeCTest, Initialization) {
    CANTypeC can;
    EXPECT_EQ(can.initialize(), CANResult::Success);
}


TEST(CANTypeCTest, SendMessage) {
    CANTypeC can;
    can.initialize();
    
    CANMessage msg;
    msg.id = 0x300;
    msg.length = 6;
    
    EXPECT_EQ(can.sendMessage(msg), CANResult::Success);
}

// ============================================================================
// CANTypeD Tests
// ============================================================================

TEST(CANTypeDTest, Initialization) {
    CANTypeD can;
    EXPECT_EQ(can.initialize(), CANResult::Success);
}

TEST(CANTypeDTest, ResetWithReturnValue) {
    CANTypeD can;
    can.initialize();
    EXPECT_TRUE(can.reset());
    EXPECT_EQ(can.getState(),  CANState::Passive);
}

// ============================================================================
// CANTypeE Tests
// ============================================================================

TEST(CANTypeETest, Initialization) {
    CANTypeE can;
    EXPECT_EQ(can.initialize(), CANResult::Success);
}

TEST(CANTypeETest, SendMessageStruct) {
    CANTypeE can;
    can.initialize();
    
    CANMessage msgStruct;
    msgStruct.length = 4;
    msgStruct.data[0] = 0xAA;
    msgStruct.data[1] = 0xBB;
    msgStruct.data[2] = 0xCC;
    msgStruct.data[3] = 0xDD;
    
    EXPECT_EQ(can.sendMessage(msgStruct), CANResult::Success);
}

// ============================================================================
// General Tests
// ============================================================================

TEST(GeneralTest, InvalidMessageLength) {
    CANTypeA can;
    can.initialize();
    
    CANMessage msg;
    msg.id = 0x123;
    msg.length = 10;  // Invalid!
    
    EXPECT_EQ(can.sendMessage(msg), CANResult::ErrorInvalidParameter);
}

TEST(GeneralTest, MultipleNodes) {
    CANTypeA node1;
    CANTypeB node2;
    CANTypeC node3;
    
    node1.initialize();
    node2.initialize();
    node3.initialize();
    
    int node2Received = 0;
    int node3Received = 0;
    
    node2.registerReceiveCallback([&](const CANMessage&, CANResult result) {
        if (result == CANResult::Success) node2Received++;
    });
    
    node3.registerReceiveCallback([&](const CANMessage&, CANResult result) {
        if (result == CANResult::Success) node3Received++;
    });
    
    CANMessage msg;
    msg.id = 0x999;
    msg.length = 1;
    msg.data[0] = 0xFF;
    
    node1.sendMessage(msg);
    
    node2.processReceivedMessages();
    node3.processReceivedMessages();
    
    EXPECT_EQ(node2Received, 1);
    EXPECT_EQ(node3Received, 1);
}

TEST(GeneralTest, Baudrate) {
    CANTypeA can;
    can.initialize();
    
    EXPECT_EQ(can.setBaudrate(CANBaudrate::BAUD_125K), CANResult::Success);
    EXPECT_EQ(can.setBaudrate(CANBaudrate::BAUD_250K), CANResult::Success);
    EXPECT_EQ(can.setBaudrate(CANBaudrate::BAUD_500K), CANResult::Success);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}