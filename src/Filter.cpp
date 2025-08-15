/*
Baumann Nina
Leng Peiyi
Lin Tao
Petala Naya
Tang Zicheng M
Zhou Terry
*/

#include "Image.h"
#include "Filter.h"
#include "Volume.h"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <random>
#include <iostream>
#include <numeric>
// Sobel Kernels
std::vector<std::vector<int>> Filter::sobelHorizontal = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}};

std::vector<std::vector<int>> Filter::sobelVertical = {
    {-1, -2, -1},
    {0, 0, 0},
    {1, 2, 1}};

// Scharr Kernels
std::vector<std::vector<int>> Filter::scharrHorizontal = {
    {3, 0, -3},
    {10, 0, -10},
    {3, 0, -3}};

std::vector<std::vector<int>> Filter::scharrVertical = {
    {3, 10, 3},
    {0, 0, 0},
    {-3, -10, -3}};

// Prewitt Kernels
std::vector<std::vector<int>> Filter::prewittHorizontal = {
    {-1, 0, 1},
    {-1, 0, 1},
    {-1, 0, 1}};

std::vector<std::vector<int>> Filter::prewittVertical = {
    {-1, -1, -1},
    {0, 0, 0},
    {1, 1, 1}};

// Roberts Kernels
std::vector<std::vector<int>> Filter::robertHorizontal = {
    {-1, 0},
    {0, 1}};

std::vector<std::vector<int>> Filter::robertVertical = {
    {0, -1},
    {1, 0}};


/**
 * Applies an edge detection filter to a image using a specified filter type and padding method.
 * 
 * The function first converts the input image to grayscale.Then, it applies a specified type of edge detection algorithm
 * by using predefined horizontal and vertical kernels for the Sobel, Scharr, Prewitt, or Roberts filters. The padding method
 * specified is used to handle the edges of the image during the convolution process with the kernels.
 *
 * @param image Reference to an Image object that will be processed. The image is modified in place.
 * @param filterType A string specifying the type of edge detection filter to apply. Supported values are "Sobel",
 *        "Scharr", "Prewitt", and "Robert". Each filter type uses a different set of convolution kernels to detect edges.
 * @param paddingMethod An enum value of type PaddingMethod that specifies how to handle border pixels during the
 *        convolution process. The padding method can affect the resulting edge detection near the borders of the image.
 */

// Edge Detection
// Leng Peiyi
// Lin Tao

void Filter::applyEdgeDetection(Image &image, const std::string &filterType, PaddingMethod paddingMethod)
{
    convertToGrayscale(image); // Ensure the image is in grayscale

    if (filterType == "Sobel")
    {
        applyFilter(image, sobelHorizontal, sobelVertical, paddingMethod);
    }
    else if (filterType == "Scharr")
    {
        applyFilter(image, scharrHorizontal, scharrVertical, paddingMethod);
    }
    else if (filterType == "Prewitt")
    {
        applyFilter(image, prewittHorizontal, prewittVertical, paddingMethod);
    }
    else if (filterType == "Robert")
    {
        applyFilter(image, robertHorizontal, robertVertical, paddingMethod);
    }
}


/**
 * Converts a color image to grayscale by adjusting the color intensity of each pixel based on human perception.
 * 
 * It uses the luminosity method, where each pixel's red, green, and blue values are combined using specific weights
 * (0.2126 for red, 0.7152 for green, and 0.0722 for blue) to calculate the grayscale equivalent, preserving the
 * perceived brightness. This grayscale value replaces the original color values for each pixel.
 *
 * @param image The image to be converted to grayscale, modified in place.
 */

// Grayscale

void Filter::convertToGrayscale(Image &image)
{
    for (int y = 0; y < image.getHeight(); y++)
    {
        for (int x = 0; x < image.getWidth(); x++)
        {
            Pixel pixel = image.getPixel(x, y);
            unsigned char gray = static_cast<unsigned char>(0.2126 * pixel.r + 0.7152 * pixel.g + 0.0722 * pixel.b);
            image.setPixel(x, y, Pixel{gray, gray, gray});
        }
    }
}


/**
 * Retrieves a pixel value from an image, with special handling for out-of-bound coordinates based on the padding method.
 * 
 * If coordinates are outside the image bounds, the function returns either a black pixel (for ZERO padding) or
 * replicates the nearest edge pixel (for REPLICATE padding). This is useful for image processing operations that
 * require accessing neighborhood pixels around a central pixel.
 *
 * @param image The image from which to retrieve the pixel.
 * @param x The x-coordinate of the pixel.
 * @param y The y-coordinate of the pixel.
 * @param paddingMethod The method for handling out-of-bound coordinates (ZERO or REPLICATE).
 * @return The pixel at (x, y) or a padded pixel based on the padding method.
 */

// Padding
// Leng Peiyi
// Lin Tao

Pixel Filter::getPaddedPixel(const Image &image, int x, int y, PaddingMethod paddingMethod)
{
    int width = image.getWidth();
    int height = image.getHeight();

    switch (paddingMethod)
    {
    case PaddingMethod::ZERO:
        return Pixel{0, 0, 0};
    case PaddingMethod::REPLICATE:
    {
        int clampedX = std::max(0, std::min(x, width - 1));
        int clampedY = std::max(0, std::min(y, height - 1));
        return image.getPixel(clampedX, clampedY);
    }
    default:
        return Pixel{0, 0, 0};
    }
}


/**
 * Applies edge detection to a grayscale image using horizontal and vertical convolution kernels.
 *
 * This method convolves the image with specified kernels to detect horizontal and vertical edges, then combines these
 * detections to form the final edge-detected image. It handles edge pixels according to the specified padding method. 
 * The result is a grayscale image where the intensity of each pixel represents the edge magnitude at that location.
 *
 * @param image The grayscale image to be processed, modified in place.
 * @param horizontalKernel The kernel for horizontal edge detection.
 * @param verticalKernel The kernel for vertical edge detection.
 * @param paddingMethod Method for handling pixels at the image's edges during convolution.
 */

// Filter
// Leng Peiyi
// Lin Tao

void Filter::applyFilter(Image &image, const std::vector<std::vector<int>> &horizontalKernel, const std::vector<std::vector<int>> &verticalKernel, PaddingMethod paddingMethod)
{
    int width = image.getWidth();
    int height = image.getHeight();
    std::vector<unsigned char> tempBuffer(width * height);

    int kernelSize = horizontalKernel.size();
    int kCenter = kernelSize / 2;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int sumX = 0, sumY = 0;

            for (int ky = 0; ky < kernelSize; ky++)
            {
                for (int kx = 0; kx < kernelSize; kx++)
                {
                    int nx = x + kx - kCenter;
                    int ny = y + ky - kCenter;
                    Pixel pixel = (nx >= 0 && nx < width && ny >= 0 && ny < height) ? image.getPixel(nx, ny) : getPaddedPixel(image, nx, ny, paddingMethod);

                    int value = pixel.r; // Assuming the image is already in grayscale
                    sumX += value * horizontalKernel[ky][kx];
                    sumY += value * verticalKernel[ky][kx];
                }
            }
            sumX = std::max(0, sumX);
            sumY = std::max(0, sumY);
            unsigned char gradient = static_cast<unsigned char>(std::min(std::abs(sumX) + std::abs(sumY), 255));
            tempBuffer[y * width + x] = gradient;
        }
    }

    // Update the image with the gradients
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            unsigned char gradient = tempBuffer[y * width + x];
            image.setPixel(x, y, Pixel{gradient, gradient, gradient});
        }
    }
}

// threshold

// Utility function to convert an RGB pixel to grayscale
unsigned char Filter::rgbToGrayscale(const Pixel &pixel)
{
    return static_cast<unsigned char>(0.2126 * pixel.r + 0.7152 * pixel.g + 0.0722 * pixel.b);
}

/**
 * Applies a binary threshold to a grayscale image, converting each pixel to either black or white.
 * 
 * Pixels with a grayscale value below the specified threshold are set to black, while those equal to or above
 * the threshold are set to white. This operation is useful for separating foreground from background, enhancing
 * visibility of objects, or preparing images for binary analysis processes.
 *
 * @param image The grayscale image to be processed, modified in place.
 * @param thresholdValue The grayscale threshold value (0-255) to determine the cutoff between black and white pixels.
 */
