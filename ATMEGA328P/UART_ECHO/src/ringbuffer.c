#include "ringbuffer.h"

volatile uint8_t buff[RB_BUFFER_CAP] = {0};
volatile size_t writeIdx = 0;
volatile size_t readIdx = 0;
volatile uint8_t *cptr = buff;
volatile size_t cCount = 0;

void write_to_buffer(uint8_t data) {
  buff[writeIdx] = data;
  writeIdx = (writeIdx + 1) % RB_BUFFER_SIZE;
  cCount++;
}

volatile uint8_t *read_from_buffer(void) {
  volatile uint8_t *ret = &buff[readIdx];
  readIdx = (readIdx + 1) % RB_BUFFER_SIZE;
  return ret;
}

int get_line_size(volatile uint8_t *newlineAddr) {
  size_t ret = 0;

  if (newlineAddr >= cptr) {
    ret = newlineAddr - cptr;
    cptr = (newlineAddr + 1 > buff + RB_BUFFER_SIZE) ? newlineAddr + 1 : buff;
  } else {
    // [<...> \n  <....> & <.....> ]
    // buff   nla       cptr
    ret += ((buff + RB_BUFFER_SIZE) - cptr);
    ret += (newlineAddr - buff);
    cptr = newlineAddr;
  }
  return ret;
}

int get_line_idx(void) { return cptr - buff; }

uint8_t get_next_char(int lineIdx, int i) {
  return buff[(lineIdx + i) % RB_BUFFER_SIZE];
}

int get_char_count(void) { return cCount; }

void clear_buffer(void) {
  for (int i = 0; i < RB_BUFFER_SIZE + 20;
       ++i) // in case extra chars made it in
    buff[i] = 0;
  cCount = 0;
}
