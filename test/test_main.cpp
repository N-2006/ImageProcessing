#include "BrightnessTest.h"
#include "BoxTest.h"
#include "MedianTest.h"
#include "GaussianTest.h"
#include "Gaussian3DTest.h"
#include "testgray.h"
#include "testsalt.h"

/*

 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/
// Petala Naya
int main() {

    // Run tests
    
    BrightnessTest::runTests();
    testBoxBlur test;
    test.testBoxBlur1();
    test.testBoxBlur2();
    test.testBoxBlur3();
    MedianTest test2;
    test2.testMedianBlur1();
    test2.testMedianBlur2();

    testGaussianBlur test3;
    test3.testGaussianBlur1();
    test3.testGaussianBlur2();
    test3.testGaussianBlur3();
    test3.testGaussianBlur4();

    TestGaussian3DFilter test4;
    test4.testGaussianFilterCenterPoint();
    test4.testGaussianFilter();

    Testgray test5;
    test5.testgrayscale();

    Testsalt test6;
    test6.testsaltandpepper();




    return 0;
}