void Filter::applyThresholdGrayscale(Image &image, unsigned char thresholdValue)
{
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel currentPixel = image.getPixel(x, y);
            unsigned char grayscale = rgbToGrayscale(currentPixel);
            if (grayscale < thresholdValue)
            {
                image.setPixel(x, y, {0, 0, 0}); // Set to black
            }
            else
            {
                image.setPixel(x, y, {255, 255, 255}); // Set to white
            }
        }
    }
}

/**
 * Applies a lightness threshold to an image in the HSL color space, converting the image into a high-contrast,
 * two-tone version. Each pixel's lightness is compared to a threshold value: pixels with lightness below the
 * threshold are set to black, while those above are set to white. This process involves converting each pixel from
 * RGB to HSL, applying the threshold to the lightness component, and then converting back to RGB. The result is an
 * image that highlights regions of relative lightness and darkness, which can be useful for feature extraction or
 * visual emphasis.
 *
 * @param image The image to be processed, modified in place.
 * @param thresholdValue The lightness threshold (0-255), where lightness below this value is set to black and
 *        lightness above is set to white.
 */
void Filter::applyThresholdHSL(Image &image, unsigned char thresholdValue)
{
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel rgbPixel = image.getPixel(x, y);

            // Normalize RGB values to [0, 1]
            float fR = rgbPixel.r / 255.0f;
            float fG = rgbPixel.g / 255.0f;
            float fB = rgbPixel.b / 255.0f;

            // Convert RGB to HSL
            float fH, fS, fL;
            RGBtoHSL(fR, fG, fB, fH, fS, fL);

            // Apply threshold to the Lightness channel
            fL = (fL * 255.0f < thresholdValue) ? 0.0f : 1.0f;

            // Convert back to RGB
            float fR_new, fG_new, fB_new;
            HSLtoRGB(fH, fS, fL, fR_new, fG_new, fB_new);

            // Denormalize RGB values to [0, 255]
            Pixel newPixel = {static_cast<unsigned char>(fR_new * 255),
                              static_cast<unsigned char>(fG_new * 255),
                              static_cast<unsigned char>(fB_new * 255)};
            image.setPixel(x, y, newPixel);
        }
    }
}

/**
 * Applies a value threshold within the HSV color space to an image, altering it to a two-tone version based on
 * the specified threshold. This process compares the value (brightness) component of each pixel to the threshold:
 * pixels with a value below the threshold are turned black, and those above are turned white. The operation
 * involves converting RGB to HSV, applying the threshold to the value component, and converting back to RGB.
 * This technique is particularly useful for emphasizing or isolating features based on their brightness, regardless
 * of their color.
 *
 * @param image The image to process, which is modified in place.
 * @param thresholdValue The brightness threshold (0-255), with lower values turning into black and higher into white.
 */
void Filter::applyThresholdHSV(Image &image, unsigned char thresholdValue)
{
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel rgbPixel = image.getPixel(x, y);

            // Normalize RGB values to [0, 1]
            float fR = rgbPixel.r / 255.0f;
            float fG = rgbPixel.g / 255.0f;
            float fB = rgbPixel.b / 255.0f;

            // Convert RGB to HSV
            float fH, fS, fV;
            RGBtoHSV(fR, fG, fB, fH, fS, fV);

            // Apply threshold to the Value channel
            fV = (fV * 255.0f < thresholdValue) ? 0.0f : 1.0f;

            // Convert back to RGB
            float fR_new, fG_new, fB_new;
            HSVtoRGB(fH, fS, fV, fR_new, fG_new, fB_new);

            // Denormalize RGB values to [0, 255]
            Pixel newPixel = {static_cast<unsigned char>(fR_new * 255),
                              static_cast<unsigned char>(fG_new * 255),
                              static_cast<unsigned char>(fB_new * 255)};
            image.setPixel(x, y, newPixel);
        }
    }
}


/**
 * Converts RGB color values to HSL (Hue, Saturation, Lightness).
 * 
 * This function takes normalized RGB values (ranging from 0 to 1) and computes their HSL counterparts. The hue (H)
 * is calculated based on the color channel with the maximum value and is expressed in degrees (0-360). Saturation (S)
 * and lightness (L) are calculated based on the intensity and distribution of the RGB values, with both S and L
 * normalized between 0 and 1. This conversion is useful for color manipulations that are more intuitive in the HSL
 * color space, such as adjusting brightness, saturation, or filtering based on color hue.
 *
 * @param fR Normalized red value of the source color (0 to 1).
 * @param fG Normalized green value of the source color (0 to 1).
 * @param fB Normalized blue value of the source color (0 to 1).
 * @param fH Reference to the variable where the calculated hue will be stored (0 to 360 degrees).
 * @param fS Reference to the variable where the calculated saturation will be stored (0 to 1).
 * @param fL Reference to the variable where the calculated lightness will be stored (0 to 1).
 */

// HSL and HSV conversion functions

void Filter::RGBtoHSL(float fR, float fG, float fB, float &fH, float &fS, float &fL)
{
    float fCMax = std::max({fR, fG, fB});
    float fCMin = std::min({fR, fG, fB});
    float fDelta = fCMax - fCMin;

    // Calculate Hue
    if (fDelta == 0)
    {
        fH = 0;
    }
    else if (fCMax == fR)
    {
        fH = 60 * fmod(((fG - fB) / fDelta), 6);
        if (fH < 0)
        {
            fH += 360;
        }
    }
    else if (fCMax == fG)
    {
        fH = 60 * (((fB - fR) / fDelta) + 2);
    }
    else if (fCMax == fB)
    {
        fH = 60 * (((fR - fG) / fDelta) + 4);
    }

    // Calculate Lightness
    fL = (fCMax + fCMin) / 2;

    // Calculate Saturation
    if (fDelta == 0)
    {
        fS = 0;
    }
    else
    {
        fS = fDelta / (1 - std::abs(2 * fL - 1));
    }
}

/**
 * Converts HSL color values to RGB.
 * 
 * This function transforms HSL (Hue, Saturation, Lightness) values into RGB (Red, Green, Blue) format. Hue is
 * expressed in degrees (0-360), while saturation and lightness are normalized (0 to 1). The conversion involves
 * calculating the Chroma (color intensity), a temporary RGB model based on hue, and finally adjusting these values
 * based on lightness to obtain the final RGB values. This method is useful for color manipulations that are easier
 * or more intuitive in HSL color space and need to be converted back to RGB for display or further processing.
 *
 * @param fH Hue of the source color (0 to 360 degrees).
 * @param fS Saturation of the source color (0 to 1).
 * @param fL Lightness of the source color (0 to 1).
 * @param fR Reference to the variable where the calculated red value will be stored (0 to 1).
 * @param fG Reference to the variable where the calculated green value will be stored (0 to 1).
 * @param fB Reference to the variable where the calculated blue value will be stored (0 to 1).
 */
void Filter::HSLtoRGB(float fH, float fS, float fL, float &fR, float &fG, float &fB)
{
    float fC = (1 - std::fabs(2 * fL - 1)) * fS;
    float fHPrime = fmod(fH / 60.0, 6);
    float fX = fC * (1 - std::fabs(fmod(fHPrime, 2) - 1));
    float fM = fL - fC / 2;

    float rs, gs, bs;

    if (0 <= fHPrime && fHPrime < 1)
    {
        rs = fC;
        gs = fX;
        bs = 0;
    }
    else if (1 <= fHPrime && fHPrime < 2)
    {
        rs = fX;
        gs = fC;
        bs = 0;
    }
    else if (2 <= fHPrime && fHPrime < 3)
    {
        rs = 0;
        gs = fC;
        bs = fX;
    }
    else if (3 <= fHPrime && fHPrime < 4)
    {
        rs = 0;
        gs = fX;
        bs = fC;
    }
    else if (4 <= fHPrime && fHPrime < 5)
    {
        rs = fX;
        gs = 0;
        bs = fC;
    }
    else if (5 <= fHPrime && fHPrime < 6)
    {
        rs = fC;
        gs = 0;
        bs = fX;
    }
    else
    {
        rs = 0;
        gs = 0;
        bs = 0;
    }

    // Adjust the lightness
    fR = rs + fM;
    fG = gs + fM;
    fB = bs + fM;
}

