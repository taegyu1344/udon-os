[bits 32]
[extern main]   ; C언어 파일에 있는 'main' 함수를 가져옴

call main       ; main 함수 실행!
jmp $           ; 끝나면 무한 루프