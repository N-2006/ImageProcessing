/**
 * @file Image.h
 * Description: Header file that declares the Image class used for image processing tasks.
 */

/**
 * @file Volume.h
 * Description: Header file that declares the Volume class, which represents 3D volumes for image processing applications.
 */

/**
 * @file Filter.h
 * Description: Header file that declares the Filter class and its subclasses, including filters for image and volume processing.
 */


/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/
#include "../src/Image.h"
#include "../src/Volume.h"
#include "../src/Filter.h"

#include <string>
#include <iostream>

/**
 * @class TestGaussian3DFilter
 * @brief A class designed to perform tests on the 3D Gaussian Filter functionality.
 *
 * This class is intended to validate the correct implementation and effectiveness of the 3D Gaussian filtering process.
 * It provides methods to test the filtering on center points as well as more comprehensive tests on various data.
 */
// Petala Naya
class TestGaussian3DFilter {
public:
    /**
     * @brief Tests the 3D Gaussian filter on the center point of a dataset.
     *
     * This method aims to verify the correct application of the 3D Gaussian filter specifically at the center point of a volume.
     * It checks whether the filter behaves as expected when applied to the central point, considering the Gaussian distribution's properties.
     */
    void testGaussianFilterCenterPoint();

    /**
     * @brief Conducts a more comprehensive test of the 3D Gaussian filter across a dataset.
     *
     * This method tests the 3D Gaussian filter's effectiveness and correctness over a wider range of data points, not limited to the center.
     * It aims to ensure that the filter correctly applies the Gaussian smoothing across different parts of the volume, adhering to the expected distribution.
     */
    void testGaussianFilter();
};
