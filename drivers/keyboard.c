#include "../include/ports.h"
#include "../include/screen.h"
#include "../include/isr.h" // registers_t 정의 필요

// 스캔 코드 -> 아스키 코드 변환 테이블 (일부분만 구현)
// 예: 0x1E(30번째) -> 'a'
char key_chars[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',   
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',   
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*',
    0, ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '-', 0, 0, 0, '+'
};

void print_letter(uint8_t scancode) {
    // 스캔 코드의 최상위 비트가 1이면 "키를 뗐다(Key Release)"는 뜻 -> 무시
    if (scancode > 128) return;

    // 배열에서 문자를 찾아서 출력
    char letter = key_chars[scancode];
    
    // 문자가 정의되어 있으면 화면에 출력
    if (letter != 0) {
        char str[2] = {letter, '\0'}; // 문자열로 변환
        print_string(str, -1, -1, 0x07); // -1, -1은 "현재 커서 위치에 출력해라"는 뜻(screen.c 수정 필요할 수도 있음)
        // 일단은 테스트를 위해 위치를 고정하거나, screen.c 기능을 개선해야 합니다.
        // 여기서는 간단히:
        // print_string() 함수가 좌표를 직접 받으므로, 일단 하드코딩된 위치는 끄고
        // 아래 ISR에서 직접 처리하도록 하겠습니다.
    }
}