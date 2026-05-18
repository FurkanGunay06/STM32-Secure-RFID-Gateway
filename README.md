# STM32 UART-I2C Security Gateway

## System Overview
This project is an embedded security gateway developed on the STM32 architecture. It integrates an RFID scanner for edge-device authentication, a non-volatile EEPROM database for persistent user storage, and a local OLED interface. The system features a custom memory-mapping architecture to serialize C structs and prevent data loss during power cycles, communicating with a central command terminal via UART.

## Hardware Stack
* **Microcontroller:** STM32F401CCU6 (BlackPill) @ 84 MHz
* **RFID Reader:** MFRC522 (13.56MHz) via SPI
* **Display:** 0.96" SSD1306 OLED (128x64 White) via I2C
* **Persistent Storage:** AT24C256 EEPROM via I2C
* **Audio Feedback:** Active Buzzer via Hardware PWM

## Hardware Layer: Pin Configuration
![CubeMX Pinout](docs/cubemx_pinout.png)

| Peripheral | STM32 Pin | Protocol / Function |
| :--- | :--- | :--- |
| **I2C1 SCL** | PB6 | I2C Clock (OLED & EEPROM) |
| **I2C1 SDA** | PB7 | I2C Data (OLED & EEPROM) |
| **SPI1 CS/NSS**| PA4 | SPI Chip Select (RC522) |
| **SPI1 SCK** | PA5 | SPI Clock (RC522) |
| **SPI1 MISO** | PA6 | SPI Master In Slave Out (RC522) |
| **SPI1 MOSI** | PA7 | SPI Master Out Slave In (RC522) |
| **USART1 TX** | PA9 | UART Transmit (Serial Monitor) |
| **USART1 RX** | PA10| UART Receive |
| **TIM1_CH1** | PA8 | Hardware PWM (Buzzer) |

## System Architecture (Software Layer)
* **Memory Management:** The EEPROM is partitioned. The first 16 bytes serve as a System Header to store the dynamic `user_count`. User structs (UID, Name, Access Rights) are serialized into 24-byte blocks and written to calculated memory offsets starting at `0x0010`.
* **Boot Synchronization:** On reset, the system executes `Security_Init()` to pull the persistent memory state into the volatile RAM, preventing database overflow or overwrite errors.
* **Hardware Abstraction:** Custom HAL wrapper functions isolate I2C memory writes and SPI polling from the main execution loop.

## System Verification
### Terminal Logging (UART)
![Serial Monitor](docs/uart_serial_monitor.png)

### Access Control States
| System Ready | Access Granted | Access Denied |
| :---: | :---: | :---: |
| <img src="docs/oled_system_ready.jpeg" width="250"> | <img src="docs/oled_access_granted.jpeg" width="250"> | <img src="docs/oled_access_denied.jpeg" width="250"> |