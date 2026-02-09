[bits 32]

; 에러 코드가 없는 ISR 전용 매크로
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    cli
    push byte 0
    push byte %1
    jmp isr_common_stub
%endmacro

; 에러 코드가 있는 ISR 전용 매크로
%macro ISR_ERRCODE 1
global isr%1
isr%1:
    cli                 ; 인터럽트 비활성화
    ; CPU가 이미 에러 코드를 push했음
    push byte %1        ; 인터럽트 번호
    jmp isr_common_stub
%endmacro

[extern main]       ; C언어 커널의 main 함수 위치를 가져옴
[extern irq_handler]
[extern isr_handler]
[global _start]     ; 링커가 진입점을 알 수 있게 라벨 정의 (선택사항이지만 추천)

_start:
    call main       ; 1. C언어 메인 함수 실행!
    jmp $           ; 2. main에서 리턴되면 여기서 무한 루프 (안전장치)

; ----------------------------------------------------
; [도구함] C언어 커널에서 호출할 어셈블리 함수들을 아래에 정의
; ----------------------------------------------------

[global gdt_flush]  ; C언어에서 'gdt_flush'라는 이름으로 호출 가능하게 공개

gdt_flush:
    ; C 함수 인자 가져오기: void gdt_flush(uint32_t gdt_ptr_addr)
    mov eax, [esp + 4]  ; 스택에 있는 첫 번째 인자(gdt_ptr의 주소)를 eax에 담음
    
    lgdt [eax]          ; [핵심] CPU의 GDTR 레지스터에 테이블 주소를 등록

    ; GDT를 바꿨으니 세그먼트 레지스터들도 새 규칙(Data Segment)으로 갱신
    ; 우리가 만든 GDT의 2번째 항목(Kernel Data)이 0x10번지(16)임
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; 코드 세그먼트(CS)는 mov로 못 바꿈. 점프(Far Jump)를 해야 갱신됨.
    ; 0x08은 GDT의 1번째 항목(Kernel Code)을 의미
    jmp 0x08:.flush     ; "0x08번지 규칙을 따르는 .flush 라벨로 점프해라!"

.flush:
    ret                 ; 다시 C언어(init_gdt 함수)로 복귀

[global load_idt] ; idt 로드하기

load_idt:
    mov eax, [esp + 4]  ; 첫 번째 인자(gdt_ptr_addr)를 eax에 담음
    lidt [eax]          ; [핵심] CPU의 IDTR 레지스터에 테이블 주소를 등록
    ret                 ; 다시 C언어(init_gdt 함수)로 복귀

; --------------------------------------------
; 공통 처리 루틴 (모든 ISR이 여기를 거침)
; --------------------------------------------
isr_common_stub:
    pusha               ; 모든 범용 레지스터 저장 (eax, ebx...)
    
    mov ax, ds          ; 데이터 세그먼트 저장
    push eax

    mov ax, 0x10        ; 커널 데이터 세그먼트(0x10) 로드
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    call isr_handler    ; C언어 함수 호출! (registers_t 구조체가 인자로 전달됨)

    pop eax             ; 데이터 세그먼트 복구
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    
    popa                ; 레지스터 복구
    add esp, 8          ; 스택 정리 (에러 코드, 인터럽트 번호 제거)
    sti                 ; 인터럽트 다시 허용
    iret                ; 인터럽트 종료! (원래 위치로 복귀)

; ============================================
; CPU 예외 핸들러 (ISR 0~31)
; ============================================

; 0~7: 에러 코드 없음
ISR_NOERRCODE 0     ; Divide by Zero
ISR_NOERRCODE 1     ; Debug
ISR_NOERRCODE 2     ; Non-Maskable Interrupt
ISR_NOERRCODE 3     ; Breakpoint
ISR_NOERRCODE 4     ; Overflow
ISR_NOERRCODE 5     ; Bound Range Exceeded
ISR_NOERRCODE 6     ; Invalid Opcode
ISR_NOERRCODE 7     ; Device Not Available