/**
 * Converts RGB color values to HSV (Hue, Saturation, Value).
 * 
 * This function converts normalized RGB values (0 to 1) to their HSV representation. Hue (H) is calculated based on
 * which RGB component has the maximum value, representing the color's aspect on the color wheel in degrees (0-360).
 * Saturation (S) represents the intensity of the color, calculated from the maximum color intensity's deviation from
 * complete brightness. Value (V) indicates the brightness of the color, given by the highest RGB component. This
 * conversion is particularly useful for tasks that require working with color brightness or saturation adjustments.
 *
 * @param fR Normalized red component of the color (0 to 1).
 * @param fG Normalized green component of the color (0 to 1).
 * @param fB Normalized blue component of the color (0 to 1).
 * @param fH Reference to the variable for storing the hue (0 to 360 degrees).
 * @param fS Reference to the variable for storing the saturation (0 to 1).
 * @param fV Reference to the variable for storing the value (brightness) (0 to 1).
 */
void Filter::RGBtoHSV(float fR, float fG, float fB, float &fH, float &fS, float &fV)
{
    float fCMax = std::max({fR, fG, fB});
    float fCMin = std::min({fR, fG, fB});
    float fDelta = fCMax - fCMin;

    // Convert RGB to HSV
    if (fDelta > 0)
    {
        if (fCMax == fR)
        {
            fH = 60 * (fmod(((fG - fB) / fDelta), 6));
        }
        else if (fCMax == fG)
        {
            fH = 60 * (((fB - fR) / fDelta) + 2);
        }
        else if (fCMax == fB)
        {
            fH = 60 * (((fR - fG) / fDelta) + 4);
        }

        if (fCMax > 0)
        {
            fS = fDelta / fCMax;
        }
        else
        {
            fS = 0;
        }

        fV = fCMax;
    }
    else
    {
        fH = 0;
        fS = 0;
        fV = fCMax;
    }

    if (fH < 0)
    {
        fH = 360 + fH;
    }
}

/**
 * Converts HSV color values back to RGB format.
 * 
 * Given HSV (Hue, Saturation, Value) values, this function calculates the corresponding RGB (Red, Green, Blue) values.
 * Hue is in degrees (0-360), while saturation and value are normalized between 0 and 1. The conversion process uses
 * the hue to determine the color, saturation to set the intensity of the color, and value to adjust the brightness.
 * This is useful for color transformations or adjustments made more intuitive in the HSV space, then converted to RGB
 * for rendering or display.
 *
 * @param h Hue component of the HSV color model (0 to 360 degrees).
 * @param s Saturation component of the HSV color model (0 to 1).
 * @param v Value (brightness) component of the HSV color model (0 to 1).
 * @param r Reference to the variable where the red component will be stored (0 to 1).
 * @param g Reference to the variable where the green component will be stored (0 to 1).
 * @param b Reference to the variable where the blue component will be stored (0 to 1).
 */
void Filter::HSVtoRGB(float h, float s, float v, float &r, float &g, float &b)
{
    float c = v * s;
    float x = c * (1 - std::fabs(fmod(h / 60.0, 2) - 1));
    float m = v - c;

    float rs, gs, bs;

    if (h >= 0 && h < 60)
    {
        rs = c;
        gs = x;
        bs = 0;
    }
    else if (h >= 60 && h < 120)
    {
        rs = x;
        gs = c;
        bs = 0;
    }
    else if (h >= 120 && h < 180)
    {
        rs = 0;
        gs = c;
        bs = x;
    }
    else if (h >= 180 && h < 240)
    {
        rs = 0;
        gs = x;
        bs = c;
    }
    else if (h >= 240 && h < 300)
    {
        rs = x;
        gs = 0;
        bs = c;
    }
    else
    {
        rs = c;
        gs = 0;
        bs = x;
    }

    r = rs + m;
    g = gs + m;
    b = bs + m;
}


// //histogram
// void Filter::RGBtoHSV2(unsigned char rChar, unsigned char gChar, unsigned char bChar, float &h, float &s, float &v) {
//     // Normalize RGB values to [0, 1]
//     float r = rChar / 255.0f;
//     float g = gChar / 255.0f;
//     float b = bChar / 255.0f;

//     float maxC = std::max({r, g, b});
//     float minC = std::min({r, g, b});
//     float delta = maxC - minC;

//     // Calculate Value (V)
//     v = maxC;

//     // Calculate Saturation (S)
//     s = (maxC == 0) ? 0 : (delta / maxC);

//     // Calculate Hue (H)
//     if (delta == 0) {
//         h = 0; // Hue is undefined when there is no color variation
//     } else {
//         if (maxC == r) {
//             h = 60 * (fmod(((g - b) / delta), 6));
//         } else if (maxC == g) {
//             h = 60 * (((b - r) / delta) + 2);
//         } else if (maxC == b) {
//             h = 60 * (((r - g) / delta) + 4);
//         }

//         if (h < 0) h += 360; // Ensure h is positive
//     }
// }

// void Filter::HSVtoRGB2(float h, float s, float v, float &r, float &g, float &b) {
//     float c = v * s; // Chroma
//     float x = c * (1 - std::fabs(fmod(h / 60.0, 2) - 1));
//     float m = v - c;

//     float rPrime, gPrime, bPrime;

//     if (h >= 0 && h < 60) {
//         rPrime = c; gPrime = x; bPrime = 0;
//     } else if (h >= 60 && h < 120) {
//         rPrime = x; gPrime = c; bPrime = 0;
//     } else if (h >= 120 && h < 180) {
//         rPrime = 0; gPrime = c; bPrime = x;
//     } else if (h >= 180 && h < 240) {
//         rPrime = 0; gPrime = x; bPrime = c;
//     } else if (h >= 240 && h < 300) {
//         rPrime = x; gPrime = 0; bPrime = c;
//     } else if (h >= 300 && h < 360) {
//         rPrime = c; gPrime = 0; bPrime = x;
//     } else {
//         rPrime = 0; gPrime = 0; bPrime = 0;
//     }

//     r = (rPrime + m) * 255;
//     g = (gPrime + m) * 255;
//     b = (bPrime + m) * 255;
// }

// void Filter::equaliseHistogram(Image &image) {
//     // Temporary storage for Value channel vecData and histogram/CDF of Value channel
//     std::vector<unsigned char> vChannel(image.width * image.height);
//     std::vector<int> histogram(256, 0);
//     std::vector<float> cdf(256, 0.0f);

//     // Convert each pixel to HSV and store the V channel
//     for (int i = 0; i < image.width * image.height; i++) {
//         int index = i * image.channels;
//         float h, s, v;
//         RGBtoHSV(image.vecData[index], image.vecData[index + 1], image.vecData[index + 2], h, s, v);
//         vChannel[i] = static_cast<unsigned char>(v * 255.0f);
//     }

//     // Calculate the histogram for the V channel
//     for (auto value : vChannel) {
//         histogram[value]++;
//     }

//     // Calculate the Cumulative Distribution Function (CDF)
//     cdf[0] = histogram[0];
//     for (size_t i = 1; i < 256; ++i) {
//         cdf[i] = cdf[i - 1] + histogram[i];
//     }

//     // Normalize the CDF
//     float cdfMin = *std::min_element(cdf.begin(), cdf.end());
//     float pixelCount = static_cast<float>(image.width * image.height);
//     for (size_t i = 0; i < 256; ++i) {
//         cdf[i] = (cdf[i] - cdfMin) / (pixelCount - cdfMin) * 255.0f;
//     }

//     // Apply the Equalization to the V channel
//     for (auto& value : vChannel) {
//         value = static_cast<unsigned char>(cdf[value]);
//     }

//     // Convert back from HSV to RGB
//     for (int i = 0; i < image.width * image.height; i++) {
//         int index = i * image.channels;
//         float h, s, v;
//         // Convert original RGB to HSV again to get H and S components
//         RGBtoHSV2(image.vecData[index], image.vecData[index + 1], image.vecData[index + 2], h, s, v);
//         // Update V from equalized V channel
//         v = vChannel[i] / 255.0f;
//         float r, g, b;
//         HSVtoRGB2(h, s, v, r, g, b);
//         // Update the image vecData with the new RGB values
//         image.vecData[index] = static_cast<unsigned char>(r);
//         image.vecData[index + 1] = static_cast<unsigned char>(g);
//         image.vecData[index + 2] = static_cast<unsigned char>(b);
//     }
// }

