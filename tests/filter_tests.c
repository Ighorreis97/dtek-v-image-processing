#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "filters.h"

static void test_negative(void)
{
    unsigned char src[] = {0, 127, 255, 10, 20, 30};
    unsigned char dst[sizeof src] = {0};
    const unsigned char expected[] = {255, 128, 0, 245, 235, 225};
    unsigned char *in = src, *out = dst;
    negative(&in, &out, 2, 1, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_grayscale(void)
{
    unsigned char src[] = {30, 60, 90, 255, 255, 0};
    unsigned char dst[sizeof src] = {0};
    const unsigned char expected[] = {60, 60, 60, 170, 170, 170};
    unsigned char *in = src, *out = dst;
    grayscale(&in, &out, 2, 1, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_gaussian_blur_3x3(void)
{
    unsigned char src[27] = {0}, dst[27] = {0}, expected[27] = {0};
    unsigned char *in = src, *out = dst;
    src[12] = src[13] = src[14] = 160;
    expected[12] = expected[13] = expected[14] = 40;
    gaussian_blur_3x3(&in, &out, 3, 3, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_threshold(void)
{
    unsigned char src[] = {126, 126, 126, 127, 127, 127};
    unsigned char dst[sizeof src] = {0};
    const unsigned char expected[] = {0, 0, 0, 255, 255, 255};
    unsigned char *in = src, *out = dst;
    threshold(&in, &out, 2, 1, 3, 127);
    assert(memcmp(out, expected, sizeof expected) == 0);
}


/* Additional regression checks added during portfolio maintenance, after coursework.
 * Exercise the existing filter API without changing original implementations. */
typedef void (*rgb_filter)(unsigned char **, unsigned char **, int, int, int);

static void check_uniform(rgb_filter filter, unsigned char center_value,
                          unsigned char border_value)
{
    unsigned char src[75], dst[75] = {0}, expected[75];
    unsigned char *in = src, *out = dst;
    memset(src, 60, sizeof src);
    memset(expected, border_value, sizeof expected);
    filter(&in, &out, 5, 5, 3);
    /* 3x3 filters are checked separately; these 5x5 checks have one interior pixel. */
    memset(expected + 36, center_value, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_gaussian_blur_5x5(void)
{
    unsigned char src[75] = {0}, dst[75] = {0}, expected[75] = {0};
    unsigned char *in = src, *out = dst;
    src[36] = src[37] = src[38] = 159;
    expected[36] = expected[37] = expected[38] = 15;
    gaussian_blur_5x5(&in, &out, 5, 5, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_sharpen_3x3(void)
{
    unsigned char src[27] = {0}, dst[27] = {0}, expected[27] = {0};
    unsigned char *in = src, *out = dst;
    src[12] = src[13] = src[14] = 60;
    expected[12] = expected[13] = expected[14] = 255;
    sharpen_3x3(&in, &out, 3, 3, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_sharpen_5x5(void)
{
    unsigned char src[75] = {0}, dst[75] = {0}, expected[75] = {0};
    unsigned char *in = src, *out = dst;
    src[36] = src[37] = src[38] = 10;
    expected[36] = expected[37] = expected[38] = 170;
    sharpen_5x5(&in, &out, 5, 5, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_gray_emboss_3x3(void)
{
    unsigned char src[27], dst[27] = {0}, expected[27];
    unsigned char *in = src, *out = dst;
    memset(src, 60, sizeof src);
    memset(expected, 60, sizeof expected);
    memset(expected + 12, 128, 3);
    gray_emboss_3x3(&in, &out, 3, 3, 3);
    assert(in == dst && out == src);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_gray_emboss_5x5(void)
{
    check_uniform(gray_emboss_5x5, 128, 60);
}

static void test_sobel_3x3(void)
{
    unsigned char src[27], dst[27] = {0}, expected[27];
    unsigned char *in = src, *out = dst;
    memset(src, 60, sizeof src);
    memset(expected, 195, sizeof expected);
    memset(expected + 12, 255, 3);
    sobel_3x3(&in, &out, 3, 3, 3);
    assert(in == dst && out == src);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

static void test_sobel_5x5(void)
{
    check_uniform(sobel_5x5, 255, 195);
}

static void test_auto_contrast(void)
{
    unsigned char src[] = {0, 30, 95, 160, 225, 255};
    unsigned char dst[sizeof src] = {0};
    const unsigned char expected[] = {0, 0, 85, 170, 255, 255};
    unsigned char *in = src, *out = dst;
    auto_contrast(&in, &out, 2, 1, 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
}

int main(void)
{
    test_negative();
    test_grayscale();
    test_gaussian_blur_3x3();
    test_threshold();
    test_gaussian_blur_5x5();
    test_sharpen_3x3();
    test_sharpen_5x5();
    test_gray_emboss_3x3();
    test_gray_emboss_5x5();
    test_sobel_3x3();
    test_sobel_5x5();
    test_auto_contrast();
    puts("12 filter tests passed");
    return 0;
}
