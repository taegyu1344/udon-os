# 1. 소스 파일 검색 (wildcard 사용)
# kernel, drivers, cpu 폴더에 있는 모든 .c 파일을 찾습니다.
C_SOURCES = $(wildcard kernel/*.c drivers/*.c cpu/*.c)
HEADERS = $(wildcard include/*.h kernel/*.h drivers/*.h cpu/*.h)

# 2. 오브젝트 파일 리스트 생성
# .c 파일을 .o로 바꿉니다.
OBJ = $(C_SOURCES:.c=.o)

# 3. 컴파일러/링커 설정
CC = gcc
GDB = gdb
# -m32: 32비트 모드 강제 (64비트 OS에서 개발 시 필수) -Iinclude: 이제 #include "types.h"라고만 써도 include 폴더에서 찾아옴
CFLAGS = -g -m32 -ffreestanding -fno-pie -fno-stack-protector -Iinclude
# 링커도 32비트 모드로
LDFLAGS = -m elf_i386 

# 기본 타겟
all: os-image.bin

# QEMU 실행 타겟 (make run)
run: all
	qemu-system-i386 -fda os-image.bin

# --- 빌드 규칙 ---

# 4. 최종 OS 이미지 생성 (부트로더 + 커널)
os-image.bin: boot/boot.bin kernel.bin
	cat $^ > os-image.bin

# 5. 커널 바이너리 생성 (링킹)
# 중요: 가장 먼저 실행될 boot/kernel_entry.o를 맨 앞에 둬야 합니다!
kernel.bin: boot/kernel_entry.o ${OBJ}
	ld $(LDFLAGS) -o $@ -Ttext 0x1000 $^ --oformat binary

# 6. 부트로더 어셈블 (Raw Binary)
boot/boot.bin: boot/boot.asm
	nasm $< -f bin -I boot/ -o $@

# 7. 커널 진입점 어셈블 (ELF)
boot/kernel_entry.o: boot/kernel_entry.asm
	nasm $< -f elf -I boot/ -o $@

# 8. C 소스 파일 컴파일 규칙 (모든 폴더 공통 적용)
# drivers나 cpu 폴더에 파일을 만들어도 알아서 컴파일해줍니다.
%.o: %.c ${HEADERS}
	$(CC) $(CFLAGS) -c $< -o $@

# 9. 청소 (make clean)
clean:
	rm -rf *.bin *.o os-image.bin
	rm -rf kernel/*.o boot/*.bin boot/*.o drivers/*.o cpu/*.o