/**
 * Swaps the values of two unsigned char variables.
 * 
 * This function takes pointers to two unsigned char variables and swaps their values using a temporary variable.
 * It's a utility function commonly used in algorithms that require elements to be rearranged, such as sorting algorithms.
 *
 * @param a Pointer to the first unsigned char variable.
 * @param b Pointer to the second unsigned char variable.
 */

// Helper functions for 2d blur
//Petala Naya

void swap(unsigned char *a, unsigned char *b)
{
    // Swap the values of two variables
    unsigned char temp = *a;
    *a = *b;
    *b = temp;
}


/**
 * Partitions an array for the quicksort algorithm.
 * 
 * This function reorganizes an array so that all elements less than a chosen pivot value come before the pivot,
 * while all elements greater come after it. The pivot is initially at the end of the portion of the array being
 * partitioned. Elements are swapped as necessary, and finally, the pivot is placed in its correct position in the
 * sorted array. The function returns the index of the pivot after partitioning.
 *
 * @param arr Pointer to the first element of the array to be partitioned.
 * @param low The starting index of the portion of the array to be partitioned.
 * @param high The ending index (inclusive) of the portion of the array to be partitioned, which also serves as the pivot index initially.
 * @return The index where the pivot element is placed after the partitioning.
 */

// Helper function to partition the array
//Petala Naya

