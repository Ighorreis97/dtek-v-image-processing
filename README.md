# Image Filters on a RISC-V Board

We built a bare-metal C program that processes photos directly on the DTEK-V. The board's switches select one of 12 image operations, a button applies it, and the terminal reports hardware counters for each run. You can apply several filters in succession before downloading the result.

Built by [Ighor Halmenschlager Reis](https://github.com/Ighorreis97) and [Raghav Vijay](https://github.com/raghav-vjay) for KTH's IS1200 Computer Hardware Engineering course.

[![Host filter tests](https://github.com/Ighorreis97/dtek-v-image-processing/actions/workflows/host-tests.yml/badge.svg)](https://github.com/Ighorreis97/dtek-v-image-processing/actions/workflows/host-tests.yml) · [Run the gallery](#run-the-gallery) · [Build for the board](docs/board-workflow.md)

## All 12 filters on one image

[![Close-up of a cat and all 12 filter outputs, labeled by board switch value](docs/images/filter-gallery.jpg)](docs/images/filter-gallery.jpg)

Each operation starts with the same [close-up cat photo](examples/cat.png) from the project. Its fur and eye detail make the differences between blur, sharpening, emboss and edge detection visible. We compiled the [shared filter code](src/filters.c) for a computer and ran each operation once using the firmware's filter IDs and threshold value of 127.

### Sobel edge detection on a portrait

[![Original portrait beside the 3×3 Sobel result, with outlines around hair, clothing and the window frames](docs/images/portrait-sobel-comparison.jpg)](docs/images/portrait-sobel-comparison.jpg)

The right panel shows the output of the native C build for switch value `3`. The filter picks out details in the hair, clothing and window frames.

## Output from the physical board

| Grayscale emboss | Outline effect |
| --- | --- |
| [![Embossed cat and the original photo displayed side by side](docs/images/cat-emboss-comparison.jpg)](docs/images/cat-emboss-comparison.jpg) | [![Outline output and the original color image displayed side by side](docs/images/charizard-outline-comparison.jpg)](docs/images/charizard-outline-comparison.jpg) |

We uploaded the RGB pixels over JTAG, processed them on the DTEK-V and reconstructed the resulting PNG on the computer. These photos capture the outputs shown during hardware testing. See the [archived detail](docs/images/cat-edge-detail.jpg), [high-contrast result](docs/images/kth-high-contrast.jpg), and [color inversion](docs/images/pixel-art-color-inversion.jpg) for more examples.

## Run the gallery

Use a native C compiler, Make, Python 3 and Pillow. From the repository root, run

```bash
make host-test
make host-demo
python3 -m pip install 'Pillow>=11'
python3 host-demo/make_gallery.py examples/cat.png gallery.jpg
```

Open `gallery.jpg` to see the rendered output. Substitute your own image to try the same operations. Use `--preview preview.jpg` to produce the four-panel preview. The [native runner](host-demo/gallery.c) starts each filter from a fresh copy of the input and hands its RGB output to the gallery script for layout.

The [native regression suite](tests/filter_tests.c) covers all 12 filters, including both kernel sizes, clipping, border handling and output-buffer behavior. The [board guide](docs/board-workflow.md) covers the RISC-V toolchain, JTAG transfer, hardware controls and performance counters.

## How it works

- The host prepares an image header and raw RGB pixels. The firmware reads the dimensions and accesses the pixel data from fixed memory locations.
- Memory-mapped switches and a button select the operation. LEDs and seven-segment displays indicate progress and status.
- The filter functions write into the working buffers. After each operation the next filter reads the previous result, so the program can chain filters with two buffers.
- The firmware reports cycle counts, instructions, cache misses and pipeline stalls. The final image is downloaded from the board's output address.

## Repository layout

| Folder | Contents |
| --- | --- |
| [src](src/) | Firmware control loop, C filters and image utilities |
| [platform/dtek-v](platform/dtek-v/) | Course-provided startup assembly, linker script and support library |
| [host-demo](host-demo/) | Native gallery runner and image layout script |
| [tests](tests/) | Native C regression checks |
| [examples](examples/) | Input images and archived examples |
| [docs](docs/) | Board guide, project notes and demonstration images |

## Contributions

Ighor focused on implementing image filters and exploring filter combinations. Raghav implemented most of the main program and buffer management. Both contributed to the design and tested the project together. The native gallery and regression tests were added during portfolio maintenance. See the [project report notes](docs/mini-project-report.md) and [platform copyright notices](COPYING).
