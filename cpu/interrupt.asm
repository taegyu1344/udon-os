; cpu/interrupt.asm

[bits 32]
[extern isr_handler] ; 나중에 만들 C언어 함수 (여기서 호출함)

; ---------------------------------------------
; 1. 공통 처리 구간 (모든 인터럽트가 여기로 모임)
; ---------------------------------------------
isr_common_stub:
    pusha           ; 1. 모든 레지스터 저장 (EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI)

    mov ax, ds      ; 2. 데이터 세그먼트 위치 스택에 저장 (나중에 복구하기 위함)
    push eax

    mov ax, 0x10    ; 3. 커널 데이터 세그먼트(0x10) 로드 (커널 모드로 전환)
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    call isr_handler ; 4. C언어 핸들러 실행! (isr.c에 만들 예정)

    pop eax         ; 5. 원래 데이터 세그먼트 복구
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa            ; 6. 레지스터 복구
    add esp, 8      ; 7. 스택 정리 (에러코드, 인터럽트 번호 제거)
    iret            ; 8. 원래 하던 일로 복귀! (그냥 ret 아님)
                    ; iret는 인터럽트 처리 플래그(IF)와 직전의 코드 위치도 자동으로 복구해줌       

; ---------------------------------------------
; 2. 매크로 정의 (반복 작업을 줄이기 위함)
; ---------------------------------------------

; 에러 코드가 없는 인터럽트용 매크로 (0을 채워줌)
%macro ISR_NOERRCODE 1
  global isr%1
  isr%1:
    push byte 0     ; 더미 에러 코드
    push byte %1    ; 인터럽트 번호
    jmp isr_common_stub
%endmacro

; 에러 코드가 있는 인터럽트용 매크로 (CPU가 알아서 에러코드 넣음)
%macro ISR_ERRCODE 1
  global isr%1
  isr%1:
    push byte %1    ; 인터럽트 번호
    jmp isr_common_stub
%endmacro

; ---------------------------------------------
; 3. 실제 핸들러 정의 (0번 ~ 31번 예외) 
; 앞쪽 32칸은 CPU 예외 (Exception) 전용으로 약속됨
; 32번부터는 외부 장치 인터럽트 (IRQ)를 등록할 예정
; ---------------------------------------------
ISR_NOERRCODE 0   ; 0: Divide by Zero
ISR_NOERRCODE 1   ; 1: Debug
ISR_NOERRCODE 2   ; 2: Non Maskable Interrupt
ISR_NOERRCODE 3   ; 3: Breakpoint
ISR_NOERRCODE 4   ; 4: Overflow
ISR_NOERRCODE 5   ; 5: Bound Range Exceeded
ISR_NOERRCODE 6   ; 6: Invalid Opcode
ISR_NOERRCODE 7   ; 7: Device Not Available
ISR_ERRCODE   8   ; 8: Double Fault (에러코드 있음)
ISR_NOERRCODE 9   ; 9: Coprocessor Segment Overrun
ISR_ERRCODE   10  ; 10: Invalid TSS
ISR_ERRCODE   11  ; 11: Segment Not Present
ISR_ERRCODE   12  ; 12: Stack-Segment Fault
ISR_ERRCODE   13  ; 13: General Protection Fault (가장 중요!)
ISR_ERRCODE   14  ; 14: Page Fault
ISR_NOERRCODE 15  ; 15: Reserved
ISR_NOERRCODE 16  ; 16: x87 Floating-Point Exception
ISR_ERRCODE   17  ; 17: Alignment Check
ISR_NOERRCODE 18  ; 18: Machine Check
ISR_NOERRCODE 19  ; 19: SIMD Floating-Point Exception
; 20~31은 Reserved라 생략 (필요하면 추가)
ISR_NOERRCODE 20
ISR_NOERRCODE 21
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_NOERRCODE 29
ISR_NOERRCODE 30
ISR_NOERRCODE 31