int partition(unsigned char *arr, int low, int high)
{
    // Set the pivot
    int pivot = arr[high];
    int i = low - 1;

    // Iterate through the array
    for (int j = low; j <= high - 1; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    // Swap the pivot
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}


/**
 * Sorts elements of a vector within a specified range using the quicksort algorithm.
 * This recursive function sorts a subsection of a vector by dividing it into two parts, based on a pivot element,
 * so that elements less than the pivot are moved before it and elements greater than the pivot are moved after it.
 * It recursively applies the same process to the subarrays before and after the pivot, effectively sorting the
 * entire vector or a specified subsection of it. The function uses the 'partition' function to choose the pivot
 * and perform the initial rearrangement.
 *
 * @param neighborhood Reference to the vector of unsigned char elements to be sorted.
 * @param low The starting index of the subsection of the vector to be sorted.
 * @param high The ending index of the subsection of the vector to be sorted.
 */

// as a sorting alsogithm I will use the quick sort algorithm
//Petala Naya

void sortingNeighbors(std::vector<unsigned char> &neighborhood, int low, int high)
{

    if (low < high)
    {
        // Find the pivot element such that
        int pi = partition(&neighborhood[0], low, high);

        // Recursively sort the elements before
        // and after the pivot element
        sortingNeighbors(neighborhood, low, pi - 1);
        sortingNeighbors(neighborhood, pi + 1, high);
    }
}


/**
 * Applies a median blur filter to an image.
 * This function performs a median blur on an image using a specified kernel size. It processes the image in
 * RGB format (optionally handling images with an alpha channel) by iterating over each pixel, collecting the
 * neighborhood values around it within the kernel, and then setting the pixel's value to the median of these
 * neighborhood values. This filtering technique is effective at reducing noise while preserving edges. The process
 * is separately applied to each color channel (red, green, and blue), and if present, the alpha channel is copied
 * directly without alteration.
 *
 * @param src Pointer to the source image data, an array of unsigned char representing pixel values.
 * @param dst Pointer to the destination image data where the processed image will be stored.
 * @param w Width of the image in pixels.
 * @param h Height of the image in pixels.
 * @param c Number of channels in the image (e.g., 3 for RGB, 4 for RGBA).
 * @param kernelSize Size of the kernel used for the median blur, must be an odd number.
 */

//Petala Naya

void Filter::median_blur(unsigned char *src, unsigned char *dst, int w, int h, int c, int kernelSize)
// 
{
    int points = kernelSize / 2;
    // Create 3 vectors to store the neighborhood
    // of each pixel
    // 1 for RED channel
    // 2 for GREEN channel
    // 3 for BLUE channel
    std::vector<unsigned char> neighborhoodRed;
    std::vector<unsigned char> neighborhoodGreen;
    std::vector<unsigned char> neighborhoodBlue;

    int index = 0;
    int nx = 0;
    int ny = 0;

    // Iterate over each pixel in the image
    for (int i = 0; i < h; ++i)
    {
        for (int j = 0; j < w; ++j)
        {
            // Collect the neighborhood
            // iterate over the kernel
            for (int dy = -points; dy <= points; ++dy)
            {
                for (int dx = -points; dx <= points; ++dx)
                {
                    // check if the pixel is at the edge of the image
                    // and if so, use the edge pixel value
                    nx = std::max(0, std::min(w - 1, j + dx));
                    ny = std::max(0, std::min(h - 1, i + dy));

                    index = ny * w * c + nx * c;

                    // Add the pixel value to the neighborhood

                    neighborhoodRed.push_back(src[index + 0]);
                    if (c > 1)
                    {
                        neighborhoodGreen.push_back(src[index + 1]);
                        neighborhoodBlue.push_back(src[index + 2]);
                    }
                }
            }

            index = i * w * c + j * c;

            // Sort to find median
            int n = neighborhoodRed.size();
            int medianIndex = n / 2;

            // Sort the neighborhood
            sortingNeighbors(neighborhoodRed, 0, n - 1);
            // check if the image is in color
            // if it is not then the neighborhoodRed is the only
            // channel and it does not represents the RED channel
            if (c > 1)
            {
                // Sort the neighborhood of the GREEN channel
                // and the BLUE channel
                sortingNeighbors(neighborhoodGreen, 0, n - 1);
                sortingNeighbors(neighborhoodBlue, 0, n - 1);
            }
            // Set the median pixel value
            dst[index + 0] = neighborhoodRed[medianIndex];
            if (c > 1)
            {
                dst[index + 1] = neighborhoodGreen[medianIndex];
                dst[index + 2] = neighborhoodBlue[medianIndex];
            }
            if (c > 3)
            {
                dst[index + 3] = src[index + 3];
            }

            // Clear the neighborhood
            neighborhoodRed.clear();
            neighborhoodGreen.clear();
            neighborhoodBlue.clear();
        }
    }
}


/**
 * Applies a box blur filter to an image.
 * 
 * This function performs a box blur, averaging the colors of each pixel with those of its neighbors within a
 * specified kernel size. The operation is applied separately to each color channel of the image (red, green, blue),
 * and the alpha channel, if present, is copied directly without modification. This type of blur is uniform, meaning
 * every pixel within the kernel contributes equally to the final color. The result is a softened image with reduced
 * detail and noise. Edge pixels are handled by replicating the nearest edge pixel value to fill the kernel, ensuring
 * the entire image is processed uniformly.
 *
 * @param src Pointer to the source image data, an array of unsigned char representing pixel values.
 * @param dst Pointer to the destination image data where the processed image will be stored.
 * @param w Width of the image in pixels.
 * @param h Height of the image in pixels.
 * @param c Number of channels in the image (e.g., 3 for RGB, 4 for RGBA).
 * @param kernelSize Size of the kernel used for the box blur, must be an odd number.
 */

//Petala Naya

void Filter::box_blur(unsigned char *src, unsigned char *dst, int w, int h, int c, int kernelSize)
{
    int points = kernelSize / 2;

    int sumRed = 0, sumGreen = 0, sumBlue = 0;
    int count = 0;

    int index = 0;

    // Iterate over each pixel in the image
    for (int i = 0; i < h; ++i)
    {
        for (int j = 0; j < w; ++j)
        {
            sumRed = 0, sumGreen = 0, sumBlue = 0;
            count = 0;
            // Collect the neighborhood

            for (int dy = -points; dy <= points; ++dy)
            {
                for (int dx = -points; dx <= points; ++dx)
                {
                    // check if the pixel is at the edge of the image
                    // and if so, use the edge pixel value
                    int nx = std::max(0, std::min(w - 1, j + dx));
                    int ny = std::max(0, std::min(h - 1, i + dy));

                    index = ny * w * c + nx * c;

                    // Add the pixel value to the neighborhood

                    sumRed += (src[index + 0]);
                    count++;
                    if (c > 1)
                    {
                        sumGreen += (src[index + 1]);
                        sumBlue += (src[index + 2]);
                    }
                }
            }

            index = i * w * c + j * c;

            // Set the average pixel value
            dst[index + 0] = sumRed / count;
            if (c > 1)
            {
                // Set the average pixel value of the GREEN channel
                dst[index + 1] = sumGreen / count;
                // Set the average pixel value of the BLUE channel
                dst[index + 2] = sumBlue / count;
            }
            if (c > 3)
            {
                dst[index + 3] = src[index + 3];
            }
        }
    }
}


/**
 * Generates a 2D Gaussian kernel.
 * 
 * This function creates a square Gaussian kernel, which is used for blurring and smoothing in image processing.
 * The size of the kernel determines its width and height, which are equal, and the standard deviation (sigma) is
 * calculated based on the kernel size to ensure optimal blurring effect. The Gaussian function is applied to each
 * element of the kernel, and the resulting values are normalized so that their sum equals 1. This normalization
 * ensures that applying the kernel to an image preserves the overall brightness.
 *
 * @param kernelSize The size (width and height) of the kernel; it must be an odd number to have a central pixel.
 * @return A 2D vector of doubles representing the Gaussian kernel.
 */

// Petala Naya

std::vector<std::vector<double>> generateGaussianKernel(
    int kernelSize)

{
    // Generate a 2D Gaussian kernel
    // calculate sigma (standard deviation)
    double sigma = 0.3 * ((kernelSize - 1) * 0.5 - 1) + 0.8;
    std::vector<std::vector<double>> kernel(kernelSize,
                                            std::vector<double>(kernelSize));
    double sum = 0.0;
    int halfSize = kernelSize / 2;
    double value = 0.0;

    double powsigma = 2 * std::pow(sigma, 2);

    // Generate the kernel

    for (int i = -halfSize; i <= halfSize; i++)
    {
        for (int j = -halfSize; j <= halfSize; j++)
        {
            // Calculate the value of the Gaussian kernel at the current position
            value = (1 / (M_PI * powsigma)) *
                    std::exp(-(std::pow(i, 2) + std::pow(j, 2)) / (powsigma));
            kernel[i + halfSize][j + halfSize] = value;
            sum += value;
        }
    }

    // Normalize the kernel
    for (int i = 0; i < kernelSize; ++i)
        for (int j = 0; j < kernelSize; ++j)
            // Normalize the kernel
            kernel[i][j] /= sum;

    return kernel;
}


/**
 * Applies a Gaussian blur to an image using a precomputed Gaussian kernel.
 * 
 * This function blurs an image by applying a Gaussian kernel across its pixels. The kernel is generated based on the
 * specified size, influencing the blur's extent. The function supports images with multiple channels (e.g., RGB or RGBA),
 * applying the blur to each color channel separately. The alpha channel, if present, is copied directly without modification.
 * This method of blurring is effective at reducing image noise and smoothing details, commonly used in preprocessing steps
 * for image analysis and enhancement.
 *
 * @param src Pointer to the source image data, an array of unsigned char representing pixel values.
 * @param dst Pointer to the destination image data where the processed image will be stored.
 * @param w Width of the image in pixels.
 * @param h Height of the image in pixels.
 * @param c Number of channels in the image (e.g., 3 for RGB, 4 for RGBA).
 * @param kernelSize Size of the Gaussian kernel used for blurring; determines the blur radius.
 */

// Petala Naya

void Filter::applyGaussianKernel(unsigned char *src, unsigned char *dst, int w,
                                 int h, int c, int kernelSize)
{
    std::vector<std::vector<double>> kernel =
        generateGaussianKernel(kernelSize);
    int halfSize = kernelSize / 2;

    // Apply Gaussian blur
    for (int i = 0; i < h; ++i)
    {
        for (int j = 0; j < w; ++j)
        {
            double red = 0.0, green = 0.0, blue = 0.0;
            for (int dx = -halfSize; dx <= halfSize; dx++)
            {
                for (int dy = -halfSize; dy <= halfSize; dy++)
                {
                    // Calculate the position of the current pixel in the kernel
                    int x = std::max(0, std::min(j + dx, w - 1));
                    int y = std::max(0, std::min(i + dy, h - 1));

                    // Calculate the index of the current pixel in the kernel
                    int indexKernel = y * w * c + x * c;

                    // Calculate the value of the kernel at the current position
                    double kernelValue = kernel[halfSize + dx][halfSize + dy];
                    red += src[indexKernel + 0] * kernelValue;
                    if (c > 1)
                    {
                        // If the image has more than 1 channel,
                        // apply the kernel to the other channels
                        green += src[indexKernel + 1] * kernelValue;
                        blue += src[indexKernel + 2] * kernelValue;
                    }
                }
            }

            int indexData = i * w * c + j * c;

            // Set the new value of the pixel in the blurred image
            dst[indexData + 0] = std::min(std::max(int(red), 0), 255);
            if (c > 1)
            {
                dst[indexData + 1] = std::min(std::max(int(green), 0), 255);
                dst[indexData + 2] = std::min(std::max(int(blue), 0), 255);
            }
            if (c > 3)
            {
                dst[indexData + 3] = src[indexData + 3];
            }
        }
    }
}

/**
 * Applies a specified type of blur to an image.
 * 
 * This function supports three types of blur: median ("Medium"), box ("Box"), and Gaussian ("Gaussian"), each
 * using a different method to smooth the image. The function modifies the image in place, applying the chosen blur
 * filter based on the kernel size, which affects the extent of the blurring effect. This is particularly useful for
 * noise reduction, detail smoothing, or preparing the image for further processing steps such as edge detection.
 *
 * Note: There's a typo in "Medium"; it should likely be "Median" for consistency with the naming of the median blur method.
 *
 * @param image The image to be processed, encapsulated in an Image class that includes data, width, height, and channels.
 * @param filterType A string indicating the type of blur to apply ("Median", "Box", or "Gaussian").
 * @param kernelSize The size of the kernel to be used for the blur operation; impacts the blur intensity.
 */

// Leng Peiyi
// Lin Tao

void Filter::applyBlur(Image &image, const std::string &filterType, int kernelSize)
{
    int width = image.getWidth();
    int height = image.getHeight();
    int channels = image.getChannel();
    unsigned char *output = new unsigned char[width * height * channels];

    // Assuming median_blur, box_blur, and applyGaussianKernel are member functions of Image
    // and they all modify the "output" buffer in some way.
    if (filterType == "median")
    {
        median_blur(image.data, output, width, height, channels, kernelSize);
    }
    else if (filterType == "box")
    {
        box_blur(image.data, output, width, height, channels, kernelSize);
    }
    else if (filterType == "gaussian")
    {
        applyGaussianKernel(image.data, output, width, height, channels, kernelSize);
    }
    else
    {
        // Optionally handle unknown filter type
        std::cerr << "Unknown filter type: " << filterType << std::endl;
        // Handle error, for example, by returning nullptr or an unmodified image.
        delete[] output;
        // return nullptr;
    }

    image.data = output;
    // return output;
}


/**
 * Applies a sequence of filters to an image.
 * 
 * This function iterates over a list of specified filters and applies them to the input image in order. It supports
 * edge detection filters ("Sobel", "Robert", "Prewitt", "Scharr") and blur filters ("Box", "Medium", "Gaussian").
 * Edge detection filters are applied with replication padding, and blur filters use the specified kernel size. This
 * allows for complex image processing sequences, such as applying a blur filter to smooth the image before performing
 * edge detection. If an unrecognized filter is encountered, an error message is printed.
 *
 * Note: There's a typo in "Medium"; it should likely be "Median" for consistency with the naming of the median blur method.
 *
 * @param image The image to be processed, modified in place.
 * @param filters A vector of strings indicating the sequence of filters to apply.
 * @param kernelSize The size of the kernel for blur operations; does not affect edge detection filters.
 */

// Leng Peiyi
// Lin Tao

void Filter::applyMultipleFilters(Image &image, const std::vector<std::string> filters, int kernelSize)
{
    for (const auto &filter : filters)
    {
        if (filter == "Sobel" || filter == "Robert" || filter == "Prewitt" || filter == "Scharr")
        {
            Filter::applyEdgeDetection(image, filter, PaddingMethod::REPLICATE);
        }
        else if (filter == "box" || filter == "median" || filter == "gaussian")
        {
            Filter::applyBlur(image, filter, kernelSize);
        }
        else
        {
            std::cerr << "Input filters should be Robert / Prewitt / Scharr / Box / Medium / Gaussian" << std::endl;
        }
    }
}


/**
 * Adjusts the brightness of an image, either automatically based on its average pixel intensity or to a specified value.
 * 
 * If the brightness parameter is left at its default (-256), the function calculates the image's average brightness
 * and adjusts it towards a neutral value (128), aiming for an overall medium brightness. If a specific brightness
 * value is provided, it directly adds this value to each pixel's intensity across all channels except the alpha channel
 * in RGBA images. The brightness adjustment respects the valid range of pixel values (0-255), clipping any values that
 * fall outside this range.
 *
 * @param data Pointer to the image's pixel data, modified in place.
 * @param w Width of the image in pixels.
 * @param h Height of the image in pixels.
 * @param c Number of channels in the image data (3 for RGB, 4 for RGBA).
 * @param brightness Optional brightness adjustment value; if -256, adjusts brightness automatically.
 */

// Brightness
// Petala Naya

void adjust_brightness(unsigned char *data, int w, int h,
                       int c, int brightness = -256)
{
    // we initialised the optional brightness value to -256
    // If brightness is set to -256,
    // calculate the average value of all pixels in all channels
    long long sum = 0;
    // Calculate the number of pixels
    int pixelCount = w * h;
    int index = 0;

    // Calculate the sum for automatic brightness adjustment
    if (brightness == -256)
    {
        // Calculate the sum of all pixels in all channels
        for (int i = 0; i < w; i++)
        {
            for (int j = 0; j < h; j++)
            {
                for (int k = 0; k < c; k++)
                {
                    index = i * h * c + j * c + k;
                    // Skip alpha channel for RGBA images
                    if (k == 3)
                        continue;
                    sum += data[index];
                }
            }
        }
        // Calculate the average value of all pixels in all channels
        int channelCount = (c == 4) ? 3 : c;
        // Set brightness to the average value
        brightness = 128 - static_cast<int>(sum /
                                            (pixelCount * channelCount));
    }
    // Adjust brightness
    for (int i = 0; i < w; i++)
    {
        // Loop through each pixel
        for (int j = 0; j < h; j++)
        {
            for (int k = 0; k < c; k++)
            {
                // Calculate the index of the pixel
                index = i * h * c + j * c + k;
                // Skip alpha channel for RGBA images
                if (k == 3)
                    continue;
                // Add brightness to the pixel value
                int value = data[index] + brightness;
                // Set the pixel value to the new value
                data[index] =
                    static_cast<unsigned char>(
                        std::max(0, std::min(255, value)));
                // Ensure the value is between 0 and 255
            }
        }
    }
}


/**
 * Adjusts the brightness of an image using a specified value or automatically based on the image's average brightness.
 * 
 * This function is a wrapper that calls the `adjust_brightness` function, applying the brightness adjustment directly
 * to the image's pixel data. The adjustment can be made either by specifying a desired brightness value or allowing the
 * function to automatically calculate an adjustment value aimed at achieving a neutral brightness level. The automatic
 * adjustment is triggered by not specifying the brightness parameter or setting it to its default value.
 *
 * @param image The image object whose brightness is to be adjusted, modified in place.
 * @param brightness The brightness adjustment value; if not provided or set to its default (-256), brightness is adjusted automatically.
 */

// Leng Peiyi
// Lin Tao

void Filter::AdjustBrightness(Image &image, int brightness)
{
    adjust_brightness(image.data, image.getWidth(), image.getHeight(), image.getChannel(), brightness);
}

// Convert to Gray
// Baumann Nina
void grayscale(unsigned char *data, int w, int h, int c)
{

    // check if Image has 3 Channels
    if (c >= 3)
    {
        // calculate image size
        int size = w * h;
        // loop through Pixels
        for (int i = 0; i < size; ++i)
        {

            unsigned char *p = data + c * i;
            // 
            unsigned char g = static_cast<unsigned char>(0.2126 * p[0] + 0.7152 * p[1] + 0.0722 * p[2]);
            p[0] = g;
            p[1] = g;
            p[2] = g;
        }
    }
    else
    {
        std::cerr << "not enough channels to convert to Grayscale";
    }
}

void Filter::Grayscale(Image &image)
{
    grayscale(image.data, image.getWidth(), image.getHeight(), image.getChannel());
}


/**
 * Applies a "salt and pepper" noise effect to an image with three or more channels.
 * 
 * This function introduces random specks of black and white pixels across the image, simulating a common form of noise
 * seen in digital images. The percentage of the image to be affected by this noise is specified by the caller. The function
 * randomly selects pixels to be turned into either black (salt) or white (pepper), based on a specified percentage of the
 * total pixel count. This effect is only applied to images with at least three channels (e.g., RGB images), as it modifies
 * the color channels directly. If the image does not meet the channel requirement, an error message is printed.
 *
 * @param data Pointer to the image's pixel data, modified in place.
 * @param w Width of the image in pixels.
 * @param h Height of the image in pixels.
 * @param c Number of channels in the image data (must be 3 or more).
 * @param percentage The percentage of the image's pixels that will be affected by the noise.
 */

// Baumann Nina

void saltandPepper(unsigned char *data, int w, int h, int c, int percentage)
{
    
        std::random_device rd;
        std::mt19937 shuffle(rd());
 
        std::vector<int> pixelindices(w * h);
        std::iota(pixelindices.begin(), pixelindices.end(), 0);
        std::shuffle(pixelindices.begin(), pixelindices.end(), shuffle);
        std::uniform_int_distribution<> Colordis(0, 1);
 
        // calculate image size to be changed
        int sizechange = static_cast<int>((w * h) * (percentage / 100.0f));
        // loop through Pixels
          for (int i = 0; i < sizechange; ++i)
        {
 
            int index = pixelindices[i];
            unsigned char *p = data + c * index;
 
            // Outcomes 0: Black, 1: White
 
            int Color = Colordis(shuffle);
            // Black
            if (Color == 0) {
            for(int ch = 0; ch < c; ++ch) {
                p[ch] = 0;
            }
        } else {
            // White
            for(int ch = 0; ch < c; ++ch) {
                p[ch] = 255;
            }
        }
    
    
}}
// Leng Peiyi
// Lin Tao
void Filter::SaltandPepper(Image &image, int percentage)
{
    saltandPepper(image.data, image.getWidth(), image.getHeight(), image.getChannel(), percentage);
}

/**
 * Applies histogram equalization to a grayscale image to enhance its contrast.
 * 
 * This function first computes the histogram of the grayscale values in the image. It then calculates the cumulative
 * distribution function (CDF) from the histogram and normalizes it. The normalized CDF is used to map the original
 * grayscale values to new values that spread more evenly across the available range, effectively enhancing the contrast
 * of the image. The process involves converting the color image to grayscale, but it operates directly on the grayscale
 * values for histogram equalization. This technique is particularly useful for images with poor contrast, making details
 * more visible.
 *
 * @param image The image object to be processed, which is modified in place.
 */
void Filter::histogramEqualizationGrayscale(Image &image)
{
    // Calculate histogram
    std::vector<int> histogram(256, 0);
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel pixel = image.getPixel(x, y);
            unsigned char grayscale = rgbToGrayscale(pixel);
            histogram[grayscale]++;
        }
    }

    // Calculate cumulative distribution function (CDF)
    std::vector<int> cdf(256, 0);
    std::partial_sum(histogram.begin(), histogram.end(), cdf.begin());

    // Normalize the CDF
    int cdfMin = *std::min_element(cdf.begin(), cdf.end());
    float scale = 255.0f / (image.getWidth() * image.getHeight() - cdfMin);

    // Apply histogram equalization
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel pixel = image.getPixel(x, y);
            unsigned char grayscale = rgbToGrayscale(pixel);
            unsigned char equalizedValue = static_cast<unsigned char>((cdf[grayscale] - cdfMin) * scale);
            Pixel newPixel = {equalizedValue, equalizedValue, equalizedValue};
            image.setPixel(x, y, newPixel);
        }
    }
}

