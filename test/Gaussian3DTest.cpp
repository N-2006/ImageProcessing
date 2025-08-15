#include "Gaussian3DTest.h"

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/
/**
 * Tests the application of a 3D Gaussian filter on a specific 3D input array.
 * The input array represents a series of 2D planes over time, each containing
 * a simple sharp edge pattern. This test verifies that after applying the 3D
 * Gaussian filter, the center values of the planes are smoothed as expected.
 *
 * The input array is initialized to have two edges with max values (255) on
 * either side of each 2D plane, with all other values set to a baseline (100).
 * The expected outcome is that, given the use of a 3x3 Gaussian kernel, the
 * center values of each plane should be significantly reduced or zero, indicating
 * effective smoothing.
 *
 * This test dynamically allocates memory for the source and destination arrays,
 * applies the filter, checks the result, and finally deallocates the memory.
 * If the center values are not as expected, the test fails, printing an error
 * message and aborting further execution. If successful, a confirmation message
 * is printed.
 */

// Petala Naya
void TestGaussian3DFilter::testGaussianFilter() {

    /*
    original
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 

    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 

    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    255 0 0 0 255 
    
    */
    const int kernelSize = 3;

    const int w = 5, h = 5, c = 1, t = 3; 
    std::vector<unsigned char*> src(t), dst(t);

    for (int i = 0; i < t; ++i) {
        src[i] = new unsigned char[w * h * c] {100};
        dst[i] = new unsigned char[w * h * c];
        for (int y = 0; y < h; ++y) {
            src[i][y * w] = 255; // Simple sharp edge
            src[i][y * w + w - 1] = 255; // Simple sharp edge
        }
    }

    Filter filter;

    filter.apply3DGaussianKernel(&src, &dst, w, h, c, t, kernelSize);


    bool passed = true;
    // all center values should be zero since kernel is 3x3
    for (int i = 0; i < t; ++i) {

        for (int y = 1; y < h - 1; ++y) {
                if (dst[i][y * w + w/2] != 0) {
                    std::cerr << "Gaussian filter did not smooth values as expected." << std::endl;
                    return;
                }
            
        }
    }

    // Clean up
    for (int i = 0; i < t; ++i) {
        delete[] src[i];
        delete[] dst[i];
    }

    std::cout << "Gaussian filter test passed." << std::endl;
}

/**
 * Tests the 3D Gaussian filter's smoothing effect on a single point with a
 * high value (255) surrounded by zeros in a 3D input array. This array
 * simulates a temporal sequence of 2D planes, where the center point in the
 * middle plane is the only non-zero value.
 *
 * The purpose of this test is to assess the filter's ability to smooth a
 * solitary peak across a 3D space, specifically targeting the distribution of
 * the center point's value among its neighbors post-filtering. The expected
 * result is for the center value to be significantly reduced, demonstrating
 * the filter's smoothing capability.
 *
 * Memory for the source and destination arrays is dynamically allocated at
 * the beginning of the test. After applying the Gaussian filter, the test
 * verifies if the center point's value is as expected (e.g., 36). A mismatch
 * triggers an error message detailing the actual versus expected value, and
 * the test ceases execution. Successful smoothing confirmation is indicated
 * by a printed message. Finally, allocated memory is released.
 */

// Petala Naya
void TestGaussian3DFilter::testGaussianFilterCenterPoint() {

    /*
    original
    0 0 0 
    0 0 0 
    0 0 0 

    0 0 0 
    0 255 0 
    0 0 0 

    0 0 0 
    0 0 0 
    0 0 0 
    
    
    */
    const int kernelSize = 3;
    const int w = 3, h = 3, c = 1, t = 3; 
    
    std::vector<unsigned char*> src(t), dst(t);
    for (int i = 0; i < t; ++i) {
        src[i] = new unsigned char[w * h * c]{0}; 
        dst[i] = new unsigned char[w * h * c];
    }

    src[1][1 * w + 1] = 255;


    Filter::apply3DGaussianKernel(&src, &dst, w, h, c, t, kernelSize);

    if (int(dst[1][1 * w + 1]) != 36) {
        std::cerr << "Gaussian filter did not smooth the center point as expected." << std::endl;
        std::cerr << "Center value: " << int(dst[1][1 * w + 1]) << std::endl;
        return;
    }

    for (int i = 0; i < t; ++i) {
        delete[] src[i];
        delete[] dst[i];
    }

    std::cout << "Gaussian filter center point test passed." << std::endl;

    
}