; 8: 에러 코드 있음
ISR_ERRCODE 8       ; Double Fault

; 9: 에러 코드 없음
ISR_NOERRCODE 9     ; Coprocessor Segment Overrun

; 10~14: 에러 코드 있음
ISR_ERRCODE 10      ; Invalid TSS
ISR_ERRCODE 11      ; Segment Not Present
ISR_ERRCODE 12      ; Stack-Segment Fault
ISR_ERRCODE 13      ; General Protection Fault
ISR_ERRCODE 14      ; Page Fault

; 15~16: 에러 코드 없음
ISR_NOERRCODE 15    ; Reserved
ISR_NOERRCODE 16    ; x87 FPU Error

; 17: 에러 코드 있음
ISR_ERRCODE 17      ; Alignment Check

; 18~31: 에러 코드 없음
ISR_NOERRCODE 18    ; Machine Check
ISR_NOERRCODE 19    ; SIMD Floating-Point Exception
ISR_NOERRCODE 20    ; Virtualization Exception
ISR_NOERRCODE 21    ; Reserved
ISR_NOERRCODE 22    ; Reserved
ISR_NOERRCODE 23    ; Reserved
ISR_NOERRCODE 24    ; Reserved
ISR_NOERRCODE 25    ; Reserved
ISR_NOERRCODE 26    ; Reserved
ISR_NOERRCODE 27    ; Reserved
ISR_NOERRCODE 28    ; Reserved
ISR_NOERRCODE 29    ; Reserved
ISR_NOERRCODE 30    ; Reserved
ISR_NOERRCODE 31    ; Reserved


; [추가] 타이머 인터럽트 (IRQ 0 -> Int 32)
global irq0
irq0:
    cli
    push byte 0
    push byte 32         ; 인터럽트 번호 32번 (타이머)
    jmp irq_common_stub

; [추가] 키보드 인터럽트 핸들러 (IRQ 1 -> Int 33)
global irq1
irq1:
    cli
    push byte 0          ; 에러 코드 없음
    push byte 33         ; 인터럽트 번호 33번 (키보드)
    jmp irq_common_stub

global irq2
irq2:
    cli
    push byte 0
    push byte 34
    jmp irq_common_stub

global irq3
irq3:
    cli
    push byte 0
    push byte 35
    jmp irq_common_stub

global irq4
irq4:
    cli
    push byte 0
    push byte 36
    jmp irq_common_stub

global irq5
irq5:
    cli
    push byte 0
    push byte 37
    jmp irq_common_stub

global irq6
irq6:
    cli
    push byte 0
    push byte 38
    jmp irq_common_stub

global irq7
irq7:
    cli
    push byte 0
    push byte 39    ; Spurious IRQ (Master)
    jmp irq_common_stub

global irq8
irq8:
    cli
    push byte 0
    push byte 40
    jmp irq_common_stub

global irq9
irq9:
    cli
    push byte 0
    push byte 41
    jmp irq_common_stub

global irq10
irq10:
    cli
    push byte 0
    push byte 42
    jmp irq_common_stub

global irq11
irq11:
    cli
    push byte 0
    push byte 43
    jmp irq_common_stub

global irq12
irq12:
    cli
    push byte 0
    push byte 44
    jmp irq_common_stub

global irq13
irq13:
    cli
    push byte 0
    push byte 45
    jmp irq_common_stub

global irq14
irq14:
    cli
    push byte 0
    push byte 46
    jmp irq_common_stub

global irq15
irq15:
    cli
    push byte 0
    push byte 47    ; Spurious IRQ (Slave)
    jmp irq_common_stub


; [추가] IRQ 공통 처리 루틴 (ISR이랑 거의 비슷한데 함수 이름만 다름)
irq_common_stub:
    pusha
    mov ax, ds
    push eax
    
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    call irq_handler     ; [중요] C언어에서 'irq_handler'라는 함수를 새로 만들 겁니다.

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa
    add esp, 8
    sti
    iret