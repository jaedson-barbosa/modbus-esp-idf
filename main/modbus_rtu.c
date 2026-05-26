#include "modbus_rtu.h"

#include "esp_modbus_master.h"
#include "driver/uart.h"

static void *s_mb_ctx = NULL;

bool modbus_begin(void)
{
    mb_communication_info_t comm = {
        .ser_opts = {
            .mode             = MB_RTU,
            .port             = MODBUS_UART_NUM,
            .baudrate         = 9600,
            .data_bits        = UART_DATA_8_BITS,
            .stop_bits        = UART_STOP_BITS_1,
            .parity           = MB_PARITY_NONE,
            .response_tout_ms = 10000,
        },
    };

    if (mbc_master_create_serial(&comm, &s_mb_ctx) != ESP_OK) return false;
    if (mbc_master_start(s_mb_ctx)                 != ESP_OK) return false;

    /* Reconfigura pinos após start() ter instalado o driver UART */
    uart_set_pin(MODBUS_UART_NUM, MODBUS_TX_PIN, MODBUS_RX_PIN,
                 MODBUS_DE_RE_PIN, UART_PIN_NO_CHANGE);
    uart_set_mode(MODBUS_UART_NUM, UART_MODE_RS485_HALF_DUPLEX);

    return true;
}

int modbus_read_holding_registers(uint8_t slave_id, uint16_t start_addr, uint8_t count, uint16_t *out)
{
    mb_param_request_t req = {
        .slave_addr = slave_id,
        .command    = 0x03,  /* FC03 – Read Holding Registers */
        .reg_start  = start_addr,
        .reg_size   = count,
    };
    return mbc_master_send_request(s_mb_ctx, &req, out);
}
