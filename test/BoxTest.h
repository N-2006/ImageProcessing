// Includes necessary header files for image manipulation and standard input/output operations.
#include "../src/Image.h"
#include "../src/Filter.h"
#include <iostream>
#include <vector>
#include <algorithm>

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

/**
 * @class testBoxBlur
 * @brief Tests the box blur functionality on images.
 *
 * The testBoxBlur class is designed to test the box blur effect on images by applying it to predefined
 * image instances and validating the output. It contains multiple test cases to ensure the blur
 * filter works as expected under different conditions.
 */
// Petala Naya
class testBoxBlur {
public:
    /**
     * @brief Test case for applying box blur with a basic scenario.
     *
     * This test applies a box blur to a simple image to see if the basic functionality
     * works as expected. The test checks if the blur effect is correctly applied by comparing
     * the output image with expected results.
     */
    void testBoxBlur1();

    /**
     * @brief Test case for applying box blur with a different configuration.
     *
     * This test is designed to check the box blur effect under different configurations
     * or parameters. It helps in verifying if the filter is versatile and handles various
     * input conditions properly.
     */
    void testBoxBlur2();

    /**
     * @brief Test case for edge cases in box blur application.
     *
     * This test focuses on edge cases for the box blur effect, such as applying the blur on
     * images with minimal pixels or testing the boundaries of the image. It ensures the robustness
     * and reliability of the blur effect implementation.
     */
    void testBoxBlur3();

private:
    const int w = 3; ///< Width of the source and destination images.
    const int h = 3; ///< Height of the source and destination images.
    const int c = 3; ///< Channel count for the destination image.
    Image src{w, h, Pixel{255, 0, 0}}; ///< Source image initialized with red pixels.
    Image dst{w, h, c}; ///< Destination image for storing the blur effect result.

};
