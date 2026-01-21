[org 0x7c00] 

start:
    xor ax, ax      ; ax 레지스터를 0으로 만듦
    mov ds, ax      ; ds(데이터 세그먼트)를 0으로 설정 (여기가 문제였음!)
    mov es, ax      ; es도 0으로 설정
    
    mov si, msg     ; 메시지 주소 가져오기
    call print_string

hang:
    jmp hang        ; 무한 루프 (꺼지지 않게 잡고 있기)

print_string:
    mov ah, 0x0e    ; BIOS 텔레타이프 출력 모드
.next:
    lodsb           ; 글자 하나 읽어옴
    cmp al, 0       ; 끝(0)인지 확인
    je .done
    int 0x10        ; 화면에 출력!
    jmp .next
.done:
    ret

msg db 'Hello, My OS!', 0xA, 0xD, 0  ; 출력할 메시지 (0xA, 0xD는 줄바꿈)

times 510-($-$$) db 0
dw 0xaa55       ; 부팅 서명
