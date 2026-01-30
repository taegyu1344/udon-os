void isr_handler(struct regs *r) {
    // (임시) 화면에 "Interrupt!" 출력
    // 나중에 VGA 드라이버로 대체 예정
    char *vga = (char *)0xB8000;
    vga[0] = 'I';
    vga[1] = 0x0F;
    vga[2] = 'n';
    vga[3] = 0x0F;
    vga[4] = 't';
    vga[5] = 0x0F;
    vga[6] = 'e';
    vga[7] = 0x0F;
    vga[8] = 'r';
    vga[9] = 0x0F;
    vga[10] = 'r';
    vga[11] = 0x0F;
    vga[12] = 'u';
    vga[13] = 0x0F;
    vga[14] = 'p';
    vga[15] = 0x0F;
    vga[16] = 't';
    vga[17] = 0x0F;
    vga[18] = '!';
    vga[19] = 0x0F;
}

