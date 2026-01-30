#include "idt.h"

// IDT 테이블, 레지스터 변수 선언
idt_entry_t idt[IDT_ENTRIES];
idt_register_t idt_reg;

// 내부 도우미 함수 (표의 한 줄을 채워줌)
void set_idt_gate(int n, uint32_t handler) {
    idt[n].base_low = handler & 0xFFFF;
    idt[n].selector = 0x08; // 커널 코드 세그먼트
    idt[n].zero = 0;
    idt[n].type_attr = 0x8E; // 32비트 인터럽트 게이트 (P=1, DPL=0)
    idt[n].base_high = (handler >> 16) & 0xFFFF;
}

void init_idt() {
    idt_reg.base = (uint32_t) &idt;
    idt_reg.limit = (sizeof(idt_entry_t) * IDT_ENTRIES) - 1;

    // 핸들러 등록 (아직 ISR이 없으니 비워둠)
    // (have to be implemented)
    for (int i = 0; i < 256; i++) {
    
    }

    // IDT 로드 -> CPU: 인터럽트 터지면 &idt_reg 주소에 있는 테이블로 처리하게 됨
    // 테이블 내용 채우는 것 -> interrupt.asm에서 함
    asm volatile("lidt (%0)" : : "r"(&idt_reg));
}
