KERNEL_SECTORS = 32

CC=gcc

CFLAGS= -m32 \
  -ffreestanding \
  -fno-pie \
  -fno-stack-protector \
  -fno-asynchronous-unwind-tables \
  -std=c2x \
  -O2 \
  -Wall -Wextra \
  -I ./src/kernel

C_SRCS = $(shell find ./src/kernel -name '*.c')
C_OBJS = $(patsubst ./src/%.c,./out/%.o,$(C_SRCS))

ASM_SRCS = $(shell find ./src/kernel -name '*.asm' ! -name 'entrypoint.asm')
ASM_OBJS = $(patsubst ./src/%.asm,./out/%.o,$(ASM_SRCS))

OBJS = ./out/kernel/entrypoint.o $(ASM_OBJS) $(C_OBJS)

.PHONY: run clean

./out/os.img: ./out/boot/bootloader.bin ./out/kernel/kmain.bin
	cat $^ > $@
	truncate -s $$(( (1 + $(KERNEL_SECTORS)) * 512 )) $@

./out/boot/bootloader.bin: ./src/boot/bootloader.asm
	mkdir -p ./out/boot
	nasm -f bin ./src/boot/bootloader.asm -o ./out/boot/bootloader.bin

./out/%.o: ./src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $^ -o $@

./out/%.o: ./src/%.asm
	mkdir -p $(dir $@)
	nasm -f elf32 $^ -o $@

out/kernel/kmain.elf: $(OBJS) src/kernel/linker.ld
	ld -m elf_i386 -T src/kernel/linker.ld -o $@ $(OBJS)

out/kernel/kmain.bin: out/kernel/kmain.elf
	objcopy -O binary $< $@

run: ./out/os.img
	qemu-system-x86_64 -drive format=raw,file=$^ -no-reboot -d int

clean:
	rm -rf ./out
