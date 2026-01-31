// kernel.c
#include "../include/gdt.h"
#include "../include/screen.h"
#include "../include/idt.h"

// ❌ (삭제) 전역 변수 제거
// char* video_memory = (char*) 0xb8000;

// ✅ (추가) 매크로 상수로 변경 (이건 메모리 공간을 차지하지 않음!)

void main() {
    clear_screen();
    
    init_gdt();
    print_string("GDT Loaded.", 0, 0, 0x07);

    set_idt();  // IDT와 PIC 설정을 마침
    print_string("IDT & PIC Loaded.", 0, 1, 0x07);

    // [핵심] ⭐ 벨소리 스위치 ON! ⭐
    // sti: Set Interrupt Flag (이제부터 인터럽트를 허용하겠다)
    __asm__ volatile("sti");

    print_string("Interrupts Enabled. Press any key!", 0, 2, 0x07);
}