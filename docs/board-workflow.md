# Build and run on the DTEK-V

[Project overview](../README.md) · [Native filter gallery](../README.md#run-the-gallery)

Run the commands below from the repository root. The host converts the image to raw RGB and sends the pixels and PNG header to the board over JTAG.

## Requirements

- DTEK-V board and its JTAG connection
- RISC-V cross-compilation toolchain (`riscv32-unknown-elf-`)
- DTEK-V utilities (`dtekv-upload`, `dtekv-run`, `dtekv-download`)
- Quartus JTAG utilities
- Bash, Make, ImageMagick (`convert`), and `xxd`

Make sure the relevant tool directories are available in your PATH.

## 1. Check the board connection and choose an image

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

## 2. Build the application and prepare image data

```bash
make
head -c 24 "$INPUT" > png_header.bin
convert "$INPUT" -alpha off -colorspace sRGB -depth 8 RGB:input.rgb
```

The build creates `main.bin`, `main.elf` and a disassembly listing. Use `make clean` to remove build products without deleting the documentation, source files, images or platform library.

## 3. Upload and execute

```bash
dtekv-upload png_header.bin 0x02000000
dtekv-upload input.rgb 0x02000100
dtekv-run main.bin
```

Select a filter, press the button, and repeat as desired. The board displays BUSY while processing and DONE afterward. Performance counters are printed to the terminal.

To finish, turn the physical switch **SW9** on and press the button. When the display shows OUTPUT and the terminal prints `Output is ready`, stop the host runner with Ctrl+C. Do not reset or power off the board before downloading the output.

## 4. Download and reconstruct the processed image

```bash
dtekv-download output.rgb 0x03000000 "$IMAGE_SIZE"
convert -size "${WIDTH}x${HEIGHT}" -depth 8 RGB:output.rgb output.png
```

The expected result is a viewable PNG with the same width and height as the input, containing the accumulated effect of the selected filters. For a meaningful before-and-after comparison, retain the original PNG and open it alongside the generated `output.png`.

## Memory layout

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

Apply the values in each sequence one at a time.

| Use case | Filter sequence |
| --- | --- |
| Photo enhancement | 11 → 1 |
| Document enhancement | 0 → 1 → 11 → 10 |
| Edge detection | 0 → 3 → 10 |
| Embossed artwork | 11 → 2 |
| High-contrast black and white | 9 → 11 → 10 |

## Performance analysis

The firmware prints the following counters after each selected filter: cycles, retired instructions, memory instructions, instruction/data cache misses and stalls, data-hazard stalls and ALU stalls. To compare algorithms, use the same source image, run each filter independently, and record the counters. Keep the recorded counter output with the source image and switch values.

[Original lab workflow](original-workflow.txt)
