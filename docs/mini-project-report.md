# Embedded image-processing system — mini-project report notes

Portfolio summary of the original two-page mini-project report, developed by Ighor Halmenschlager and [@raghav-vjay](https://github.com/raghav-vjay) for IS1200 at KTH.

## Objective

Develop an RGB image-processing system on the DTEK-V board that transfers image data from a host computer, processes it in embedded memory and returns the result. The design supports multiple kernel sizes, hardware-controlled selection and consecutive filtering.

## Implementation

The system includes 12 operations: Gaussian blur, sharpening, Sobel edge detection and grayscale emboss with 3×3 and 5×5 kernels, plus negative, grayscale, threshold and automatic contrast.

Two image buffers alternate roles after each operation so that processed data becomes the next filter's input. Switches and a push button select and apply operations; LEDs and seven-segment displays indicate program state. The final image is retrieved from a fixed board-memory address and reconstructed on the host.

## Verification

The group report describes testing each operation on different images, both convolution kernel sizes, consecutive filters, switch and button input, status indications, invalid selections and the termination command. See the [main README](../README.md) for the photographed processing results and execution workflow.

## Contributions

Ighor focused on selecting and implementing filters and exploring useful filter combinations. [@raghav-vjay](https://github.com/raghav-vjay) implemented most of the main functions and buffer-management system. The two collaborated on design decisions and testing.

## Reflection

The project connects memory access, image representation, convolution, buffer management and physical hardware control in an end-to-end processing system.

These notes summarize the original group report, rather than reproducing the assessed document or claiming new tests.
