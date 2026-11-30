# DTEK-V Image Processing

A bare-metal image-processing application for the DTEK-V RISC-V development board, developed as part of the IS1200 Computer Hardware Engineering course at KTH Royal Institute of Technology.

The application processes RGB images directly on the board, supports 12 selectable image filters, and reports hardware performance counters for each filter execution. Users interact with the application through physical switches, LEDs, a push button and seven-segment displays.

## Key features

- **12 image filters:** 3×3 and 5×5 convolution-based filters, plus pixel-level transformations.
- **Filter chaining:** apply multiple filters sequentially using two alternating image buffers.
- **Bare-metal hardware interaction:** memory-mapped switches, LEDs, button and seven-segment displays.
- **Performance instrumentation:** RISC-V control and status registers (CSRs) provide cycle counts, retired instructions, memory instructions, cache misses and pipeline stall statistics.
- **Host-to-board image pipeline:** transfer raw RGB data to the board over JTAG, process it, and reconstruct a PNG on the host.

## System architecture

```text
Host computer
  PNG image
      |
      v
  PNG header + raw RGB pixels
      | JTAG upload
      v
DTEK-V RISC-V board
  Read width and height from header
      |
      v
  Select filter using switches
      |
      v
  Process pixels --> swap input/output buffers
      |                    |
      |<-- repeat filters --+
      |
      v
  Final RGB output + performance statistics
      | JTAG download
      v
Host computer
  Reconstruct output PNG
```

The board operates on uncompressed RGB pixels rather than decoding the complete PNG file. The host prepares the pixel data and supplies the PNG header separately.

### Memory layout

| Address | Purpose |
| --- | --- |
| `0x02000000` | PNG header |
| `0x02000100` | Initial RGB input buffer |
| `0x03000000` | Initial output buffer and final download location |

The input and output buffers alternate after each filter, allowing filters to be chained without allocating a new image buffer for every operation.

## Available filters

Select the **numeric value** of the filter using the board's switches (in binary), then press the button.

| Value | Filter | Value | Filter |
| --- | --- | --- | --- |
| 0 | Gaussian blur 3×3 | 6 | Grayscale emboss 5×5 |
| 1 | Sharpen 3×3 | 7 | Sobel edge detection 5×5 |
| 2 | Grayscale emboss 3×3 | 8 | Negative |
| 3 | Sobel edge detection 3×3 | 9 | Grayscale |
| 4 | Gaussian blur 5×5 | 10 | Threshold |
| 5 | Sharpen 5×5 | 11 | Automatic contrast |

Example filter sequences (apply each value separately and in order):

| Use case | Filter sequence |
| --- | --- |
| Photo enhancement | 11 → 1 |
| Document enhancement | 0 → 1 → 11 → 10 |
| Edge detection | 0 → 3 → 10 |
| Embossed artwork | 11 → 2 |
| High-contrast black and white | 9 → 11 → 10 |

## Build and run

### Requirements

- DTEK-V board and its JTAG connection
- RISC-V cross-compilation toolchain (`riscv32-unknown-elf-`)
- DTEK-V utilities (`dtekv-upload`, `dtekv-run`, `dtekv-download`)
- Quartus JTAG utilities
- Bash, Make, ImageMagick (`convert`), and `xxd`

Make sure the relevant tool directories are available in your PATH.

### 1. Check the board connection and choose an image

```bash
jtagconfig
INPUT="char64.png"

WIDTH_HEX=$(xxd -p -s 16 -l 4 "$INPUT")
HEIGHT_HEX=$(xxd -p -s 20 -l 4 "$INPUT")
WIDTH=$((16#$WIDTH_HEX))
HEIGHT=$((16#$HEIGHT_HEX))
IMAGE_SIZE=$((WIDTH * HEIGHT * 3))
```

Use a PNG image that fits in the board's image buffers. The current program checks the image byte count against the available input-buffer address range.

### 2. Build the application and prepare image data

```bash
make
head -c 24 "$INPUT" > png_header.bin
convert "$INPUT" -alpha off -colorspace sRGB -depth 8 RGB:input.rgb
```

Note: the existing Makefile's clean target removes root-level `*.txt`, `*.bin`, `*.elf` and `*.o` files, including the original `readme.txt`. This Markdown README is unaffected.

### 3. Upload and execute

```bash
dtekv-upload png_header.bin 0x02000000
dtekv-upload input.rgb 0x02000100
dtekv-run main.bin
```

Select a filter, press the button, and repeat as desired. The board displays BUSY while processing and DONE afterward. Performance counters are printed to the terminal.

To finish, turn the physical switch **SW9** on and press the button. When the display shows OUTPUT and the terminal prints `Output is ready`, stop the host runner with Ctrl+C. Do not reset or power off the board before downloading the output.

### 4. Download and reconstruct the processed image

```bash
dtekv-download output.rgb 0x03000000 "$IMAGE_SIZE"
convert -size "${WIDTH}x${HEIGHT}" -depth 8 RGB:output.rgb output.png
```

## Source code overview

| File | Responsibility |
| --- | --- |
| [main.c](main.c) | Application control flow, hardware I/O, image buffers and performance counters |
| [filters.c](filters.c) / [filters.h](filters.h) | Convolution routines and image transformations |
| [image.c](image.c) / [image.h](image.h) | Image-related helper code |
| [dtekv-lib.c](dtekv-lib.c) / [dtekv-lib.h](dtekv-lib.h) | DTEK-V platform support |
| [boot.S](boot.S) | Assembly startup code |
| [dtekv-script.lds](dtekv-script.lds) | Linker script |
| [Makefile](Makefile) | Cross-compilation and binary generation |

## Engineering concepts demonstrated

- Embedded C and RISC-V assembly
- Memory-mapped I/O and low-level hardware control
- Digital image processing and matrix convolution
- Buffer management and pointer manipulation
- Hardware performance measurement and computer architecture
- Cross-compilation, linking and JTAG-based deployment

## Academic context and attribution

KTH Royal Institute of Technology — IS1200 Computer Hardware Engineering.

This repository contains course-provided platform code as well as project implementation code. See [COPYING](COPYING) for the existing copyright notices and redistribution terms.
