# CubeSat Flight Software (FSW) – Core HAL & Communications Utilities

This repository contains foundational components of a modular, portable CubeSat Flight Software (FSW) architecture.
The focus is on **early-phase development**, emphasizing **clear abstraction boundaries**, **software-only verification**, and **incremental subsystem integration**.

---

## Hardware Abstraction Layer (HAL)

The Hardware Abstraction Layer (HAL) isolates flight software logic from physical hardware dependencies.

This implementation uses a **Mock Memory-Mapped Register Model**, backed by a static C array (`s_mock_registers`), enabling deterministic testing without hardware-in-the-loop.

This approach reflects **Phase B/C satellite software development**, where hardware is unavailable, incomplete, or unstable, but core flight software must still be developed and validated.

### Key Architectural Principles

#### 1. Portability

All hardware-specific behavior is encapsulated within the HAL. Migrating to a real microcontroller requires rewriting only the low-level register access implementation (e.g., `lib/hal_mock/hal.c`), without impacting higher-level subsystems.

#### 2. Testability

All HAL APIs are verified using **Unity unit tests** against mock registers, allowing:

* Deterministic behavior
* Repeatable test execution
* Early detection of register-level logic errors

This enables robust development without reliance on physical hardware.

---

### Implemented Drivers and Verification Scope

| Driver   | Functionality             | Verification Focus                                                                                   |
| -------- | ------------------------- | ---------------------------------------------------------------------------------------------------- |
| **GPIO** | Digital Read / Write      | Correct bit masking (e.g., `1UL << pin`) on `MOCK_REG_GPIO_OUTPUT`.                                  |
| **I²C**  | Master Transmit / Receive | Correct packing of slave address, command, and data into `MOCK_REG_I2C_CMD` and `MOCK_REG_I2C_DATA`. |
| **SPI**  | Master Transfer           | Proper transaction sequencing, including slave-select control and control-register reset.            |
| **UART** | Transmit / Receive        | Correct handling of `UART_STATUS_TX_BUSY` before transmission.                                       |

Each driver is validated through unit tests and assertions that directly inspect the mock register state after API calls.

---

## Communications Framing – CRC-16 Utility (Planned)

This module is planned to extend the verified HAL layer by providing **structured and error-checked Telemetry (TM) and Telecommand (TC) packet framing**.

The initial focus of this layer will be **data integrity**, implemented through a CRC-16 mechanism following embedded communications best practices. This project will be developed **as a standalone component** and integrated with other subsystems at a later stage of the flight software development lifecycle.

### Planned Scope

* CRC-16 checksum calculation for TM/TC packets
* Packet framing logic independent of specific subsystems
* Clean interface design for future integration
* Designed for extension toward CCSDS-compatible packet structures

This communications framing layer is intended to become a reusable building block for later integration with higher-level subsystems such as TMTC, EPS, and FDIR.
