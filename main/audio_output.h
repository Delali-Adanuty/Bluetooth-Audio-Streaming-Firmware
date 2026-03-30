#pragma once
#include <stdint.h>
#include <stddef.h>

void audio_output_init(void);
void audio_output_write(const uint8_t *data, size_t len);