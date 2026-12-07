# Example images

These images support the board workflow and the native filter gallery.

| File | Description |
| --- | --- |
| [char64.png](char64.png) | 64 × 64 input suitable for a quick board test |
| [charizard.png](charizard.png) | Existing input image |
| [cat.png](cat.png) | Original project input image |
| [grace-hopper.jpg](grace-hopper.jpg) | Public-domain portrait used for the native gallery |
| [kth.png](kth.png) | Existing input image |
| [music.png](music.png) | Existing input image |
| [output.png](output.png) | Archived output (551 × 782); exact input and filter sequence are not recorded |
| [expected-grayscale.svg](expected-grayscale.svg) | Synthetic reference illustration of the grayscale algorithm |

The SVG illustrates the expected arithmetic-mean transformation implemented in [`src/filters.c`](../src/filters.c); it is not a hardware capture. The archived PNG is not presented as a verified before-and-after pair. For a reproducible hardware comparison, record the input file, filter sequence and board counter output when running the workflow in the main README.

The gallery input is a [U.S. Navy portrait by James S. Davis](https://commons.wikimedia.org/wiki/File:Grace_Hopper.jpg), packaged as `grace_hopper.jpg` by Matplotlib. The remaining images come from the original project archive.
