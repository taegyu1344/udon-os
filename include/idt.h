// include/idt.h
#ifndef IDT_H
#define IDT_H

#include "types.h"

// IDT 항목 (Gate Descriptor) - 총 8바이트
struct idt_gate_struct {
    uint16_t low_offset;   // 핸들러 함수 주소 하위 16비트
    uint16_t sel;          // 커널 코드 세그먼트 (0x08)
    uint8_t  always0;      // 항상 0
    uint8_t  flags;        // 권한 설정 (P, DPL, Type) - "이거 커널용이야? 유저용이야?"
    uint16_t high_offset;  // 핸들러 함수 주소 상위 16비트
} __attribute__((packed));

// IDT 포인터 (LIDT 명령어용)
struct idt_register_struct {
    uint16_t limit;        // IDT 크기 - 1
    uint32_t base;         // IDT 시작 주소
} __attribute__((packed));

// 함수 선언
void set_idt_gate(int n, uint32_t handler);
void set_idt();

#endif