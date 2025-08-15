#include "../src/Filter.h"
#include "../src/Image.h"

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

#include <iostream>
// Baumann Nina
class Testsalt {

    public:
    /**
 * Test for `SaltandPepper` filter function.
 *
 * The test verifies two main aspects:
 * 1. The percentage of pixels changed matches the expected percentage within a margin of error (10% of the specified percentage).
 * 2. No pixels changed to a color other than black or white ensuring the filter only adds noise without changing unselected pixels.
 *
 */
    static void testsaltandpepper();
    /**
 * Fills image with one color.
 * 
 * Iterates over each pixel and sets color to specified RGB values.
 * 
*/
    static void fillImage(Image &image, unsigned char r,
                               unsigned char g, unsigned char b);



};