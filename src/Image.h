#ifndef IMAGE_H
#define IMAGE_H

#include <string>
#include <vector>
#include "stb_image.h"
#include "stb_image_write.h"

/**
 * @brief Struct for representing a pixel in an image
 * This struct is used to represent a pixel in an image. It contains three unsigned char values for the red, green, and blue channels.
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
 */

struct Pixel
{
    unsigned char r, g, b;
};
/**
 * @brief Class for representing an image
 * This class is used to represent an image. It contains the width, height, and number of channels of the image, as well as the pixel data.
 * 
 */
class Image
{
private:
    /**
     * @brief The width, height, and number of channels in the image
     * 
     */
    int width, height, channels;

public:
    /**
     * @brief The pixel data of the image
     * 
     */
    unsigned char *data = nullptr;

    /**
     * @brief Construct a new Image object
     * 
     */
    Image();
    /**
     * @brief Construct a new Image object
     * 
     * @param w The width of the image
     * @param h The height of the image
     * @param ch The number of channels in the image
     */
    Image(int w, int h, int ch);
    /**
     * @brief Destroy the Image object
     * 
     */
    ~Image();
    /**
     * @brief Load an image from a file
     * 
     * @param filePath The path to the image file
     * @return true if the image was loaded successfully
     * @return false if the image could not be loaded
     */
    bool loadImage(const std::string &filePath);
    /**
     * @brief Save the image to a file
     * 
     * @param filePath The path to the file where the image should be saved
     * @return true if the image was saved successfully
     * @return false if the image could not be saved
     */
    bool saveImage(const std::string &filePath);
    /**
     * @brief Get the pixel at the specified coordinates
     * 
     * @param x The x-coordinate of the pixel
     * @param y The y-coordinate of the pixel
     * @return Pixel The pixel at the specified coordinates
     */
    Pixel getPixel(int x, int y) const;
    /**
     * @brief Set the pixel at the specified coordinates
     * 
     * @param x The x-coordinate of the pixel
     * @param y The y-coordinate of the pixel
     * @param pixel The pixel to set
     */
    void setPixel(int x, int y, Pixel pixel);
    /**
     * @brief Get the width of the image
     * 
     * @return int The width of the image
     */
    int getWidth() const { return width; }
    /**
     * @brief Get the height of the image
     * 
     * @return int The height of the image
     */
    int getHeight() const { return height; }
    /**
     * @brief Get the number of channels in the image
     * 
     * @return int The number of channels in the image
     */
    int getChannel() const { return channels; }
    /**
     * @brief Copy constructor
     * 
     * @param other The image to copy
     */
    Image(const Image &) = delete;
    /**
     * @brief Copy assignment operator
     * 
     * @param other The image to copy
     * @return Image& A reference to the new image
     */
    Image &operator=(const Image &) = delete;
    /**
     * @brief Move constructor
     * 
     * @param other The image to move
     */
    Image(Image &&other) noexcept;
    /**
     * @brief Move assignment operator
     * 
     * @param other The image to move
     * @return Image& A reference to the new image
     */
    Image &operator=(Image &&other) noexcept;
    /**
     * @brief Create a new image with the specified dimensions and default color
     * 
     * @param width The width of the new image
     * @param height The height of the new image
     * @param defaultColor The default color of the new image
     * @return Image The new image
     */
    Image(int width, int height, Pixel defaultColor);
};


#endif

