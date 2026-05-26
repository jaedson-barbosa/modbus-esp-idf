# modbus-esp-idf

ESP32 Modbus RTU master that reads holding registers from RS-485 slave devices (e.g. inverters). Built on ESP-IDF v5.x using the [esp-modbus](https://components.espressif.com/components/espressif/esp-modbus) component.

## What it does

On startup the firmware initializes UART2 in RS-485 half-duplex mode and enters a polling loop that, every second, sends a Modbus Read Holding Registers (FC 03) request to slave ID 8, reading 10 registers starting at address 40000. Register values are printed to the serial console via ESP-IDF's logging system.

## Hardware

| Signal   | GPIO |
|----------|------|
| UART TX  | 18   |
| UART RX  | 17   |
| DE / RE  | 19   |

An RS-485 transceiver (e.g. SP3485) is required between the ESP32 and the RS-485 bus. Connect DE and RE together to GPIO 19 so the driver can switch between transmit and receive automatically.

Default UART settings: **9600 baud, 8-N-1**.

## Project structure

```
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   ├── idf_component.yml       # declares esp-modbus ^2.1.2 dependency
│   ├── modbus_rtu.h            # pin definitions and function declarations
│   ├── modbus_rtu.c            # Modbus master initialization and register read
│   └── hello_world_main.c      # app_main: init + polling loop
└── managed_components/
    └── espressif__esp-modbus/  # fetched automatically by idf-component-manager
```

## Getting started

### Prerequisites

- [ESP-IDF v5.x](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html) installed and sourced
- ESP32 development board
- RS-485 transceiver wired to the GPIOs above

### Build and flash

```bash
idf.py set-target esp32
idf.py build
idf.py -p <PORT> flash monitor
```

The console (UART0, 115200 baud) will print the 10 register values read from the slave each second.

## Configuration

| Parameter              | Default | Description                        |
|------------------------|---------|------------------------------------|
| Slave ID               | 8       | Modbus slave address               |
| Start register         | 40000   | First holding register to read     |
| Register count         | 10      | Number of registers per request    |
| Baud rate              | 9600    | RS-485 line speed                  |
| Response timeout       | 10 s    | `CONFIG_FMB_MASTER_TIMEOUT_MS_RESPOND` in sdkconfig |

To change pins, baud rate, slave ID, or register range, edit [main/modbus_rtu.h](main/modbus_rtu.h) and [main/hello_world_main.c](main/hello_world_main.c), then rebuild.
