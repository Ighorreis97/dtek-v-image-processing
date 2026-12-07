#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "filters.h"

enum { CHANNELS = 3, MAX_RGB_BYTES = 16776960 };

typedef void (*rgb_filter)(unsigned char **, unsigned char **, int, int, int);

static void threshold_at_127(unsigned char **input, unsigned char **output,
                             int width, int height, int channels)
{
    threshold(input, output, width, height, channels, 127);
}

/* Each entry uses the same switch value as the firmware in src/main.c. */
static const rgb_filter filters[] = {
    gaussian_blur_3x3, sharpen_3x3, gray_emboss_3x3, sobel_3x3,
    gaussian_blur_5x5, sharpen_5x5, gray_emboss_5x5, sobel_5x5,
    negative, grayscale, threshold_at_127, auto_contrast
};

static int parse_dimension(const char *text)
{
    char *end;
    long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || value < 5 || value > MAX_RGB_BYTES) {
        return 0;
    }
    return (int)value;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fputs("Usage: filter-gallery WIDTH HEIGHT < input.rgb > filters.rgb\n", stderr);
        return EXIT_FAILURE;
    }

    int width = parse_dimension(argv[1]);
    int height = parse_dimension(argv[2]);
    if (width == 0 || height == 0 || width > MAX_RGB_BYTES / CHANNELS / height) {
        fputs("Use an RGB image of at least 5x5 pixels that fits the board buffer.\n", stderr);
        return EXIT_FAILURE;
    }

    size_t bytes = (size_t)width * height * CHANNELS;
    unsigned char *storage = malloc(3 * bytes);
    if (storage == NULL) {
        fputs("Could not allocate image buffers.\n", stderr);
        return EXIT_FAILURE;
    }

    if (fread(storage, 1, bytes, stdin) != bytes || fgetc(stdin) != EOF || ferror(stdin)) {
        fputs("Expected exactly WIDTH * HEIGHT * 3 input bytes.\n", stderr);
        free(storage);
        return EXIT_FAILURE;
    }

    int status = EXIT_SUCCESS;
    for (size_t i = 0; i < sizeof filters / sizeof filters[0]; i++) {
        unsigned char *input = storage + bytes;
        unsigned char *output = storage + 2 * bytes;
        memcpy(input, storage, bytes);
        filters[i](&input, &output, width, height, CHANNELS);

        /* Filters can swap the pointers internally. The firmware also uses the
         * returned output pointer as the next image after each operation. */
        if (fwrite(output, 1, bytes, stdout) != bytes) {
            fputs("Could not write an output frame.\n", stderr);
            status = EXIT_FAILURE;
            break;
        }
    }

    if (fflush(stdout) == EOF) {
        fputs("Could not finish writing the output frames.\n", stderr);
        status = EXIT_FAILURE;
    }
    free(storage);
    return status;
}
