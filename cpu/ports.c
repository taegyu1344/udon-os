#include "../include/types.h"

// [읽기] 포트에서 1바이트 읽어오기 (inb)
uint8_t port_byte_in(uint16_t port) {
    uint8_t result;
    // 어셈블리: "in al, dx" (dx 포트에서 읽어서 al에 저장)
    __asm__("in %%dx, %%al" : "=a" (result) : "d" (port));
    return result;
}

// [쓰기] 포트에 1바이트 쓰기 (outb)
void port_byte_out(uint16_t port, uint8_t data) {
    // 어셈블리: "out dx, al" (al 값을 dx 포트로 보냄)
    __asm__("out %%al, %%dx" : : "a" (data), "d" (port));
}

// [읽기] 포트에서 2바이트(Word) 읽어오기
uint16_t port_word_in(uint16_t port) {
    uint16_t result;
    __asm__("in %%dx, %%ax" : "=a" (result) : "d" (port));
    return result;
}

// [쓰기] 포트에 2바이트(Word) 쓰기
void port_word_out(uint16_t port, uint16_t data) {
    __asm__("out %%ax, %%dx" : : "a" (data), "d" (port));
}