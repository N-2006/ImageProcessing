#include "testgray.h"
/**
 * Testing the convertToGrayscale function from the Filter class. 
 * 
 * Creating a 2x2 image with each pixel set to a different primary color and black.  
 * 
 * Verifies that the conversion is based on: 0.2126*R + 0.7152*G + 0.0722*B.
 *
 * Preconditions:
 * - `Filter::convertToGrayscale` method is there and accessible.
 * - `Image` class supports pixel manipulation with `setPixel` and direct data access.
 *
 * Postconditions:
 * - Image data is converted to grayscale correctly, with each pixels channel values 
 *   set to the expected grayscale value.
 * 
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
void Testgray::testgrayscale(){



Image image(2,2,3);
image.setPixel(0,0,{100,0,0});
image.setPixel(1,0,{0,100,0});
image.setPixel(0,1,{0,0,100});
image.setPixel(1,1,{0,0,0});

Filter::convertToGrayscale(image);

   unsigned char Gray_pixel1 = static_cast<unsigned char>(0.2126 * 100);
    unsigned char Gray_pixel2 = static_cast<unsigned char>(0.7152 * 100);
    unsigned char Gray_pixel3 = static_cast<unsigned char>(0.0722 * 100);
    unsigned char Gray_pixel4 = 0;

bool passed = true;

//check if values are set to expected grayscale values 
passed &= (image.data[0] == Gray_pixel1) && (image.data[1] == Gray_pixel1) && (image.data[2] == Gray_pixel1);

passed &= (image.data[3] == Gray_pixel2) && (image.data[4] == Gray_pixel2) && (image.data[5] == Gray_pixel2);

passed &= (image.data[6] == Gray_pixel3) && (image.data[7] == Gray_pixel3) && (image.data[8] == Gray_pixel3);


passed &= (image.data[9] == Gray_pixel4) && (image.data[10] == Gray_pixel4) && (image.data[11] == Gray_pixel4);

if (passed) {
    std::cout << "Test convertToGrayscale: PASSED\n";
} else {
    std::cout << "Test convertToGrayscale: FAILED\n";
}
}