/**
 * Applies histogram equalization to the lightness channel of an image in the HSL color space to enhance its contrast.
 * 
 * This function converts each pixel from RGB to HSL color space, then performs histogram equalization on the lightness
 * (L) channel. The equalized lightness values are then used to convert the image back to RGB color space. This process
 * improves the contrast of the image by redistributing the lightness values more evenly across the available range,
 * making the image appear clearer and more detailed. This method is beneficial for images with low contrast in their
 * lightness, enhancing the visibility of features and details.
 *
 * @param image The image object to be processed, which is modified in place.
 */
void Filter::histogramEqualizationHSL(Image &image)
{
    // Convert RGB to HSL and calculate histogram for the Lightness channel
    std::vector<int> histogram(256, 0);
    std::vector<float> hChannel(image.getWidth() * image.getHeight());
    std::vector<float> sChannel(image.getWidth() * image.getHeight());
    std::vector<float> lChannel(image.getWidth() * image.getHeight());

    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel rgbPixel = image.getPixel(x, y);
            float fR = rgbPixel.r / 255.0f;
            float fG = rgbPixel.g / 255.0f;
            float fB = rgbPixel.b / 255.0f;

            float fH, fS, fL;
            RGBtoHSL(fR, fG, fB, fH, fS, fL);

            int index = y * image.getWidth() + x;
            hChannel[index] = fH;
            sChannel[index] = fS;
            lChannel[index] = fL;

            int lInt = static_cast<int>(fL * 255.0f);
            histogram[lInt]++;
        }
    }

    // ... Rest of the histogram equalization process is the same as grayscale ...

    // Calculate cumulative distribution function (CDF)
    std::vector<int> cdf(256, 0);
    std::partial_sum(histogram.begin(), histogram.end(), cdf.begin());

    // Normalize the CDF
    int cdfMin = *std::min_element(cdf.begin(), cdf.end());
    float scale = 255.0f / (image.getWidth() * image.getHeight() - cdfMin);

    // Apply histogram equalization on the Lightness channel and convert back to RGB
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            int index = y * image.getWidth() + x;
            int lInt = static_cast<int>(lChannel[index] * 255.0f);
            unsigned char equalizedLValue = static_cast<unsigned char>((cdf[lInt] - cdfMin) * scale);

            float fH = hChannel[index];
            float fS = sChannel[index];
            float fL = equalizedLValue / 255.0f;

            float fR, fG, fB;
            HSLtoRGB(fH, fS, fL, fR, fG, fB);

            Pixel newPixel = {
                static_cast<unsigned char>(fR * 255),
                static_cast<unsigned char>(fG * 255),
                static_cast<unsigned char>(fB * 255)};
            image.setPixel(x, y, newPixel);
        }
    }
}

