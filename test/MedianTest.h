/**
 * @file MedianTest.cpp
 * @brief Contains the MedianTest class for testing median blur functionality on images.
 *
 * This file implements tests for applying median blur filters on images. It includes
 * tests for different scenarios to ensure the median blur filter works as expected.
 */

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
 * @class MedianTest
 * @brief The MedianTest class is designed to test the median blur functionality on images.
 *
 * This class contains methods to test the application of a median blur filter on images.
 * It is used to verify that the median blur filter correctly alters the image by applying
 * a median filtering process, which helps in removing noise from the image while keeping
 * edges relatively sharp.
 */
// Petala Naya
class MedianTest {
public:
    /**
     * @brief Test case for applying the median blur filter with a specific set of parameters.
     *
     * This method tests the median blur functionality on an image with predefined parameters.
     * It is designed to verify that the filter accurately applies a median blur, improving
     * image quality by reducing noise. The test might include assertions to ensure that the
     * output meets certain criteria indicative of a successful median blur operation.
     */
    void testMedianBlur1();

    /**
     * @brief Test case for applying the median blur filter with a different set of parameters.
     *
     * Similar to testMedianBlur1, this method tests the median blur functionality but with
     * a different configuration. The aim is to assess the filter's performance across a range
     * of conditions. This may involve testing with images of various sizes, noise levels, or
     * applying different kernel sizes for the median blur.
     */
    void testMedianBlur2();

};