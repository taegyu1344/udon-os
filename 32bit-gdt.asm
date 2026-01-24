; GDT (Global Descriptor Table) 정의
gdt_start:

; 1. 널 디스크립터 (무조건 맨 앞은 0으로 비워둬야 함 - 인텔 규칙)
gdt_null:
    dd 0x0
    dd 0x0

; 2. 커널 코드 세그먼트 (Kernel Code Segment)
;    - base: 0x0, limit: 0xfffff (4GB 전체 사용)
;    - flags: 실행 가능, 읽기 전용
gdt_code:
    dw 0xffff       ; Limit (0-15 bits)
    dw 0x0          ; Base (0-15 bits)
    db 0x0          ; Base (16-23 bits)
    db 10011010b    ; Flags (present, ring0, code, readable)
    db 11001111b    ; Flags (granularity, 32-bit) + Limit (16-19 bits)
    db 0x0          ; Base (24-31 bits)

; 3. 커널 데이터 세그먼트 (Kernel Data Segment)
;    - base: 0x0, limit: 0xfffff
;    - flags: 읽기/쓰기 가능
gdt_data:
    dw 0xffff       ; Limit (0-15 bits)
    dw 0x0          ; Base (0-15 bits)
    db 0x0          ; Base (16-23 bits)
    db 10010010b    ; Flags (present, ring0, data, writable)
    db 11001111b    ; Flags (granularity, 32-bit) + Limit (16-19 bits)
    db 0x0          ; Base (24-31 bits)

gdt_end:

; GDT 디스크립터 (CPU에게 이 표가 어디 있고 크기가 얼만지 알려주는 구조체)
gdt_descriptor:
    dw gdt_end - gdt_start - 1 ; 크기 (Size)
    dd gdt_start               ; 시작 주소 (Start Address)

; 상수로 정의 (나중에 편하게 쓰려고)
CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start