// kernel.c

// ❌ (삭제) 전역 변수 제거
// char* video_memory = (char*) 0xb8000;

// ✅ (추가) 매크로 상수로 변경 (이건 메모리 공간을 차지하지 않음!)
#define VIDEO_MEMORY ((volatile char*) 0xb8000)

void clear_screen() {
    // 사용법은 똑같음
    int screen_size = 80 * 25;
    int i;
    for (i = 0; i < screen_size * 2; i += 2) {
        VIDEO_MEMORY[i] = ' ';
        VIDEO_MEMORY[i + 1] = 0x0F; 
    }
}

void print_string(char* string, int x, int y, char color) {
    int i = 0;
    while (string[i] != 0) {
        // 계산식도 그대로 사용 가능
        int offset = (y * 80 + x + i) * 2;
        VIDEO_MEMORY[offset] = string[i];
        VIDEO_MEMORY[offset + 1] = color;
        i++;
    }
}

void main() {
    clear_screen();
    print_string("Fixed Global Issue!", 0, 0, 0x02);
}