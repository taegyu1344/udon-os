[bits 32]       ; 이제 32비트 세상입니다!
[org 0x1000]    ; 메모리 0x1000번지에 로딩됨

kernel_entry:
    ; 비디오 메모리 주소(0xb8000)에 직접 글자를 씁니다.
    mov edi, 0xb8000    
    
    ; 화면 왼쪽 맨 위에 'K' (Kernel) 라고 찍기
    mov byte [edi], 'K'     ; 글자 'K'
    mov byte [edi+1], 0x0f  ; 색상 (검은 배경, 흰 글씨)
    
    ; 그 옆에 'e' 찍기
    mov byte [edi+2], 'e'
    mov byte [edi+3], 0x0f

    ; 그 옆에 'r' 찍기
    mov byte [edi+4], 'r'
    mov byte [edi+5], 0x0f

    jmp $   ; 무한 대기