# Example images

These images support the board workflow and the native filter gallery.

| File | Description |
| --- | --- |
| [char64.png](char64.png) | 64 × 64 input suitable for a quick board test |
| [charizard.png](charizard.png) | Existing input image |
| [cat.png](cat.png) | Close-up used in the [12-filter gallery](../README.md#all-12-filters-on-one-image) |
| [kth.png](kth.png) | Existing input image |
| [music.png](music.png) | Existing input image |
| [output.png](output.png) | Archived output (551 × 782); exact input and filter sequence are not recorded |
| [expected-grayscale.svg](expected-grayscale.svg) | Synthetic reference illustration of the grayscale algorithm |

The SVG illustrates the expected arithmetic-mean transformation implemented in [`src/filters.c`](../src/filters.c); it is not a hardware capture. The archived PNG is not presented as a verified before-and-after pair. For a reproducible hardware comparison, record the input file, filter sequence and board counter output when running the workflow in the main README.

