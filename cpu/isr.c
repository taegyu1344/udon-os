// cpu/isr.c
#include "../include/screen.h"
#include "../include/types.h"
#include "../include/ports.h"
#include "../include/isr.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1

const char* exception_messages[] = {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Into Detected Overflow",
    "Out of Bounds",
    "Invalid Opcode",
    "No Coprocessor",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Bad TSS",
    "Segment Not Present",
    "Stack Fault",
    "General Protection Fault",
    "Page Fault",
    "Unknown Interrupt",
    "Coprocessor Fault",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved"
};

// 간단한 키 배열 (QWERTY 일부)
char key_map[128] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*',
    0, ' ', 0 // 스페이스바까지
};

// 현재 글자를 찍을 위치 (커서 역할)
int cursor_x = 0;
int cursor_y = 5; // 10번째 줄부터 시작

// [도구] 숫자를 문자열로 바꿔주는 함수 (디버깅용)
void int_to_ascii(int n, char str[]) {
    int i, sign;
    if ((sign = n) < 0) n = -n;
    i = 0;
    do {
        str[i++] = n % 10 + '0';
    } while ((n /= 10) > 0);
    if (sign < 0) str[i++] = '-';
    str[i] = '\0';

    // 문자열 뒤집기
    int j, k;
    char temp;
    for (j = 0, k = i - 1; j < k; j++, k--) {
        temp = str[j];
        str[j] = str[k];
        str[k] = temp;
    }
}

void pic_remap() {
    uint8_t a1, a2;

    // 1. 현재 마스크 저장 (잠시 백업)
    a1 = port_byte_in(PIC1_DATA);
    a2 = port_byte_in(PIC2_DATA);

    // 2. 초기화 시작 명령 (ICW1)
    port_byte_out(PIC1_COMMAND, 0x11);
    port_byte_out(PIC2_COMMAND, 0x11);

    // 3. 데이터 포트로 "이사 갈 주소" 전달 (ICW2)
    port_byte_out(PIC1_DATA, 0x20); // Master PIC는 32번(0x20)부터 시작해라!
    port_byte_out(PIC2_DATA, 0x28); // Slave PIC는 40번(0x28)부터 시작해라!

    // 4. 연결 설정 (ICW3)
    port_byte_out(PIC1_DATA, 0x04);
    port_byte_out(PIC2_DATA, 0x02);

    // 5. 환경 설정 (ICW4)
    port_byte_out(PIC1_DATA, 0x01);
    port_byte_out(PIC2_DATA, 0x01);

    // 6. 마스크 복구 (일단은 0x00으로 다 열어두거나, 저장했던 값 복구)
    // 지금은 테스트를 위해 0xFD (키보드만 허용, 나머진 차단) 등을 쓰기도 하지만
    // 일단 0x00 (모두 허용)으로 둡시다.
    port_byte_out(PIC1_DATA, 0x00);
    port_byte_out(PIC2_DATA, 0x00);
}


// [핵심] 모든 인터럽트가 모이는 곳
void isr_handler(registers_t regs) {
    // 예외 메시지 출력
    print_string("EXCEPTION: ", 0, 0, 0x4F);
    print_string(exception_messages[regs.int_no], 11, 0, 0x4F);
    
    // 에러 코드 출력
    char buf[10];
    int_to_ascii(regs.err_code, buf);
    print_string(" [Error: ", 0, 1, 0x4F);
    print_string(buf, 9, 1, 0x4F);
    print_string(" ] ", 9 + 1, 1, 0x4F);
    
    // 시스템 정지
    for(;;);
}

// [추가] IRQ 핸들러 (하드웨어 인터럽트 전용)
void irq_handler(registers_t regs) {

    // IRQ 7 (INT 39) - Master PIC Spurious
    if (regs.int_no == 39) {
        // ISR 레지스터 읽기 (0x0B = Read ISR 명령)
        port_byte_out(PIC1_COMMAND, 0x0B);
        uint8_t isr = port_byte_in(PIC1_COMMAND);
        
        // IRQ 7 비트(0x80)가 0이면 Spurious
        if (!(isr & 0x80)) {
            // EOI를 보내지 않고 리턴!
            return;
        }
    }
    
    // IRQ 15 (INT 47) - Slave PIC Spurious
    if (regs.int_no == 47) {
        // Slave PIC의 ISR 읽기
        port_byte_out(PIC2_COMMAND, 0x0B);
        uint8_t isr = port_byte_in(PIC2_COMMAND);
        
        // IRQ 15 비트(0x80)가 0이면 Spurious
        if (!(isr & 0x80)) {
            // Slave는 Spurious여도 Master에게는 EOI 전송!
            port_byte_out(PIC1_COMMAND, 0x20);
            return;
        }
    }

    // 32번 = 타이머 (IRQ 0)
    if (regs.int_no == 32) {
        // 무시
    }
    // 33번 = 키보드 (IRQ 1)
    if (regs.int_no == 33) {
        uint8_t scancode = port_byte_in(0x60);
        
        // 키를 눌렀을 때만 (Make Code)
        if (scancode < 128) {
            char letter = key_map[scancode];

            // 1. 엔터키
            if (letter == '\n') {
                cursor_x = 0;
                cursor_y++;
            }
            // 2. 백스페이스 (순서를 위로 올림! 중요!)
            else if (letter == '\b') {
                if (cursor_x > 0) {
                    cursor_x--;
                    print_string(" ", cursor_x, cursor_y, 0x07); // 지우기
                }
            }
            // 3. 일반 문자
            else if (letter != 0) {
                char str[2] = {letter, '\0'};
                print_string(str, cursor_x, cursor_y, 0x07);
                cursor_x++;
                if (cursor_x >= 80) {
                    cursor_x = 0;
                    cursor_y++;
                }
            }
            // 4. [디버깅] 맵핑 안 된 키를 누르면 코드를 보여줌
            else {
                char debug_buf[10];
                int_to_ascii(scancode, debug_buf);
                print_string("Code:", 60, 0, 0x04); // 우상단 빨간 글씨
                print_string(debug_buf, 66, 0, 0x04);
            }
        }
    }

    // [중요] EOI(End of Interrupt) 신호 보내기
    // 이걸 안 보내면 PIC가 "아직 처리 중이구나" 생각해서 다음 키 입력을 안 보냄
    // 40번(0x28) 이상이면 Slave PIC한테도 보내야 함
    if (regs.int_no >= 40) {
        port_byte_out(0xA0, 0x20);
    }
    port_byte_out(0x20, 0x20); // Master PIC에게 "처리 끝!" 전송
}