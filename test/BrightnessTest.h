/**
 * @class BrightnessTest
 * @brief A class dedicated to testing brightness adjustments on images.
 * 
 * The BrightnessTest class contains static methods to test increasing
 * and decreasing the brightness of an image. It utilizes the Image class
 * for handling pixel data and the Filter class for applying brightness adjustments.
 * Tests include verifying the correctness of brightness operations by comparing
 * expected outcomes with actual results.
 */

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/
// Petala Naya
#include "../src/Image.h"
#include "../src/Filter.h"
#include <iostream>
#include <vector>
#include <cassert>
class BrightnessTest
{
public:
    /**
     * @brief Runs all the brightness tests.
     * 
     * This static method serves as the entry point for running all the
     * defined brightness tests. It sequentially invokes methods to test
     * increasing and decreasing brightness on images.
     */
    static void runTests()
    {
        testIncreaseBrightness();
        testDecreaseBrightness();
    }

private:
    /**
     * @brief Tests the functionality of increasing brightness on an image.
     * 
     * This method verifies that increasing the brightness of an image
     * works as expected. It does so by applying a brightness increase
     * filter to a predefined image and checking if the result matches
     * the expected outcome.
     */
    static void testIncreaseBrightness();

    /**
     * @brief Tests the functionality of decreasing brightness on an image.
     * 
     * Similar to testIncreaseBrightness, this method checks the functionality
     * of decreasing an image's brightness. It applies a decrease brightness
     * filter to a predefined image and assesses if the outcome aligns with
     * what is anticipated.
     */
    static void testDecreaseBrightness();
        /**
     * @brief Fills an image with a specified color.
     * 
     * This utility method provides a way to set the entire pixel data of an image
     * to a specific RGB color. This can be useful for setting up test cases where
     * a uniform color background is needed to accurately assess the effects of
     * brightness adjustments.
     * 
     * @param image Reference to the Image object that will be modified.
     * @param r The red component of the color to fill the image with.
     * @param g The green component of the color to fill the image with.
     * @param b The blue component of the color to fill the image with.
     */
    static void fillImage(Image &image, unsigned char r,
                          unsigned char g, unsigned char b);
};

