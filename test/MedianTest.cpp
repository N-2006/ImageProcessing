#include "MedianTest.h"

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

/**
 * Tests the median blur effect on a 3x3 image with three distinct color pixels.
 * The image is initialized with a specific pattern of red, green, and blue pixels.
 * The median blur operation is applied with a kernel size of 3.
 * This test verifies if the median blur effect correctly modifies the image
 * according to the expected outcome, which involves checking if the colors
 * in the blurred image match the expected colors that result from applying
 * the median blur effect on the original image.
 * 
 * Expected Outcome:
 * The median filter is expected to sort the color values in the neighborhood
 * of each pixel and pick the median value. Given the specific arrangement of
 * colors in this test, the expected outcome is a specific pattern where the
 * red, green, and blue colors are redistributed according to the median operation.
 * 
 * Verification:
 * The method checks each pixel of the modified image against the expected pixel values.
 * If all pixels match the expected values, the test passes and prints a success message.
 * Otherwise, the test fails, printing a failure message along with the expected and actual
 * pixel values for debugging purposes.
 */

// Petala Naya
void MedianTest::testMedianBlur1()
{
    const int w = 3, h = 3, c = 3;
    Image src(w, h, Pixel{255, 0, 0});
    /*
    (255, 0, 0), (0, 255, 0), (0, 0, 255), 
    (255, 0, 0), (0, 255, 0), (0, 0, 255), 
    (255, 0, 0), (0, 255, 0), (0, 0, 255).

    */

    src.setPixel(1, 0, Pixel{0, 255, 0});
    src.setPixel(2, 0, Pixel{0, 0, 255});
    src.setPixel(1, 1, Pixel{0, 255, 0});
    src.setPixel(2, 1, Pixel{0, 0, 255});
    src.setPixel(0, 2, Pixel{255, 0, 0});
    src.setPixel(1, 2, Pixel{0, 255, 0});
    src.setPixel(2, 2, Pixel{0, 0, 255});

    // Image dst(w, h, c);

    std::vector<unsigned char> expected = {
        255, 0, 0, 0, 0, 0, 0, 0, 255,
        255, 0, 0, 0, 0, 0, 0, 0, 255,
        255, 0, 0, 0, 0, 0, 0, 0, 255};

    // Filter::median_blur(src.data, dst.data, w, h, c, 3);
    Filter::applyBlur(src, "median", 3);

    bool passed = true;

    for (int i = 0; i < w * h * c; ++i)
    {
        if (src.data[i] != expected[i])
        {
            passed = false;
            break;
        }
    }

    if (passed)
    {
        std::cout << "Median Blur Test 1 case passed.\n";
    }
    else
    {
        std::cout << "Test case failed.\n";

        for (int i = 0; i < w * h * c; ++i)
        {
            std::cout << "Expected: " << static_cast<int>(expected[i]) << ", Actual: " << static_cast<int>(src.data[i]) << std::endl;
        }
    }
}
/**
 * Tests the median blur effect on a 5x5 image primarily filled with black pixels
 * and a central
 * 
 *  * 3x3 square of identical gray pixels. This test is designed to verify the median blur
 * operation's effectiveness in a scenario with a majority of identical color pixels
 * surrounded by a different color.
 *
 * The source image is constructed with a black background and a central square of gray pixels.
 * The median blur operation is applied with a kernel size of 3, aiming to assess the filter's
 * ability to blend the gray square smoothly into the surrounding black area.
 *
 * Expected Outcome:
 * The median blur is expected to smooth out the edges of the central gray square,
 * causing some of the gray pixels to blend into the black surrounding area. This
 * should create a gradient effect at the borders of the gray square, while the most
 * central pixels might remain unchanged due to the predominance of gray values in their
 * neighborhood.
 *
 * Verification:
 * After applying the median blur, the method compares each pixel of the output image against
 * expected values. The expected values account for the anticipated blending effect of the median
 * blur operation. If the actual pixel values match the expected ones, the test passes, indicating
 * the median blur operation behaves as expected. Otherwise, the test fails, and the method outputs
 * the expected and actual pixel values for each mismatch, facilitating debugging.
 */
// Petala Naya
void MedianTest::testMedianBlur2()
{
    const int w = 5, h = 5, c = 3;
    Image src(w, h, Pixel{0, 0, 0});

    src.setPixel(1, 1, Pixel{100, 100, 100});
    src.setPixel(1, 2, Pixel{100, 100, 100});
    src.setPixel(1, 3, Pixel{100, 100, 100});
    src.setPixel(2, 1, Pixel{100, 100, 100});
    src.setPixel(2, 2, Pixel{100, 100, 100});
    src.setPixel(2, 3, Pixel{100, 100, 100});
    src.setPixel(3, 1, Pixel{100, 100, 100});
    src.setPixel(3, 2, Pixel{100, 100, 100});
    src.setPixel(3, 3, Pixel{100, 100, 100});

    /*
    (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0)
    (0, 0, 0), (100, 100, 100), (100, 100, 100), (100, 100, 100), (0, 0, 0)
    (0, 0, 0), (100, 100, 100), (100, 100, 100), (100, 100, 100), (0, 0, 0)
    (0, 0, 0), (100, 100, 100), (100, 100, 100), (100, 100, 100), (0, 0, 0)
    (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0)

    */


    std::vector<unsigned char> expected = {
    0, 0, 0,  0, 0, 0,         0, 0, 0,       0, 0, 0,          0, 0, 0,
    0, 0, 0,  0, 0, 0,        100, 100, 100,  0, 0, 0,          0, 0, 0,
    0, 0, 0,  100, 100, 100,  100, 100, 100,  100, 100, 100,    0, 0, 0,
    0, 0, 0,  0, 0, 0,        100, 100, 100,  0, 0, 0,          0, 0, 0,
    0, 0, 0,  0, 0, 0,         0, 0, 0,       0, 0, 0,          0, 0, 0,
    };

    // Filter::median_blur(src.data, dst.data, w, h, c, 3); // Apply box blur with a 3x3 kernel
    Filter::applyBlur(src, "median", 3);
    bool passed = true;
    for (int i = 0; i < w * h * c; ++i)
    {
        if (src.data[i] != expected[i])
        {
            passed = false;
            break;
        }
    }

    if (passed)
    {
        std::cout << "Median Blur Test 2 case passed.\n";
    }
    else
    {
        std::cout << "Test case failed.\n";
        for (int i = 0; i < w * h * c; ++i)
        {
            std::cout << "Expected: " << static_cast<int>(expected[i]) << ", Actual: " << static_cast<int>(src.data[i]) << std::endl;
        }
    }
}
