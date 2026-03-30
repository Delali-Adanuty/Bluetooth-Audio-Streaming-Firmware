#include "audio_output.h"
#include "esp_log.h"
#include "driver/i2s_std.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/ringbuf.h"

static const char *TAG = "AUDIO_OUT";

#define RINGBUF_SIZE (32 * 1024)

static i2s_chan_handle_t tx_channel;
static RingbufHandle_t ringbuf;

static void audio_task(void *arg)
{
    size_t bytes_received;
    while (1)
    {
        uint8_t *chunk = xRingbufferReceiveUpTo(
            ringbuf, &bytes_received, portMAX_DELAY, 512);
        if (chunk)
        {
            size_t written;
            i2s_channel_write(tx_channel, chunk, bytes_received,
                              &written, portMAX_DELAY);
            vRingbufferReturnItem(ringbuf, chunk);
        }
    }
}

void audio_output_init(void)
{
    // Create ring buffer
    ringbuf = xRingbufferCreate(RINGBUF_SIZE, RINGBUF_TYPE_BYTEBUF);

    // Configure I2S channel
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    i2s_new_channel(&chan_cfg, &tx_channel, NULL);

    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(44100),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(
            I2S_DATA_BIT_WIDTH_16BIT,
            I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = I2S_GPIO_UNUSED,
            .ws = I2S_GPIO_UNUSED,
            .dout = GPIO_NUM_25,
            .din = I2S_GPIO_UNUSED,
        },
    };
    i2s_channel_init_std_mode(tx_channel, &std_cfg);
    i2s_channel_enable(tx_channel);

    // Start audio task
    xTaskCreate(audio_task, "audio_task", 4096, NULL, 5, NULL);

    ESP_LOGI(TAG, "Audio output initialized");
}

void audio_output_write(const uint8_t *data, size_t len)
{
    xRingbufferSend(ringbuf, data, len, pdMS_TO_TICKS(10));
}