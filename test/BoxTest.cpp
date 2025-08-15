#include "BoxTest.h"

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

/**
 * @brief Test case 1 evaluates the box blur filter on a small 3x3 image with distinct
 * colors to ensure that the averaging is done correctly across different color channels.
 */
// Petala Naya
void testBoxBlur::testBoxBlur1() {
    const int w = 3, h = 3, c = 3; // Image dimensions and channels
    Image src(w, h, Pixel{255, 0, 0}); // Initializing the source image with a red pixel

    // Setting pixels to create a pattern for testing the blur
    src.setPixel(1, 0, Pixel{0, 255, 0});
    src.setPixel(2, 0, Pixel{0, 0, 255});
    src.setPixel(1, 1, Pixel{0, 255, 0});
    src.setPixel(2, 1, Pixel{0, 0, 255});
    src.setPixel(0, 2, Pixel{255, 0, 0});
    src.setPixel(1, 2, Pixel{0, 255, 0});
    src.setPixel(2, 2, Pixel{0, 0, 255});

    // Expected results after applying the box blur
    std::vector<unsigned char> expected = {
        170, 85, 0,   85, 85, 85,   0, 85, 170,
        170, 85, 0,   85, 85, 85,   0, 85, 170,
        170, 85, 0,   85, 85, 85,   0, 85, 170
    };

    // Applying the box blur filter
    Filter::applyBlur(src, "box", 3);

    // Verification step to compare the blurred image against expected values
    bool passed = true;
    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i] != expected[i]) {
            passed = false;
            break;
        }
    }

    // Outputting the result of the test case
    if (passed) {
        std::cout << "Box Blur Test 1 case passed.\n";
    } else {
        std::cout << "Test case failed.\n";
        for (int i = 0; i < w * h * c; ++i) {
            std::cout << "Expected: " << static_cast<int>(expected[i]) << ", Actual: " << static_cast<int>(src.data[i]) << std::endl;
        }
    }
}

/**
 * @brief Test case 2 assesses the box blur filter on a 5x5 image initialized with the same color.
 * It verifies the filter's behavior on a uniform image, expecting no change after the blur.
 */
// Petala Naya
void testBoxBlur::testBoxBlur2() {
    const int w = 5, h = 5, c = 3; // Image dimensions and channels
    Image src(w, h, Pixel{100, 100, 100}); // Initializing the source image with a uniform color

    // Expected results after applying the box blur should remain unchanged
    std::vector<unsigned char> expected = {
    100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,
    100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,
    100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,
    100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,
    100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,  100, 100, 100,
    };


    // Applying the box blur filter
    Filter::applyBlur(src, "box", 3);

    // Verification step to ensure the image remains unchanged
    bool passed = true;
    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i] != expected[i]) {
            passed = false;
            break;
        }
    }

    // Outputting the result of the test case
    if (passed) {
        std::cout << "Box Blur Test 2 case passed.\n";
    } else {
        std::cout << "Test case failed.\n";
        for (int i = 0; i < w * h * c; ++i) {
            std::cout << "Expected: " << static_cast<int>(expected[i])
                                                << ", Actual: " << static_cast<int>(src.data[i]) << std::endl;
        }
    }
}

/**
 * @brief Test case 3 applies the box blur filter on a 5x5 image with a specific pattern. This
 * test is designed to validate the filter's performance on an image with distinct regions of
 * differing pixel values.
 */
// Petala Naya
void testBoxBlur::testBoxBlur3() {
    const int w = 5, h = 5, c = 3; // Image dimensions and channels
    Image src(w, h, Pixel{0, 0, 0}); // Initializing the source image with black pixels

    // Setting a 3x3 square in the center with a different color to create a distinct pattern
    for (int y = 1; y <= 3; ++y) {
        for (int x = 1; x <= 3; ++x) {
            src.setPixel(x, y, Pixel{100, 100, 100});
        }
    }

    // Expected results after applying the box blur, demonstrating gradient effects
    std::vector<unsigned char> expected = {
        11, 11, 11,  22, 22, 22,  33, 33, 33,  22, 22, 22,  11, 11, 11,
        22, 22, 22,  44, 44, 44,  66, 66, 66,  44, 44, 44,  22, 22, 22,
        33, 33, 33,  66, 66, 66,  100, 100, 100,  66, 66, 66,  33, 33, 33,
        22, 22, 22,  44, 44, 44,  66, 66, 66,  44, 44, 44,  22, 22, 22,
        11, 11, 11,  22, 22, 22,  33, 33, 33,  22, 22, 22,  11, 11, 11
    };

    // Applying the box blur filter
    Filter::applyBlur(src, "box", 3);

    // Verification step to compare the blurred image against expected values
    bool passed = true;
    for (int i = 0; i < w * h * c; ++i) {
        if (src.data[i] != expected[i]) {
            passed = false;
            break;
        }
    }

    // Outputting the result of the test case
    if (passed) {
        std::cout << "Box Blur Test 3 case passed.\n";
    } else {
        std::cout << "Test case failed.\n";
        for (int i = 0; i < w * h * c; ++i) {
            std::cout << "Expected: " << static_cast<int>(expected[i])
                        << ", Actual: " << static_cast<int>(src.data[i]) << std::endl;
        }
    }
}


