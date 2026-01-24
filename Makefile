# 컴파일러 설정 (32비트 모드 강제)
CC = gcc
CFLAGS = -m32 -ffreestanding -fno-pie -c
LDFLAGS = -m elf_i386 -Ttext 0x1000 --oformat binary

all: os-image.bin

# 1. OS 이미지 = 부트로더 + 커널(C언어 합체본)
os-image.bin: boot.bin kernel.bin
	cat boot.bin kernel.bin > os-image.bin

# 2. 커널 합체 (Entry + C) -> 실행 파일(bin) 생성
kernel.bin: kernel_entry.o kernel.o
	ld $(LDFLAGS) -o kernel.bin kernel_entry.o kernel.o

# 3. C언어 컴파일 (c -> o)
kernel.o: kernel.c
	$(CC) $(CFLAGS) kernel.c -o kernel.o

# 4. 진입점 조립 (asm -> o)
# (주의: 여기서는 elf 형식을 써야 C언어랑 합쳐집니다)
kernel_entry.o: kernel_entry.asm
	nasm -f elf kernel_entry.asm -o kernel_entry.o

# 5. 부트로더 조립
boot.bin: boot.asm
	nasm -f bin boot.asm -o boot.bin

# 실행
run: os-image.bin
	qemu-system-x86_64 -fda os-image.bin 

clean:
	rm -f *.bin *.o