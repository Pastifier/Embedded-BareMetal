#include "ringbuffer.h"
#include <stdint.h>
#include <util/atomic.h>

volatile uint8_t buff[RB_BUFFER_CAP] = {0};
volatile uint8_t writeIdx = 0;
volatile uint8_t readIdx = 0;
volatile uint8_t *cptr = buff;
volatile uint16_t cCount = 0;

void write_to_buffer(uint8_t data) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        ++cCount;
        buff[writeIdx] = data;
    }
    // ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    writeIdx += 1; //= (writeIdx + 1) % RB_BUFFER_SIZE;
    // }
}

volatile uint8_t *read_from_buffer(void) {
    volatile uint8_t *ret;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        if (cCount == 0)
            return NULL;
        --cCount;
        ret = &buff[readIdx];
    }
    // ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    readIdx += 1; //= (readIdx + 1) % RB_BUFFER_SIZE;
    // }
    return ret;
}

uint8_t
get_line_size(volatile uint8_t *newlineAddr) { // gonna rewrite this whole thing
    uint8_t ret = 0;

    if (newlineAddr >= cptr) {
        ret = newlineAddr - cptr;
        cptr = buff + ((newlineAddr - buff + 1) % RB_BUFFER_SIZE);
    } else {
        //  [<...> \n  <....> & <.....> ]
        // buff   nla       cptr      RB_BUFFER_SIZE
        ret += ((buff + RB_BUFFER_SIZE) - cptr);
        ret += (newlineAddr - buff);
        cptr = buff + ((newlineAddr - buff + 1) % RB_BUFFER_SIZE);
    }
    return ret;
}

uint8_t get_line_idx(void) { return cptr - buff; }

uint8_t get_idx_value(uint8_t idx) {
    uint8_t ret;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { ret = buff[idx]; }
    return ret;
}

uint16_t get_char_count(void) {
    uint16_t ret;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { ret = cCount; }
    return ret;
}

void clear_buffer(void) {
    for (int i = 0; i < RB_BUFFER_SIZE + 20;
        ++i) // in case extra chars made it in
        buff[i] = 0;
    cCount = 0;
    cptr = buff;
    readIdx = 0;
    writeIdx = 0;
}
