// cpu/idt.c
#include "../include/idt.h"

// [추가] 컴파일러에게 "이 함수는 어셈블리에 있어, 믿고 써!" 라고 알려줌
extern void load_idt(uint32_t);
extern void pic_remap();
// [외부 함수] isr0 핸들러 함수
extern void isr0();
// 나머지 1 ~ 255는 아직 연결 X
extern void irq0();
extern void irq1(); // [추가] 키보드 (33번 인터럽트)

// 256개의 인터럽트 구멍 (0~255번)
struct idt_gate_struct idt[256];
struct idt_register_struct idt_reg;

// [내부 함수] n번 인터럽트에 핸들러 함수 주소를 등록하는 도구
void set_idt_gate(int n, uint32_t handler) {
    idt[n].low_offset = handler & 0xFFFF;
    idt[n].sel = 0x08; // 커널 코드 세그먼트 (GDT 인덱스 1번)
    idt[n].always0 = 0;
    
    // 0x8E = 1(Present) 00(Ring0) 0(Reserved) 1110(32bit Interrupt Gate)
    // 의미: "이 인터럽트는 현재 사용 가능하며(P=1), 커널 권한(Ring0)으로 실행된다."
    idt[n].flags = 0x8E; 
    
    idt[n].high_offset = (handler >> 16) & 0xFFFF;
}

// [핵심] IDT 설정 함수
void set_idt() {
    idt_reg.base = (uint32_t) &idt;
    idt_reg.limit = 256 * sizeof(struct idt_gate_struct) - 1;

    // 0번 인터럽트에 핸들러 함수 주소를 등록
    set_idt_gate(0, (uint32_t)isr0);

    // 나머지 1 ~ 255는 아직 연결 X

    pic_remap();

    set_idt_gate(32, (uint32_t)irq0);
    set_idt_gate(33, (uint32_t)irq1);

    load_idt((uint32_t)&idt_reg);
}