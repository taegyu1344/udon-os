[bits 32]
[extern main]       ; C언어 커널의 main 함수 위치를 가져옴
[extern irq_handler]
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



; [추가] C언어 핸들러 함수 가져오기
[extern isr_handler]

; --------------------------------------------
; 0번 인터럽트 (Divide by Zero) 전용 핸들러
; --------------------------------------------
[global isr0]
isr0:
    cli                 ; 처리 중엔 다른 인터럽트 금지
    push byte 0         ; 에러 코드가 없는 예외라 0을 임의로 넣음 (Dummy)
    push byte 0         ; 인터럽트 번호 "0"번
    jmp isr_common_stub ; 공통 처리 루틴으로 이동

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