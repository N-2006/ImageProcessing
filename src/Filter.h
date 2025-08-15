#ifndef FILTER_H
#define FILTER_H
#include "Volume.h"
#include "Image.h"
#include <vector>
#include <string>

/**
 * @brief  Enum class for padding methods
 * This enum class is used to specify the padding method to be used when applying filters to an image.
 *  - ZERO: The padding is done with zeros.
 * 
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
 */
enum class PaddingMethod
{
    ZERO,
    REPLICATE
};

/**
 * @brief Class for applying filters to images
 *  This class contains static methods for applying filters to images. The filters include edge detection, thresholding, blurring, and histogram equalization.
 */
class Filter
{
public:
    // Kernel declarations
    /**
     * @brief   2D kernel for horizontal Sobel filter
     *  This 2D vector represents the horizontal Sobel filter kernel.
     *
     */
    static std::vector<std::vector<int>> sobelHorizontal;
    /**
     * @brief   2D kernel for vertical Sobel filter
     *  This 2D vector represents the vertical Sobel filter kernel.
     */
    static std::vector<std::vector<int>> sobelVertical;
    /**
     * @brief   2D kernel for horizontal Scharr filter
     *  This 2D vector represents the horizontal Scharr filter kernel.
     */
    static std::vector<std::vector<int>> scharrHorizontal;
    /**
     * @brief   2D kernel for vertical Scharr filter
     *  This 2D vector represents the vertical Scharr filter kernel.
     */
    static std::vector<std::vector<int>> scharrVertical;
    /**
     * @brief   2D kernel for horizontal Prewitt filter
     *  This 2D vector represents the horizontal Prewitt filter kernel.
     */
    static std::vector<std::vector<int>> prewittHorizontal;
    /**
     * @brief   2D kernel for vertical Prewitt filter
     *  This 2D vector represents the vertical Prewitt filter kernel.
     */
    static std::vector<std::vector<int>> prewittVertical;
    /**
     * @brief   2D kernel for horizontal Roberts filter
     *  This 2D vector represents the horizontal Roberts filter kernel.
     */
    static std::vector<std::vector<int>> robertHorizontal;
    /**
     * @brief   2D kernel for vertical Roberts filter
     *  This 2D vector represents the vertical Roberts filter kernel.
     */
    static std::vector<std::vector<int>> robertVertical;
    /**
     * @brief   2D kernel for horizontal Laplacian filter
     *  This 2D vector represents the horizontal Laplacian filter kernel.
     */

    /**
     * @brief apply edge detection filter to an image
     *  This method applies an edge detection filter to an image. The filter type can be specified as "sobel", "scharr", "prewitt", or "roberts".
     * @param image image to apply edge detection filter
     * @param filterType filter type to apply
     * @param paddingMethod padding method to use when applying the filter
     */
    static void applyEdgeDetection(Image &image, const std::string &filterType, PaddingMethod paddingMethod);

    /**
     * @brief apply thresholding to an image
     * This method applies thresholding to an image. The threshold value is used to determine whether a pixel should be set to black or white.
     * @param image    image to apply thresholding
     * @param thresholdValue threshold value to use
     */
    static void applyThresholdGrayscale(Image &image, unsigned char thresholdValue);

    /**
     * @brief apply thresholding to an image
     *  This method applies thresholding to an image. The threshold value is used to determine whether a pixel should be set to black or white.
     * @param image     image to apply thresholding
     * @param thresholdValue    threshold value to use
     */
    static void applyThresholdHSL(Image &image, unsigned char thresholdValue);

    /**
     * @brief apply thresholding to an image
     *      This method applies thresholding to an image. The threshold value is used to determine whether a pixel should be set to black or white.
     * @param image        image to apply thresholding
     * @param thresholdValue                threshold value to use
     */
    static void applyThresholdHSV(Image &image, unsigned char thresholdValue);

