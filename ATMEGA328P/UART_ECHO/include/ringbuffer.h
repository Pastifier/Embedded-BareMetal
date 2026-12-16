#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stddef.h>
#include <stdint.h>
#define RB_BUFFER_SIZE 1024

volatile uint8_t buff[RB_BUFFER_SIZE] = {0};
volatile size_t buffIdx = 0;

static inline void write_to_buffer(uint8_t data) {
  buff[buffIdx] = data;
  buffIdx = (buffIdx + 1) % RB_BUFFER_SIZE;
}

#endif // !RINGBUFFER_H
