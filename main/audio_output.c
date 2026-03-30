#include "audio_output.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/ringbuf.h"

static const char *TAG = "AUDIO_OUT";
static uint32_t bytes_received = 0;

static void stats_task(void *arg)
{
    uint32_t *p_bytes = (uint32_t *)arg;
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
        ESP_LOGI(TAG, "Audio received: %lu bytes in last 5s", *p_bytes);
        *p_bytes = 0;
    }
}

void audio_output_init(void)
{
    xTaskCreate(stats_task, "stats_task", 2048, &bytes_received, 3, NULL);
    ESP_LOGI(TAG, "Audio output initialized");
}

void audio_output_write(const uint8_t *data, size_t len)
{
    bytes_received += len;
}