/**
 * Applies histogram equalization to the value channel of an image in the HSV color space to enhance its contrast.
 * 
 * By converting the image from RGB to HSV, this function specifically targets the value (brightness) component for
 * histogram equalization. After calculating the histogram of the value channel, it applies equalization to redistribute
 * the brightness levels across the image more evenly. This method significantly improves the image's contrast, making
 * details more visible, especially in areas that were previously too dark or too light. The equalized value channel is
 * then combined with the original hue and saturation channels, and the image is converted back to RGB. This technique is
 * particularly effective for images that suffer from poor contrast due to lighting conditions.
 *
 * @param image The image object to be processed, which is modified in place.
 */
void Filter::histogramEqualizationHSV(Image &image)
{
    // Convert RGB to HSV and calculate histogram for the Value channel
    std::vector<int> histogram(256, 0);
    std::vector<float> hChannel(image.getWidth() * image.getHeight());
    std::vector<float> sChannel(image.getWidth() * image.getHeight());
    std::vector<float> vChannel(image.getWidth() * image.getHeight());

    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            Pixel rgbPixel = image.getPixel(x, y);
            float fR = rgbPixel.r / 255.0f;
            float fG = rgbPixel.g / 255.0f;
            float fB = rgbPixel.b / 255.0f;

            float fH, fS, fV;
            RGBtoHSV(fR, fG, fB, fH, fS, fV);

            int index = y * image.getWidth() + x;
            hChannel[index] = fH;
            sChannel[index] = fS;
            vChannel[index] = fV;

            int vInt = static_cast<int>(fV * 255.0f);
            histogram[vInt]++;
        }
    }

    // ... Rest of the histogram equalization process is the same as grayscale ...
    // ... Convert RGB to HSV and calculate histogram for the Value channel ...

    // Calculate cumulative distribution function (CDF)
    std::vector<int> cdf(256, 0);
    std::partial_sum(histogram.begin(), histogram.end(), cdf.begin());

    // Normalize the CDF
    int cdfMin = *std::min_element(cdf.begin(), cdf.end());
    float scale = 255.0f / (image.getWidth() * image.getHeight() - cdfMin);

    // Apply histogram equalization on the Value channel and convert back to RGB
    for (int y = 0; y < image.getHeight(); ++y)
    {
        for (int x = 0; x < image.getWidth(); ++x)
        {
            int index = y * image.getWidth() + x;
            int vInt = static_cast<int>(vChannel[index] * 255.0f);
            unsigned char equalizedVValue = static_cast<unsigned char>((cdf[vInt] - cdfMin) * scale);

            float fH = hChannel[index];
            float fS = sChannel[index];
            float fV = equalizedVValue / 255.0f;

            float fR, fG, fB;
            HSVtoRGB(fH, fS, fV, fR, fG, fB);

            Pixel newPixel = {
                static_cast<unsigned char>(fR * 255),
                static_cast<unsigned char>(fG * 255),
                static_cast<unsigned char>(fB * 255)};
            image.setPixel(x, y, newPixel);
        }
    }
}


/**
 * Applies a median blur filter across a sequence of 3D image data (e.g., a video or a stack of images).
 * 
 * This function processes a 3D array of images, applying a median blur to each image considering a 3D neighborhood
 * around each pixel across the spatial (width, height) and temporal (time or depth) dimensions. It is particularly
 * useful for noise reduction in video sequences or volumetric datasets where temporal consistency is as important as
 * spatial smoothness. The function supports multi-channel data (e.g., RGB or RGBA) and ensures that the median filtering
 * is applied independently to each color channel. The kernel size affects the extent of blurring and the size of the
 * neighborhood considered for the median calculation.
 *
 * @param src Pointer to the vector holding pointers to source image data, representing the sequence of images to be processed.
 * @param dst Pointer to the vector holding pointers to destination image data, where the processed images will be stored.
 * @param w Width of each image in pixels.
 * @param h Height of each image in pixels.
 * @param c Number of channels in the image data (e.g., 3 for RGB, 4 for RGBA).
 * @param t Total number of images in the sequence.
 * @param kernelSize Size of the kernel used for the median blur, affecting the neighborhood's spatial and temporal dimensions.
 */

// 3D filter
//  3D meidan blur
// Baumann Nina

void median_blur_3d(std::vector<unsigned char *> *src, std::vector<unsigned char *> *dst, int w, int h, int c, int t, int kernelSize)
{
    int points = kernelSize / 2;
    int imageSize = w * h * c;
    // iterate through images
    for (int z = 0; z < t; ++z)
    {
        std::cout << "current z: " << z << std::endl;
        // iterate through pixels
        for (int i = 0; i < h; ++i)
        {
            for (int j = 0; j < w; ++j)
            {
                // define neighborhood vectors which hold the data of the pixels in the kernel
                std::vector<unsigned char> neighborhoodRed, neighborhoodGreen, neighborhoodBlue;
                // collect the neighborhood
                for (int dz = -points; dz <= points; ++dz)
                {
                    // check if pixel at the edge of the image, if so use edge pixel value
                    int nz = std::max(0, std::min(t - 1, z + dz));
                    for (int dy = -points; dy <= points; ++dy)
                    {
                        // check if pixel at the edge of the image, if so use edge pixel value
                        int ny = std::max(0, std::min(h - 1, i + dy));
                        for (int dx = -points; dx <= points; ++dx)
                        {
                            // check if pixel at the edge of the image, if so use edge pixel value
                            int nx = std::max(0, std::min(w - 1, j + dx));
                            unsigned char *currImageSrc = (*src)[nz];
                            int index = ny * w * c + nx * c;

                            neighborhoodRed.push_back(currImageSrc[index + 0]);
                            if (c > 1)
                            {
                                neighborhoodGreen.push_back(currImageSrc[index + 1]);
                                neighborhoodBlue.push_back(currImageSrc[index + 2]);
                            }
                        }
                    }
                }

                // Find Median
                int n = neighborhoodRed.size();
                int medianIndex = n / 2;
                sortingNeighbors(neighborhoodRed, 0, n - 1);
                unsigned char medianRed = neighborhoodRed[medianIndex];

                unsigned char medianGreen = 0, medianBlue = 0;
                if (c > 1)
                {
                    sortingNeighbors(neighborhoodGreen, 0, n - 1);
                    sortingNeighbors(neighborhoodBlue, 0, n - 1);
                    medianGreen = neighborhoodGreen[medianIndex];

                    medianBlue = neighborhoodBlue[medianIndex];
                }

                // Write median values to dst
                unsigned char *currImageDst = (*dst)[z];
                int dstIndex = i * w * c + j * c;
                currImageDst[dstIndex + 0] = medianRed;
                if (c > 1)
                {
                    currImageDst[dstIndex + 1] = medianGreen;
                    currImageDst[dstIndex + 2] = medianBlue;
                }
                if (c > 3)
                {
                    // Optionally handle the alpha channel or any other additional channels by copying them directly or processing as needed
                    currImageDst[dstIndex + 3] = (*src)[z][dstIndex + 3];
                }
            }
        }
    }
}



