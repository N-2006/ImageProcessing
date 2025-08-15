#include "testsalt.h"
/**
 * Test for `SaltandPepper` filter function.
 *
 * Initialize a 100x100 image filled with a pink color (RGB: 240, 190, 200)
 * and apply Salt and Pepper noise filter with 10%.
 * The filter should randomly convert 10% of pixels to either
 * black (0, 0, 0) or white (255, 255, 255), simulating the effect of Salt and Pepper noise.
 *
 * The test verifies two main aspects:
 * 1. The percentage of pixels changed matches the expected percentage within a margin of error (10% of the specified percentage).
 * 2. No pixels changed to a color other than black or white ensuring the filter only adds noise without changing unselected pixels.
 *
 * Preconditions:
 * - `Image` class supports pixel manipulation and `fillImage` method.
 * - `Filter::SaltandPepper` method exists, takes `Image` object and percentage as parameters, and applies noise.
 *
 * Postconditions:
 * - image contains expected percentage of noise, and noise is only black or white.
 * - function prints test results
 */

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

// Baumann Nina
void Testsalt::testsaltandpepper(){

Image image(100,100,3);

//fill image with pink color (240,190,200)
fillImage(image, 240, 190, 200);
int percentage = 10;
//Apply SaltandPepper filter
Filter::SaltandPepper(image, 10);
//initialize counters. 
// count how many pixels were changed to black or white
int changedpix = 0;
//count how many pixels were changed to a different color than black or white
int falsechange = 0;
// loop through image
for (int i = 0; i<10*10*3; i+=3){
//count pixels changed to black or white 
    if (((image.data[i]==0) && (image.data[i+1]==0) && (image.data[i+2]==0))|| ((image.data[i]==255) && (image.data[i+1]==255) && (image.data[i+1]==255) )){
        changedpix++;
    }
    else {
//check if the pixel was changed to a color thats not black or white
        if ((image.data[i]!=240) || (image.data[i+1]!=190) || (image.data[i+2]!=200)){
            
            falsechange++;
        }
    }

    
}
//passed if the error is max 10%
// Baumann Nina
bool passedperc = std::abs((changedpix-percentage)/100)<=0.1;

    if (passedperc) {
        std::cout << "testSaltAndPepper percentage: PASSED\n";
    } else {
        std::cout << "testSaltAndPepper percentage: FAILED\n";
        std::cout << "Expected approximately " << percentage << "% pixels altered, but got " << changedpix << "%.\n";
    }
    //passed if no pixels were changed to something other than white or black
    bool passedfalse = falsechange == 0;

    if (passedfalse) {
        std::cout << "testSaltAndPepper false change: PASSED\n";
    } else {
        std::cout << "testSaltAndPepper false change: FAILED\n";
        std::cout <<  falsechange << "% pixels altered to neither black nor white ";
    }
    
}



/**
 * Fills image with one color.
 * 
 * Iterates over each pixel and sets color to specified RGB values.
 *
 * Parameters:
 * - image: reference to Image object to be modified.
 * - r: red color component unsigned char.
 * - g: green color component unsigned char.
 * - b: blue color component unsigned char.
 * 
*/
// Baumann Nina
void Testsalt::fillImage(Image &image, unsigned char r,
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