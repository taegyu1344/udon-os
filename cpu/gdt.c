#include "../include/gdt.h"

// GDT 항목 6개 생성
// 0: Null, 1: Kernel Code, 2: Kernel Data, 3: User Code, 4: User Data, 5: TSS
struct gdt_entry_struct gdt_entries[6];
struct gdt_ptr_struct gdt_ptr;

// [내부 함수] 복잡한 비트 연산을 통해 구조체 채우기
void gdt_set_gate(int32_t num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt_entries[num].base_low    = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high   = (base >> 24) & 0xFF;

    gdt_entries[num].limit_low   = (limit & 0xFFFF);
    gdt_entries[num].granularity = (limit >> 16) & 0x0F;

    gdt_entries[num].granularity |= gran & 0xF0;
    gdt_entries[num].access      = access;
}

// [핵심] GDT 초기화 함수
void init_gdt() {
    // 1. GDT 포인터 설정
    gdt_ptr.limit = (sizeof(struct gdt_entry_struct) * 6) - 1;
    gdt_ptr.base  = (uint32_t)&gdt_entries;

    // 2. 항목 설정 (Flat Memory Model: 0 ~ 4GB 전체 사용)
    
    // [0] Null Descriptor (필수: 무조건 0)
    gdt_set_gate(0, 0, 0, 0, 0);

    // [1] Kernel Code Segment (Ring 0)
    // Access: 0x9A (1001 1010) -> Present, Ring0, Code, Readable
    // Gran: 0xCF (1100 1111) -> 4KB 단위, 32비트 모드
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    // [2] Kernel Data Segment (Ring 0)
    // Access: 0x92 (1001 0010) -> Present, Ring0, Data, Writable
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // [3] User Code Segment (Ring 3) -> 나중에 응용프로그램이 씀
    // Access: 0xFA (1111 1010) -> Present, Ring3, Code, Readable
    gdt_set_gate(3, 0, 0xFFFFFFFF, 0xFA, 0xCF);

    // [4] User Data Segment (Ring 3) -> 나중에 응용프로그램이 씀
    // Access: 0xF2 (1111 0010) -> Present, Ring3, Data, Writable
    gdt_set_gate(4, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    // [5] TSS Segment (일단 비워둠)
    // 나중에 tss_init() 함수에서 채울 예정입니다. 자리만 맡아둡니다.
    gdt_set_gate(5, 0, 0, 0, 0);

    // 3. 어셈블리 함수 호출하여 CPU에 로드
    gdt_flush((uint32_t)&gdt_ptr);
}

