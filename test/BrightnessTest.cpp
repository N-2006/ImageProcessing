#include "BrightnessTest.h"

/**
 * @brief Tests the increase in brightness functionality.
 *
 * Creates a 2x2 image with 3 channels (RGB) and fills it with a dark gray color.
 * Increases the brightness of the image by 50 units and verifies if the result
 * is the expected lighter shade of gray. Outputs the result of the test.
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
void BrightnessTest::testIncreaseBrightness()
{
    Image testImage(2, 2, 3); // Creating a 2x2 image with 3 channels (RGB)
    // Fill the image with a dark color (e.g., dark gray)
    fillImage(testImage, 50, 50, 50);

    // Increase brightness
    Filter::AdjustBrightness(testImage, 50); // Increase by 50

    // Check the result (expecting a lighter shade of gray)
    if (testImage.data[0] == 100 && testImage.data[1] == 100 &&
        testImage.data[2] == 100)
    {
        std::cout << "testIncreaseBrightness: Passed\n";
    }
    else
    {
        std::cout << "testIncreaseBrightness: Failed\n";
    }
}

/**
 * @brief Tests the decrease in brightness functionality.
 *
 * Creates a 2x2 image with 3 channels (RGB) and fills it with a light gray color.
 * Decreases the brightness of the image by 50 units and verifies if the result
 * is the expected darker shade of gray. Outputs the result of the test.
 */
// Petala Naya
void BrightnessTest::testDecreaseBrightness()
{
    Image testImage(2, 2, 3); // Creating a 2x2 image with 3 channels (RGB)
    // Fill the image with a light color (e.g., light gray)
    fillImage(testImage, 200, 200, 200);

    // Decrease brightness
    Filter::AdjustBrightness(testImage, -50); // Decrease by 50

    // Check the result (expecting a darker shade of gray)
    if (testImage.data[0] == 150 && testImage.data[1] == 150 &&
        testImage.data[2] == 150)
    {
        std::cout << "testDecreaseBrightness: Passed\n";
    }
    else
    {
        std::cout << "testDecreaseBrightness: Failed\n";
    }
}

/**
 * @brief Fills an image with a specified color.
 *
 * Iterates over the pixels of an image, setting each pixel to the specified
 * RGB color. This function is used to prepare test images by filling them
 * with a uniform color before applying brightness adjustments.
 *
 * @param image Reference to the image to be filled.
 * @param r Red component of the fill color.
 * @param g Green component of the fill color.
 * @param b Blue component of the fill color.
 */
// Petala Naya
void BrightnessTest::fillImage(Image &image, unsigned char r,
                               unsigned char g, unsigned char b)
{
    for (int i = 0; i < image.getWidth() * image.getHeight() *
                            image.getChannel();
         i += image.getChannel())
    {
        image.data[i] = r;
        image.data[i + 1] = g;
        image.data[i + 2] = b;
    }
}


