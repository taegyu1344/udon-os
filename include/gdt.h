#ifndef GDT_H
#define GDT_H

#include "types.h"

// __attribute__((packed)) : 구조체를 메모리에 padding 없이 넣음
struct gdt_entry_struct {
    uint16_t limit_low;    // 세그먼트 크기 (하위 16비트)
    uint16_t base_low;     // 시작 주소 (하위 16비트)
    uint8_t  base_middle;  // 시작 주소 (중간 8비트)
    uint8_t  access;       // [중요] 접근 권한 (Ring 0 vs Ring 3)
    uint8_t  granularity;  // 단위 및 크기 상위 비트
    uint8_t  base_high;    // 시작 주소 (상위 8비트)
} __attribute__((packed));

struct gdt_ptr_struct {
    uint16_t limit;        // GDT 전체 크기 - 1
    uint32_t base;         // GDT 테이블의 시작 주소
} __attribute__((packed));

//함수 선언
void init_gdt();
extern void gdt_flush(uint32_t);
#endif