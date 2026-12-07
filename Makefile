TOOLCHAIN ?= riscv32-unknown-elf-
CFLAGS ?= -Wall -nostdlib -O3 -mabi=ilp32 -march=rv32imzicsr -fno-builtin
HOST_CC ?= cc
HOST_CFLAGS ?= -std=c99 -Wall -Wextra -O2

PLATFORM := platform/dtek-v
OBJECTS := boot.o main.o filters.o image.o dtekv-lib.o
LINKER := $(PLATFORM)/dtekv-script.lds
PLATFORM_LIBRARY := $(PLATFORM)/softfloat.a
FILTER_SOURCES := src/filters.c src/image.c
FILTER_HEADERS := src/filters.h src/image.h

.PHONY: build run clean host-test host-demo

build: main.bin main.elf.txt

%.o: src/%.c
	$(TOOLCHAIN)gcc $(CFLAGS) -I$(PLATFORM) -c $< -o $@

boot.o: $(PLATFORM)/boot.S
	$(TOOLCHAIN)gcc $(CFLAGS) -c $< -o $@

dtekv-lib.o: $(PLATFORM)/dtekv-lib.c $(PLATFORM)/dtekv-lib.h
	$(TOOLCHAIN)gcc $(CFLAGS) -c $< -o $@

main.o: $(PLATFORM)/dtekv-lib.h $(FILTER_HEADERS)
filters.o: $(FILTER_HEADERS)
image.o: src/image.h

# The linker script still loads the root-level boot.o through STARTUP(boot.o).
main.elf: $(OBJECTS) $(LINKER) $(PLATFORM_LIBRARY)
	$(TOOLCHAIN)ld -o $@ -T $(LINKER) $(filter-out boot.o,$(OBJECTS)) $(PLATFORM_LIBRARY)

main.bin: main.elf
	$(TOOLCHAIN)objcopy --output-target binary $< $@

main.elf.txt: main.elf
	$(TOOLCHAIN)objdump -D $< > $@

run: main.bin
	dtekv-run main.bin

host-test: tests/filter_tests
	./tests/filter_tests

host-demo: host-demo/filter-gallery

tests/filter_tests: tests/filter_tests.c $(FILTER_SOURCES) $(FILTER_HEADERS)
	$(HOST_CC) $(HOST_CFLAGS) -Isrc $< $(FILTER_SOURCES) -lm -o $@

host-demo/filter-gallery: host-demo/gallery.c $(FILTER_SOURCES) $(FILTER_HEADERS)
	$(HOST_CC) $(HOST_CFLAGS) -Isrc $< $(FILTER_SOURCES) -lm -o $@

clean:
	rm -f $(OBJECTS) main.elf main.bin main.elf.txt tests/filter_tests host-demo/filter-gallery
