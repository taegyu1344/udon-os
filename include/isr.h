#ifndef ISR_H
#define ISR_H

#include "types.h"

// 인터럽트가 터졌을 때 레지스터 상태를 담는 구조체
typedef struct {
    uint32_t ds;                                     // 데이터 세그먼트
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax; // pusha로 저장된 값
    uint32_t int_no, err_code;                       // 인터럽트 번호, 에러 코드
    uint32_t eip, cs, eflags, useresp, ss;           // CPU가 자동 저장한 값
} registers_t;

// 핸들러 함수 선언
void isr_handler(registers_t regs);
void irq_handler(registers_t regs);

#endif