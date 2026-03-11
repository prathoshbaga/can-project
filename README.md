# Build
Execute the build.sh

# Run
- .build/example - to run the example app
- .build/tests/can_tests - to run unit tests

# Architecture

This project provides a layered and extensible CAN (Controller Area Network) abstraction architecture.
It separates hardware-specific implementation from high-level CAN logic to ensure maintainability, portability, and scalability.

##  Application Layer
Uses the CAN interface without depending on hardware details.

## Hardware Abstraction Layer (IAbstractCANHardwareBase)
Defines protected virtual hardware functions and each CAN Type is responsible for implementing hardware specific details:
- Hardware initialization
- Baud rate setup
- State switching
- Low-level frame transmission

## Design Principles

- Separation of Concerns – Hardware logic is isolated from application logic.
- Extensibility – New CAN hardware can be added without modifying core logic.
- Type Safety – Strongly typed enums (CANResult, CANState, CANBaudrate).
- Clear Error Handling – Functions return explicit result codes.
- Event-Driven Reception – Callback-based message handling.

**Note**:
Currently the receiving mechanism is not fully implemented as it goes out of scope of the current assignment.
Currently it implements dummy receive frame