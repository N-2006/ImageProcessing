#include "Image.h"
#include <iostream>
#include <cstring>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

/*
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

// Lin Tao
// Default constructor
Image::Image() : data(nullptr), width(0), height(0), channels(0) {}

// Lin Tao
// Constructor with width, height and channels
Image::Image(int w, int h, int ch) : width(w), height(h), channels(ch) {
    size_t dataSize = static_cast<size_t>(width) * height * channels;
    data = new unsigned char[dataSize];
    std::fill_n(data, dataSize, 0);
}

// Lin Tao
// Constructor with width, height and default color
Image::Image(int width, int height, Pixel defaultColor)
    : width(width), height(height), channels(3) {
    data = new unsigned char[width * height * channels];
    for (int i = 0; i < width * height; ++i) {
        data[i * channels] = defaultColor.r;
        data[i * channels + 1] = defaultColor.g;
        data[i * channels + 2] = defaultColor.b;
    }
}

// Lin Tao
Image::Image(Image&& other) noexcept
    : data(other.data), width(other.width), height(other.height), channels(other.channels) {
    other.data = nullptr;
    other.width = 0;
    other.height = 0;
    other.channels = 0;
}

// Lin Tao
// Destructor
Image::~Image() {
    if (data) {
        stbi_image_free(data);
    }
}


/**
 * Loads an image from a file into the Image object.
 * 
 * This function attempts to load an image from the specified file path into the current Image object. It uses
 * stb_image.h (assumed to be included elsewhere) for image loading, which supports various image formats. The function
 * updates the Image object's data, width, height, and channels fields based on the loaded image. If the image cannot
 * be loaded (e.g., due to a missing file or unsupported format), the function prints an error message and returns false.
 *
 * @param filePath The path to the image file to be loaded.
 * @return True if the image is successfully loaded; false otherwise.
 */

// Lin Tao
// load image from file

bool Image::loadImage(const std::string& filePath) {
    data = stbi_load(filePath.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Error loading image." << std::endl;
        return false;
    }

    return true;
}


/**
 * Saves the current Image object to a file in PNG format.
 * 
 * This function attempts to save the image data held by the Image object to a specified file path in PNG format.
 * It uses stb_image_write.h (assumed to be included elsewhere) for image saving, which supports writing to various
 * formats including PNG. The image is saved with the object's current width, height, channels, and pixel data. If the
 * image cannot be saved (e.g., due to file system permissions or an invalid path), the function prints an error message
 * and returns false, indicating failure.
 *
 * @param filePath The path where the image file will be saved.
 * @return True if the image is successfully saved; false otherwise.
 */

// Lin Tao
// save image to file

bool Image::saveImage(const std::string& filePath) {
    int success = stbi_write_png(filePath.c_str(), width, height, channels, data, width * channels);
    if (!success) {
        std::cerr << "Error saving image." << std::endl;
        return false;
    }
    return true;
}


/**
 * Retrieves the color of a pixel at a specified location in the image.
 * 
 * This function calculates the index of the pixel based on its x and y coordinates and the image's width and channels.
 * It then constructs and returns a Pixel object containing the RGB values of the pixel. If the image has more than
 * three channels (e.g., an alpha channel in RGBA images), only the first three channels (assumed to be RGB) are used to
 * construct the Pixel object.
 *
 * @param x The x-coordinate of the pixel.
 * @param y The y-coordinate of the pixel.
 * @return A Pixel object containing the RGB values of the specified pixel.
 */

// Lin Tao
// get pixel at (x, y)

Pixel Image::getPixel(int x, int y) const {
    int index = (y * width + x) * channels;
    return Pixel{data[index], data[index + 1], data[index + 2]};
}


/**
 * Sets the color of a pixel at a specified location in the image.
 * 
 * This function calculates the index of the pixel based on its x and y coordinates and the image's width and number of channels.
 * It then updates the pixel data at the calculated index with the RGB values provided in the Pixel object. The function supports
 * images with multiple channels but assumes that the first three channels represent the RGB values. If the image has more than
 * three channels (e.g., an alpha channel in RGBA images), this function only updates the RGB channels and leaves any additional
 * channels unmodified.
 *
 * @param x The x-coordinate of the pixel to update.
 * @param y The y-coordinate of the pixel to update.
 * @param pixel A Pixel object containing the new RGB values for the pixel.
 */

// Lin Tao
// set pixel at (x, y)

void Image::setPixel(int x, int y, Pixel pixel) {
    int index = (y * width + x) * channels;
    data[index] = pixel.r;
    if (channels > 1) {
        data[index + 1] = pixel.g;
        data[index + 2] = pixel.b;
    }
}
