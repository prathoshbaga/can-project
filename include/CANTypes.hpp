#pragma once

#include <cstdint>
#include <functional>


/**
 * @brief Supported CAN baudrates
 */
enum class CANBaudrate {
    BAUD_125K = 125000,
    BAUD_250K = 250000,
    BAUD_500K = 500000
};

/**
 * @brief Result codes for CAN operations
 */
enum class CANResult {
    Success = 0,
    ErrorNotInitialized,
    ErrorBaudrateNotSet,
    ErrorStateSetFailed,
    ErrorInvalidParameter,
    ErrorTransmitFailed,
    ErrorReceiveFailed,
    ErrorHardwareFailure,
    ErrorBusy,
    ErrorTimeout
};

enum class CANState{
    Passive = 0,
    Active
};

/**
 * @brief Standard CAN message structure
 */
struct CANMessage {
    uint32_t id;           ///< CAN identifier (11-bit or 29-bit)
    uint8_t data[8];       ///< Data payload (max 8 bytes for standard CAN)
    uint8_t length;        ///< Actual data length (0-8)
    bool isExtended;       ///< Extended ID format (29-bit) vs standard (11-bit)
    
    CANMessage() : id(0), length(0), isExtended(false) {
        for (int i = 0; i < 8; i++) {
            data[i] = 0;
        }
    }
};

/**
 * @brief Callback function type for asynchronous message reception
 * @param message The received CAN message
 * @param result Result of the receive operation
 */
using ReceiveCallback = std::function<void(const CANMessage& message, CANResult result)>;