/**
 * Generates a 3D Gaussian kernel.
 * This function creates a cubic Gaussian kernel, which can be used for smoothing or blurring 3D data (e.g., volumetric images, 3D models).
 * The kernel size determines its width, height, and depth, which are all equal. The standard deviation (sigma) of the Gaussian distribution
 * is calculated based on the kernel size to ensure an effective blurring effect. Each element of the kernel is computed using the Gaussian
 * formula, taking into account its distance from the center. The resulting kernel values are then normalized so that their sum equals 1.
 * This normalization ensures that applying the kernel to a dataset preserves the overall intensity.
 *
 * @param kernelSize The size (width, height, and depth) of the kernel; it must be an odd number to have a central element.
 * @return A 3D vector of doubles representing the Gaussian kernel.
 */

// 3D Gaussian
// 
// Petala Naya

std::vector<std::vector<std::vector<double>>> generate3DGaussianKernel(int kernelSize)
{
    double sigma = 0.3 * ((kernelSize - 1) * 0.5 - 1) + 0.8;
    std::vector<std::vector<std::vector<double>>> kernel(kernelSize,
                                          std::vector<std::vector<double>>(kernelSize,
                                                                 std::vector<double>(kernelSize)));
    double sum = 0.0;
    int halfSize = kernelSize / 2;
    double value = 0.0;

    double powsigma = 2 * pow(sigma, 2);

    // Generate the kernel

    for (int x = -halfSize; x <= halfSize; x++)
    {
        for (int y = -halfSize; y <= halfSize; y++)
        {
            for (int z = -halfSize; z <= halfSize; z++)
            {
                // Calculate the value of the Gaussian kernel at the current position
                value = (1 / (M_PI * powsigma)) *
                        exp(-(pow(x, 2) + pow(y, 2) + pow(z, 2)) / powsigma);
                kernel[x + halfSize][y + halfSize][z + halfSize] = value;
                sum += value;
            }
        }
    }

    // Normalize the kernel
    for (int x = 0; x < kernelSize; x++)
        for (int y = 0; y < kernelSize; y++)
            for (int z = 0; z < kernelSize; z++)
                kernel[x][y][z] /= sum;

    return kernel;
}


/**
 * Applies a 3D Gaussian blur to a sequence of images or 3D data using a precomputed Gaussian kernel.
 * 
 * This function processes a stack of images (or 3D volume) by applying a Gaussian kernel in all three dimensions
 * (width, height, and temporal or depth dimension). It's designed to smooth or blur 3D data, such as video sequences
 * or volumetric scans, considering spatial and temporal (or depth) coherence. The function supports multi-channel data
 * (e.g., RGB images), applying the blur to each color channel independently. The kernel size influences the extent of
 * the blurring effect, with larger kernels producing more pronounced blurring. This method is useful for noise reduction,
 * data smoothing, or preparing data for further analysis.
 *
 * @param src Pointer to the vector holding pointers to source data arrays, representing the sequence of images or 3D volume slices to be processed.
 * @param dst Pointer to the vector holding pointers to destination data arrays, where the processed data will be stored.
 * @param w Width of each image or slice in pixels.
 * @param h Height of each image or slice in pixels.
 * @param c Number of channels in the data (e.g., 3 for RGB, 4 for RGBA).
 * @param t Total number of images or slices in the sequence.
 * @param kernelSize Size of the Gaussian kernel used for blurring; determines the blur radius.
 */
// Petala Naya

void Filter::apply3DGaussianKernel(std::vector<unsigned char*> *src, std::vector<unsigned char*> *dst, int w, int h, int c, int t, int kernelSize) {


    auto kernel = generate3DGaussianKernel(kernelSize);
    int halfSize = kernelSize / 2;

    // Iterate through the 3D stack
    for (int z = 0; z < t; ++z) {
        std::cout << "current z: " << z << std::endl;
        // Iterate through pixels
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                // double val[c] = {0}; // Temporary storage for new pixel values, supports up to 4 channels
                std::vector<double> val(c, 0.0);
                // Collect neighborhood weighted sums
                for (int dz = -halfSize; dz <= halfSize; ++dz) {
                    int nz = std::max(0, std::min(z + dz, t - 1));
                    for (int dy = -halfSize; dy <= halfSize; ++dy) {
                        int ny = std::max(0, std::min(y + dy, h - 1));
                        for (int dx = -halfSize; dx <= halfSize; ++dx) {
                            int nx = std::max(0, std::min(x + dx, w - 1));
                            unsigned char* currImageSrc = (*src)[nz];
                            int index = (ny * w + nx) * c;
                            double kernelValue = kernel[dx + halfSize][dy + halfSize][dz + halfSize];

                            for (int channel = 0; channel < c; ++channel) {
                                val[channel] += currImageSrc[index + channel] * kernelValue;
                            }
                        }
                    }
                }

                // Write the new values to the destination image
                unsigned char* currImageDst = (*dst)[z];
                int dstIndex = (y * w + x) * c;
                for (int channel = 0; channel < c; ++channel) {
                    currImageDst[dstIndex + channel] = std::min(std::max(int(val[channel]), 0), 255);
                }
            }
        }
    }
}


/**
 * Applies a 3D blur effect to a volumetric dataset using either a median or Gaussian filter.
 * 
 * This function processes a volume, represented by a stack of 2D slices, and applies a specified type of blur filter
 * across the spatial and depth dimensions. It supports "Median" and "Gaussian" blur types, which can help in reducing
 * noise or smoothing the data across both spatial and temporal (or depth) dimensions. The function allocates memory
 * for the output data and updates the volume with the new blurred data after applying the filter. The choice of filter
 * and the kernel size influence the extent of blurring, with larger kernels producing a more pronounced effect.
 * 
 * @param volume The volumetric data to be processed, encapsulated in a Volume class that includes data slices, width, height, depth, and channels.
 * @param filterType A string indicating the type of blur to apply ("Median" or "Gaussian").
 * @param kernelSize The size of the kernel for the blur operation; affects the blur intensity and range.
 */

// Leng Peiyi
// Lin Tao

void Filter::apply3DBlur(Volume &volume, const std::string &filterType, int kernelSize)
{
    int width = volume.getWidth();
    int height = volume.getHeight();
    int channels = volume.getChannel();
    int depth = volume.getDepth();

    std::vector<unsigned char*> dst;
    for (int i = 0; i < depth; ++i) {
        unsigned char* outputSlice = new unsigned char[width * height * channels];
        // unsigned char* outputSlice = new unsigned char[width * height * channels];
        dst.push_back(outputSlice);
    }

    // median_blur_3d(&images, &dst, width, height, channels, numberimages, kernelsize);

    // Assuming median_blur, box_blur, and applyGaussianKernel are member functions of Image
    // and they all modify the "output" buffer in some way.
    if (filterType == "Median")
    {
        median_blur_3d(volume.slicesData, &dst, width, height, channels, depth, kernelSize);
    }
    else if (filterType == "Gaussian")
    {
        apply3DGaussianKernel(volume.slicesData, &dst, width, height, channels, depth, kernelSize);
    }
    else
    {
        std::cerr << "Unknown filter type: " << filterType << std::endl;
    }

    std::cout << "dst length after apply blur " << dst.size() << std::endl;
    // volume.slicesData = &dst;
    volume.updateSlices(dst);
    std::cout << "slice data length after assginning from dst " << (*volume.slicesData).size() << std::endl;
    // return output;
}