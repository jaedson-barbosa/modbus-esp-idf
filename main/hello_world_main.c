#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "modbus_rtu.h"

static const char *TAG = "MODBUS";

void app_main(void)
{
  if (!modbus_begin())
  {
    ESP_LOGE(TAG, "Falha ao inicializar Modbus");
    return;
  }

  uint16_t regs[10];

  while (1)
  {
    esp_err_t err = modbus_read_holding_registers(8, 40000, 10, regs);
    if (err == ESP_OK)
    {
      for (int i = 0; i < 10; i++)
        ESP_LOGI(TAG, "4%04d = %u", i, regs[i]);
    }
    else
    {
      ESP_LOGE(TAG, "Erro na leitura dos registradores: %d", err);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
