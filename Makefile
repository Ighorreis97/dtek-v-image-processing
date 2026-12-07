TOOLCHAIN ?= riscv32-unknown-elf-
CFLAGS ?= -Wall -nostdlib -O3 -mabi=ilp32 -march=rv32imzicsr -fno-builtin
HOST_CC ?= cc
HOST_CFLAGS ?= -std=c99 -Wall -Wextra -O2

OBJECTS := boot.o main.o filters.o image.o dtekv-lib.o
LINKER := dtekv-script.lds

.PHONY: build run clean host-test

build: main.bin main.elf.txt

%.o: %.c
	$(TOOLCHAIN)gcc $(CFLAGS) -c $< -o $@

boot.o: boot.S
	$(TOOLCHAIN)gcc $(CFLAGS) -c $< -o $@

main.o: dtekv-lib.h filters.h image.h
filters.o: filters.h image.h
image.o: image.h
dtekv-lib.o: dtekv-lib.h

# The linker script loads boot.o through STARTUP(boot.o).
main.elf: $(OBJECTS) $(LINKER) softfloat.a
	$(TOOLCHAIN)ld -o $@ -T $(LINKER) $(filter-out boot.o,$(OBJECTS)) softfloat.a

main.bin: main.elf
	$(TOOLCHAIN)objcopy --output-target binary $< $@

main.elf.txt: main.elf
	$(TOOLCHAIN)objdump -D $< > $@

run: main.bin
	dtekv-run main.bin

# Pure image algorithms can be tested without RISC-V hardware.
host-test: tests/filter_tests
	./tests/filter_tests

tests/filter_tests: tests/filter_tests.c filters.c filters.h image.c image.h
	$(HOST_CC) $(HOST_CFLAGS) -I. tests/filter_tests.c filters.c image.c -lm -o $@

clean:
	rm -f $(OBJECTS) main.elf main.bin main.elf.txt tests/filter_tests
