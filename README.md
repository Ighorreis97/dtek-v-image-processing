# DTEK-V Image Processing

[![Host filter tests](https://github.com/Ighorreis97/dtek-v-image-processing/actions/workflows/host-tests.yml/badge.svg)](https://github.com/Ighorreis97/dtek-v-image-processing/actions/workflows/host-tests.yml)

[Engineering portfolio](https://github.com/Ighorreis97) · Embedded systems · C · RISC-V

A bare-metal image-processing application for the DTEK-V RISC-V development board, developed as part of the IS1200 Computer Hardware Engineering course at KTH Royal Institute of Technology.

The application processes RGB images directly on the board, supports 12 selectable image filters, and reports hardware performance counters for each filter execution. Users interact with the application through physical switches, LEDs, a push button and seven-segment displays.

## Key features

- **12 image filters:** 3×3 and 5×5 convolution-based filters, plus pixel-level transformations.
- **Filter chaining:** apply multiple filters sequentially using two alternating image buffers.
- **Bare-metal hardware interaction:** memory-mapped switches, LEDs, button and seven-segment displays.
- **Performance instrumentation:** RISC-V control and status registers (CSRs) provide cycle counts, retired instructions, memory instructions, cache misses and pipeline stall statistics.
- **Host-to-board image pipeline:** transfer raw RGB data to the board over JTAG, process it, and reconstruct a PNG on the host.

## Project results — physical hardware demonstration

These photographs were taken during testing of the actual DTEK-V image-processing project. They show images transferred to the board, transformed by the embedded C application, downloaded as raw RGB data and reconstructed as PNG files on the host computer.

### Before and after: outline / sketch effect

![Processed Charizard image on the left and original color image on the right](charizard-outline-comparison.jpg)

The processed image emphasizes contours and suppresses much of the original shading, producing a sketch-like appearance. Sobel edge detection highlights changes in pixel intensity; combining edge detection with other filters can produce artistic outlines.

### Before and after: grayscale emboss

![Embossed cat image on the left and original cat photograph on the right](cat-emboss-comparison.jpg)

Emboss convolution emphasizes directional changes in intensity, creating a relief-like appearance. Fine textures, such as the cat's fur, become more prominent while the original colors are replaced by grayscale tones. The application supports both 3×3 and 5×5 emboss kernels.

### Additional processing results

| Edge detail | High-contrast black and white | Color inversion appearance |
| :---: | :---: | :---: |
| <img src="cat-edge-detail.jpg" alt="Edge-like detail in a processed cat image" width="270"> | <img src="kth-high-contrast.jpg" alt="High-contrast black-and-white KTH campus image" width="270"> | <img src="pixel-art-color-inversion.jpg" alt="Pixel art with inverted-looking colors" width="210"> |
| Edges and fine textures stand out against darker regions. | Thresholding separates dark and light areas, yielding a binary-looking image. | A negative transformation reverses RGB channel intensities, producing complementary-looking colors. |

The photos document the observed outputs, not controlled benchmarks. The exact filter indices, kernel sizes and order of operations used for each photograph were not recorded. The suggested sequences below are reproducible starting points for similar effects, not claims about the precise settings used in these photographs.

### Expected output by operation

| Operation | Expected visual result |
| --- | --- |
| Gaussian blur | Smooths local pixel variations and reduces fine detail. |
| Sharpen | Accentuates edges and local detail. |
| Grayscale emboss | Produces a gray, relief-like representation of directional intensity changes. |
| Sobel edge detection | Highlights boundaries and strong intensity transitions. |
| Negative | Reverses RGB channel intensities (255 minus the original value). |
| Grayscale | Removes color while retaining intensity information. |
| Threshold | Separates pixels into dark and light regions. |
| Automatic contrast | Stretches the intensity range to improve contrast when the input permits it. |

The output of each operation becomes the input to the next, so the selected order affects the final image. For example, grayscale → automatic contrast → threshold (9 → 11 → 10) is a starting point for high-contrast black-and-white results. The final image retains the input dimensions and is reconstructed on the host as `output.png`.

Additional input images, an archived output and a synthetic grayscale reference are available in [examples/](examples/README.md).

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
INPUT="examples/char64.png"

WIDTH_HEX=$(xxd -p -s 16 -l 4 "$INPUT")
HEIGHT_HEX=$(xxd -p -s 20 -l 4 "$INPUT")
WIDTH=$((16#$WIDTH_HEX))
HEIGHT=$((16#$HEIGHT_HEX))
IMAGE_SIZE=$((WIDTH * HEIGHT * 3))
```

Use a valid PNG image with positive dimensions and an RGB byte count no greater than 16,776,960 bytes (the distance between the input and output buffers). For 3×3 or 5×5 convolution filters, use images at least as large as the selected kernel. Use a fresh input upload for each independent run.

### 2. Build the application and prepare image data

```bash
make
head -c 24 "$INPUT" > png_header.bin
convert "$INPUT" -alpha off -colorspace sRGB -depth 8 RGB:input.rgb
```

The build creates `main.bin`, `main.elf` and a disassembly listing. Use `make clean` to remove build products without deleting the documentation, source files, images or platform library.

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

The expected result is a viewable PNG with the same width and height as the input, containing the accumulated effect of the selected filters. For a meaningful before-and-after comparison, retain the original PNG and open it alongside the generated `output.png`.

## Host-side tests

The pure C filter functions can be checked on a computer without the DTEK-V board:

```bash
make host-test
```

This requires a native C compiler and the standard C math library. The host regression suite checks all 12 selectable operations using small deterministic RGB fixtures, including both kernel sizes, clipping, border behavior and selected buffer-swapping behavior. [GitHub Actions](https://github.com/Ighorreis97/dtek-v-image-processing/actions) runs the suite in a normal native build and with AddressSanitizer and UndefinedBehaviorSanitizer. These are post-coursework, AI-assisted portfolio-maintenance tests; they do not exercise board I/O, JTAG transfer, hardware counters or the complete firmware.

## Performance analysis

The firmware prints the following counters after each selected filter: cycles, retired instructions, memory instructions, instruction/data cache misses and stalls, data-hazard stalls and ALU stalls. To compare algorithms, use the same source image, run each filter independently, and record the counters. No benchmark results are claimed here without recorded board measurements.

## Source code overview

| File | Responsibility |
| --- | --- |
| [main.c](main.c) | Application control flow, hardware I/O, image buffers and performance counters |
| [filters.c](filters.c) / [filters.h](filters.h) | Convolution routines and image transformations |
| [image.c](image.c) / [image.h](image.h) | Image-related helper code |
| [dtekv-lib.c](dtekv-lib.c) / [dtekv-lib.h](dtekv-lib.h) | DTEK-V platform support |
| [boot.S](boot.S) | Assembly startup code |
| [dtekv-script.lds](dtekv-script.lds) | Linker script |
| [Makefile](Makefile) | Cross-compilation, binary generation and host-side tests |
| [tests/](tests/filter_tests.c) | Deterministic host-side filter checks |
| [examples/](examples/README.md) | Input images, archived output and reference illustration |
| [docs/](docs/original-workflow.txt) | Original project workflow (historical reference; use this README for current commands) |

## Engineering concepts demonstrated

- Embedded C and RISC-V assembly
- Memory-mapped I/O and low-level hardware control
- Digital image processing and matrix convolution
- Buffer management and pointer manipulation
- Hardware performance measurement and computer architecture
- Cross-compilation, linking and JTAG-based deployment

## Academic context and attribution

KTH Royal Institute of Technology — IS1200 Computer Hardware Engineering.

This project was developed collaboratively by Ighor Halmenschlager and Raghav Vijay as part of the IS1200 Computer Hardware Engineering course at KTH Royal Institute of Technology.

This repository contains course-provided platform code as well as project implementation code. See [COPYING](COPYING) for the existing copyright notices and redistribution terms. Original example images may have separate rights. The repository does not imply ownership of course-provided platform code or third-party image assets.

## Mini-project report

See the [technical report notes](docs/mini-project-report.md) for the original project objectives, implementation, verification and individual contributions.
