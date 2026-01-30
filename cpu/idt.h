#ifndef IDT_H
#define IDT_H

#include "../drivers/types.h"

#define IDT_ENTRIES 256

// IDT 엔트리 구조체
typedef struct {
    uint16_t base_low;      // 오프셋의 하위 16비트
    uint16_t selector;      // 코드 세그먼트 셀렉터
    uint8_t  zero;          // 0으로 채워짐
    uint8_t  type_attr;     // 타입과 속성 (P, DPL, S, Type)
    uint16_t base_high;     // 오프셋의 상위 16비트
} __attribute__((packed)) idt_entry_t;

// IDT 레지스터 구조체 (lidt 명령어용)
typedef struct {
    uint16_t limit;         // IDT의 크기 (바이트 단위 - 1)
    uint32_t base;          // IDT의 시작 주소
} __attribute__((packed)) idt_register_t;

// IDT 초기화 함수
void init_idt();

// 변수 선언 (extern을 붙여주면 더 좋습니다) 
// extern idt_entry_t idt[IDT_ENTRIES];
// extern idt_register_t idt_reg;

// 함수 선언
// void set_idt_gate(int n, uint32_t handler);
// void set_idt();

// 선언 -> 헤더에서 하면 #include 할 때마다 중복선언될 수 있음.

#endif