    /**
     * @brief   apply blur filter to an image
     *  This method applies a blur filter to an image. The filter type can be specified as "box", "gaussian", or "median".
     * @param image    image to apply blur filter
     * @param filterType filter type to apply
     * @param kernelSize   kernel size to use
     */
    static void applyBlur(Image &image, const std::string &filterType, int kernelSize);

    /**
     * @brief            apply multiple filters to an image
     *      This method applies multiple filters to an image. The filters to apply are specified in a vector of strings.
     * @param image     image to apply filters
     * @param filters           filters to apply
     * @param kernelSize            kernel size to use
     */
    static void applyMultipleFilters(Image &image, const std::vector<std::string> filters, int kernelSize);

    /**
     * @brief adjust the brightness of an image
     *  This method adjusts the brightness of an image by adding the specified brightness value to each pixel value.
     * @param image image to adjust brightness
     * @param brightness brightness value to adjust
     */
    static void AdjustBrightness(Image &image, int brightness);

    /**
     * @brief convert an image to grayscale
     *
     * @param image
     */
    static void Grayscale(Image &image);

    /**
     * @brief      Apply salt and pepper noise to an image
     *
     * @param image     The image to apply noise
     * @param percentage    The percentage of pixels to apply noise to
     */
    static void SaltandPepper(Image &image, int percentage);

    // New histogram equalization functions
    /**
     * @brief apply histogram equalization to an image
     *  This method applies histogram equalization to an image. The color space can be specified as "grayscale", "hsl", or "hsv".
     * @param image image to apply histogram equalization
     * @param colorSpace color space to use
     */
    static void histogramEqualizationGrayscale(Image &image);

    /**
     * @brief apply histogram equalization to an image
     *  This method applies histogram equalization to an image. The color space can be specified as "grayscale", "hsl", or "hsv".
     * @param image image to apply histogram equalization
     * @param colorSpace color space to use
     */
    static void histogramEqualizationHSL(Image &image);

    /**
     * @brief apply histogram equalization to an image
     *  This method applies histogram equalization to an image. The color space can be specified as "grayscale", "hsl", or "hsv".
     * @param image image to apply histogram equalization
     * @param colorSpace color space to use
     */
    static void histogramEqualizationHSV(Image &image);


/**
 * @brief Apply 3D Gaussian blur to a volume
 * 
 * @param volume input volume
 * @param filterType filter type to apply
 * @param kernelSize kernel size to use
 */
    static void apply3DGaussianBlur(Volume &volume, const std::string &filterType, int kernelSize);

    /**
     * @brief Apply 3D median blur to a volume
     * 
     * @param volume input volume
     * @param kernelSize kernel size to use
     */
    static void apply3DMedianBlur(Volume &volume, int kernelSize);

    /**
     * @brief Apply 3D maximum intensity projection to a volume
     * 
     * @param volume input volume
     */
    static void applyMaximumIntensityProjection(Volume &volume);

    /**
     * @brief Apply 3D minimum intensity projection to a volume
     * 
     * @param volume input volume
     */
    static void applyMinimumIntensityProjection(Volume &volume);

    /**
     * @brief Apply 3D average intensity projection to a volume
     * 
     * @param volume input volume
     */
    static void applyAverageIntensityProjection(Volume &volume);

    /**
     * @brief Apply 3D slicing to a volume
     * 
     * @param volume input volume
     * @param axis axis to slice
     * @param slice slice number
     */
    static void applySlicing(Volume &volume, int axis, int slice);

    /**
     * @brief Apply 3D blur to a volume
     * 
     * @param volume input volume
     * @param filterType filter type to apply
     * @param kernelSize kernel size to use
 */
    static void apply3DBlur(Volume &volume, const std::string &filterType, int kernelSize);



    static void apply3DGaussianKernel(std::vector<unsigned char*> *src, std::vector<unsigned char*> *dst, int w, int h, int c, int t, int kernelSize);

