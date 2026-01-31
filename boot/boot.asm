[org 0x7c00]

    ; 1. 스택 초기화 (16비트 모드)
    mov bp, 0x9000
    mov sp, bp

    mov si, msg_real_mode
    call print_string

    ; 2. 커널 읽어오기 (디스크 -> 메모리 0x1000)
    call load_kernel

    ; 3. 32비트 보호 모드로 전환! (돌아오지 않음)
    call switch_to_pm

    jmp $

; --- 파일 포함 (아까 만든 부품들) ---
%include "32bit-gdt.asm"
%include "32bit-switch.asm"

[bits 16]
; --- 16비트 함수들 (BIOS 사용) ---
load_kernel:
    mov si, msg_load_kernel
    call print_string

    mov bx, 0x1000      ; 저장할 위치
    mov dh, 50          ; 읽을 섹터 수 (넉넉하게 50개)
    mov dl, [BOOT_DRIVE]; 드라이브 번호
    
    mov ah, 0x02        ; BIOS 읽기
    mov al, dh
    mov ch, 0x00
    mov dh, 0x00
    mov cl, 0x02        ; 2번째 섹터부터
    int 0x13
    
    jc disk_error
    ret

disk_error:
    mov si, msg_disk_error
    call print_string
    jmp $

print_string:
    mov ah, 0x0e
.loop:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .loop
.done:
    ret

msg_real_mode   db 'Started in 16-bit Real Mode', 0xA, 0xD, 0
msg_load_kernel db 'Loading Kernel...', 0xA, 0xD, 0
msg_disk_error  db 'Disk Error!', 0
BOOT_DRIVE      db 0

; --- 32비트 진입점 (switch_to_pm에서 여기로 점프함) ---
[bits 32]
BEGIN_PM:
    ; 4. 이제 32비트입니다!
    ; 0x1000번지에 로딩해둔 커널 실행
    call 0x1000
    jmp $

; --- 부트 서명 ---
times 510-($-$$) db 0
dw 0xaa55
