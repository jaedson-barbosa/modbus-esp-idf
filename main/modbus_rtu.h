#pragma once

#include <stdint.h>
#include <stdbool.h>


#define MODBUS_UART_NUM   2
#define MODBUS_TX_PIN     18
#define MODBUS_RX_PIN     17
#define MODBUS_DE_RE_PIN  19  /* RTS → SP3485 DE+RE, RS-485 half-duplex */

bool modbus_begin(void);
int modbus_read_holding_registers(uint8_t slave_id, uint16_t start_addr, uint8_t count, uint16_t *out);