    /**
     * @brief Convert an image to grayscale
     *  This method converts an image to grayscale by averaging the RGB values of each pixel.
     * @param image image to convert to grayscale
     */
    static void convertToGrayscale(Image &image);

private:


    /**
     * @brief Apply a filter to an image
     *  This method applies a filter to an image using the specified horizontal and vertical kernels.
     * @param image image to apply filter
     * @param horizontalKernel horizontal kernel to use
     * @param verticalKernel vertical kernel to use
     * @param paddingMethod padding method to use
     */
    static Pixel getPaddedPixel(const Image &image, int x, int y, PaddingMethod paddingMethod);

    /**
     * @brief Apply a filter to an image
     *  This method applies a filter to an image using the specified horizontal and vertical kernels.
     * @param image image to apply filter
     * @param horizontalKernel horizontal kernel to use
     * @param verticalKernel vertical kernel to use
     * @param paddingMethod padding method to use
     */
    static void applyFilter(Image &image, const std::vector<std::vector<int>> &horizontalKernel, const std::vector<std::vector<int>> &verticalKernel, PaddingMethod paddingMethod);
    
    /**
     * @brief  Convert an RGB pixel to a grayscale pixel
     * This method converts an RGB pixel to a grayscale pixel by averaging the RGB values.
     * @param pixel The RGB pixel to convert
     * @return unsigned char 
     */
    static unsigned char rgbToGrayscale(const Pixel &pixel);

    /**
     * @brief Convert an RGB pixel to an HSL pixel
     *  This method converts an RGB pixel to an HSL pixel.
     * @param pixel The RGB pixel to convert
     * @return HSLPixel The HSL pixel
     */
    static void RGBtoHSL(float fR, float fG, float fB, float &fH, float &fS, float &fL);

    /**
     * @brief Convert an HSL pixel to an RGB pixel
     *  This method converts an HSL pixel to an RGB pixel.
     * @param pixel The HSL pixel to convert
     * @return Pixel The RGB pixel
     */
    static void HSLtoRGB(float fH, float fS, float fL, float &fR, float &fG, float &fB);

    /**
     * @brief Convert an RGB pixel to an HSV pixel
     *  This method converts an RGB pixel to an HSV pixel.
     * @param pixel The RGB pixel to convert
     * @return HSVPixel The HSV pixel
     */
    static void RGBtoHSV(float fR, float fG, float fB, float &fH, float &fS, float &fV);

    /**
     * @brief Convert an HSV pixel to an RGB pixel
     *  This method converts an HSV pixel to an RGB pixel.
     * @param pixel The HSV pixel to convert
     * @return Pixel The RGB pixel
     */
    static void HSVtoRGB(float fH, float fS, float fV, float &fR, float &fG, float &fB);

/**
 * @brief Apply a 2D filter to an image
 *  This method applies a 2D filter to an image using the specified kernel size.
 * @param src source image
 * @param dst dst image
 * @param w width
 * @param h height
 * @param c channel
 * @param kernelSize kernelSize
 */
    static void median_blur(unsigned char *src, unsigned char *dst, int w, int h, int c, int kernelSize);

    /**
     * @brief Apply a 2D filter to an image
     *  This method applies a 2D filter to an image using the specified kernel size.
     * @param src source image
     * @param dst dst image
     * @param w width
     * @param h height
     * @param c channel
     * @param kernelSize kernelSize
     */
    static void box_blur(unsigned char *src, unsigned char *dst, int w, int h, int c, int kernelSize);

    /**
     * @brief Apply a 2D filter to an image
     * apply a 2D Gaussian filter to an image using the specified kernel size.
     * @param src source image
     * @param dst dst image
     * @param w width
     * @param h height
     * @param c channel
     * @param kernelSize   kernelSize
     */
    static void applyGaussianKernel(unsigned char *src, unsigned char *dst, int w, int h, int c, int kernelSize);
};


#endif // FILTER_H

