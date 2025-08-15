// Includes necessary headers for Image processing and I/O operations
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
 * @class testGaussianBlur
 * @brief Provides test cases for validating the Gaussian Blur filter functionality on images.
 * 
 * This class includes methods to test the Gaussian Blur effect on images. Each method tests
 * a different aspect of the Gaussian Blur to ensure that the implementation in the Image and
 * Filter classes works as expected. This includes testing with different kernel sizes, sigma values,
 * and image conditions (e.g., varying sizes, edge cases).
 */
// Petala Naya
class testGaussianBlur {
public:
    /**
     * @brief Tests the Gaussian Blur filter with a standard image and default parameters.
     *
     * This test applies the Gaussian Blur filter to a standard image using the default
     * kernel size and sigma value. It is designed to verify that the filter can be applied
     * successfully and produces an expected output. The result should demonstrate a basic
     * blurring effect.
     */
    void testGaussianBlur1();

    /**
     * @brief Tests the Gaussian Blur filter with a non-default kernel size.
     *
     * This test evaluates the effect of using a non-default kernel size for the Gaussian Blur
     * filter on an image. It aims to ensure that the filter implementation can handle different
     * kernel sizes and adjust the blurring effect accordingly. The test is important for
     * verifying the flexibility and adaptability of the filter.
     */
    void testGaussianBlur2();

    /**
     * @brief Tests the Gaussian Blur filter with edge cases, such as small images or high sigma values.
     *
     * This test focuses on applying the Gaussian Blur filter to edge cases, such as very small images
     * or using unusually high sigma values. The purpose is to check the robustness of the filter
     * implementation under extreme conditions and to ensure that it behaves in a predictable and
     * stable manner without causing errors or unexpected results.
     */
    void testGaussianBlur3();

    /**
     * @brief Tests the Gaussian Blur filter's performance and efficiency.
     *
     * Besides verifying the visual outcome of applying the Gaussian Blur, this test examines the
     * performance and efficiency of the filter implementation. It may involve timing the filter
     * application process and ensuring that it completes within a reasonable timeframe. This test
     * is crucial for evaluating the practicality of using the Gaussian Blur filter in real-world
     * applications where performance might be a critical factor.
     */
    void testGaussianBlur4();

};
