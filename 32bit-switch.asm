[bits 16]
switch_to_pm:
    cli                     ; 1. 인터럽트 끄기 (변신 중에 방해받으면 안 됨!)
    lgdt [gdt_descriptor]   ; 2. GDT(메모리 지도) 로드하기

    mov eax, cr0
    or eax, 0x1             ; 3. CPU의 제어 레지스터(CR0)의 1번째 비트를 1로 켬
    mov cr0, eax            ;    --> "32비트 보호 모드 발동!"

    jmp CODE_SEG:init_pm    ; 4. 파이프라인 초기화를 위해 멀리 점프 (32비트 코드로 이동)

[bits 32]
; 여기서부터는 32비트 세상입니다!
init_pm:
    mov ax, DATA_SEG        ; 5. 데이터 세그먼트 레지스터들을 GDT에 맞게 초기화
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000        ; 6. 스택 위치를 안전한 곳으로 이동 (32비트니까 넉넉하게)
    mov esp, ebp

    call BEGIN_PM           ; 7. 드디어 32비트 함수 호출!