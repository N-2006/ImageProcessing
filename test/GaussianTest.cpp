#include "GaussianTest.h"
/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

//

/**
 * @brief Tests the Gaussian blur on a 3x3 image with uniform pixel values.
 * This test verifies that applying a Gaussian blur with a specific kernel size
 * to an image with all pixels having the same value results in the same image.
 * 
 * @param None
 * @return void, but prints "testGaussianBlur1 passed." on success or error messages on failure.
 */

// Petala Naya
void testGaussianBlur::testGaussianBlur1() {
    const int w = 3, h = 3, c = 3;
    Image src(w, h, Pixel{1, 1, 1});

    std::vector<unsigned char> expected = {
        1, 1, 1,   1, 1, 1,   1, 1, 1, 
        1, 1, 1,   1, 1, 1,   1, 1, 1,  
        1, 1, 1,   1, 1, 1,   1, 1, 1  
    };

    Filter f;
    f.applyBlur(src, "gaussian", 3);

    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i]!= expected[i]) 
        {
            std::cerr << "testGaussianBlur1 failed." << std::endl;
            for (int i = 0; i < w * h * c; ++i) {
                std::cerr << "src.data[" << i << "] = " << (int)src.data[i] << ", expected[" << i << "] = " << (int)expected[i] << std::endl;
            }
            return;
        }
    }

    std::cout << "testGaussianBlur1 passed." << std::endl;
}

/**
 * @brief Tests the Gaussian blur on a 3x3 image with a mix of pixel values.
 * This test checks the correctness of the Gaussian blur algorithm on an image
 * with a specific pattern of pixel values, ensuring that the output matches
 * the expected result.
 * 
 * @param None
 * @return void, but prints "testGaussianBlur2 passed." on success or error messages on failure.
 */
// Petala Naya
void testGaussianBlur::testGaussianBlur2() {
    const int w = 3, h = 3, c = 3;
    Image src(w, h, Pixel{1, 1, 1});

    src.setPixel(1, 0, Pixel{100, 100, 100});
    src.setPixel(2, 0, Pixel{100, 100, 100});
    src.setPixel(1, 1, Pixel{100, 100, 100});

    /*
    (1, 1, 1), (100, 100, 100), (100, 100, 100)
    (1, 1, 1), (100, 100, 100), (1, 1, 1)
    (1, 1, 1), (1, 1, 1), (1, 1, 1)
    */

    std::vector<unsigned char> expected = {
        24, 24, 24,   70, 70, 70,   81, 81, 81,
        19, 19, 19,   45, 45, 45,   37, 37, 37,
        6, 6, 6,   13, 13, 13,   6, 6, 6

    };

    Filter f;
    f.applyBlur(src, "gaussian", 3);

    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i]!= expected[i]) 
        {
            std::cerr << "testGaussianBlur2 failed." << std::endl;
            for (int i = 0; i < w * h * c; ++i) {
                std::cerr << "src.data[" << i << "] = " << (int)src.data[i] << ", expected[" << i << "] = " << (int)expected[i] << std::endl;
            }
            return;
        }
    }

    std::cout << "testGaussianBlur2 passed." << std::endl;

}

/**
 * @brief Tests the Gaussian blur on a 3x3 image with a single different pixel in the center.
 * This test assesses the Gaussian blur's effect on an image where only the center pixel
 * has a different value, which should influence surrounding pixels according to the
 * Gaussian kernel.
 * 
 * @param None
 * @return void, but prints "testGaussianBlur3 passed." on success or error messages on failure.
 */
// Petala Naya
void testGaussianBlur::testGaussianBlur3(){

    const int w = 3, h = 3, c = 3;
    Image src(w, h, Pixel{1, 1, 1});

    src.setPixel(1, 1, Pixel{100, 100, 100});

    /*
    (1, 1, 1), (1, 1, 1), (1, 1, 1)
    (1, 1, 1), (100, 100, 100), (1, 1, 1)
    (1, 1, 1), (1, 1, 1), (1, 1, 1)
    */

    std::vector<unsigned char> expected = {
        6, 6, 6,   13, 13, 13,   6, 6, 6,
        13, 13, 13,   27, 27, 27,   13, 13, 13,
        6, 6, 6,   13, 13, 13,   6, 6, 6
    };

    Filter f;
    f.applyBlur(src, "gaussian", 3);

    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i]!= expected[i]) 
        {
            std::cerr << "testGaussianBlur3 failed." << std::endl;
            for (int i = 0; i < w * h * c; ++i) {
                std::cerr << "src.data[" << i << "] = " << (int)src.data[i] << ", expected[" << i << "] = " << (int)expected[i] << std::endl;
            }
            return;
        }
    }

    std::cout << "testGaussianBlur3 passed." << std::endl;
}

/**
 * @brief Tests the Gaussian blur on a 3x3 image with three distinct pixels.
 * This test evaluates how the Gaussian blur algorithm handles an image with
 * distinct pixel values placed in a diagonal line, ensuring the blur effect
 * spreads these values appropriately.
 * 
 * @param None
 * @return void, but prints "testGaussianBlur4 passed." on success or error messages on failure.
 */


// Petala Naya
void testGaussianBlur::testGaussianBlur4(){
    
        const int w = 3, h = 3, c = 3;
        Image src(w, h, Pixel{1, 1, 1});
    
        src.setPixel(1, 1, Pixel{100, 100, 100});
        src.setPixel(0, 0, Pixel{100, 100, 100});
        src.setPixel(2, 2, Pixel{100, 100, 100});
    
        /*
        (100, 100, 100), (1, 1, 1), (1, 1, 1)
        (1, 1, 1), (100, 100, 100), (1, 1, 1)
        (1, 1, 1), (1, 1, 1), (100, 100, 100)
        */
    
        std::vector<unsigned char> expected = {
            63, 63, 63,   31, 31, 31,   6, 6, 6,
            31, 31, 31,   39, 39, 39,   31, 31, 31,
            6, 6, 6,   31, 31, 31,   63, 63, 63,

        };
    
        Filter f;
        f.applyBlur(src, "gaussian", 3);
    
        for (int i = 0; i < w * h * c; ++i) {
            if (src.data[i]!= expected[i]) 
            {
                std::cerr << "testGaussianBlur4 failed." << std::endl;
                for (int i = 0; i < w * h * c; ++i) {
                    std::cerr << "src.data[" << i << "] = " << (int)src.data[i] << ", expected[" << i << "] = " << (int)expected[i] << std::endl;
                }
                return;
            }
        }
    
        std::cout << "testGaussianBlur4 passed." << std::endl;
}