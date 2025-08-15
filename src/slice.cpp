#include "slice.h"
#include "Volume.h"
#include <iostream>
#include "slice.h"


/**
 * Function to create an orthographic projection by combining slices of a volume along the z-axis.
 * 
 * The projection represents the maximum intensity encountered at each pixel position across
 * the specified range of z-values.
 *
 * @param volume The Volume object containing the 3D data.
 * @param minZ Minimum index of the z-axis slice to include in the projection (1-indexed).
 * @param maxZ Maximum index of the z-axis slice to include in the projection (1-indexed).
 * @return Image representing the orthographic projection with maximum intensity across the specified z-range.
 * @throws std::invalid_argument if the provided Z range is invalid (e.g., out of bounds or minZ > maxZ).
 */

/* Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
 */

// Tang Zicheng M
// Assume Image has a constructor Image(int width, int height, Pixel defaultColor)

Image Slice::createOrthographicProjection(const Volume& volume, int minZ, int maxZ) {
    if (minZ < 1 || maxZ > volume.getDepth() || minZ > maxZ) {
        throw std::invalid_argument("Invalid Z range for orthographic projection.");
    }
    // Assume Image has a constructor Image(int width, int height, Pixel defaultColor)
    Image projection(volume.getWidth(), volume.getHeight(), Pixel{0, 0, 0});
    for (int z = minZ - 1; z < maxZ; ++z) {
        const Image& slice = volume.getSlice(z);
        for (int y = 0; y < slice.getHeight(); ++y) {
            for (int x = 0; x < slice.getWidth(); ++x) {
                Pixel currentPixel = slice.getPixel(x, y);
                Pixel existingPixel = projection.getPixel(x, y);
                // Assume Pixel has a constructor Pixel(unsigned char r, unsigned char g, unsigned char b)
                Pixel maxPixel = {
                    std::max(currentPixel.r, existingPixel.r),
                    std::max(currentPixel.g, existingPixel.g),
                    std::max(currentPixel.b, existingPixel.b)
                };
                projection.setPixel(x, y, maxPixel);
            }
        }
    }
    return projection;
}


/**
 * Function to extract an XZ slice from a given volume at a specified Y coordinate.
 * 
 * The slice represents a 2D image of the volume along the XZ plane at the given Y coordinate.
 *
 * @param volume The Volume object containing the 3D data.
 * @param y The Y coordinate of the XZ slice to extract (1-indexed).
 * @return Image representing the XZ slice of the volume at the specified Y coordinate.
 * @throws std::invalid_argument if the provided Y coordinate is invalid (e.g., out of bounds).
 */

// Tang Zicheng M
// implementation of the sliceXZ function

Image Slice::sliceXZ(const Volume& volume, int y) {
    if (y < 1 || y > volume.getHeight()) {
        throw std::invalid_argument("Invalid Y coordinate for XZ slice.");
    }
    Image slice(volume.getWidth(), volume.getDepth(), Pixel{0, 0, 0});
    for (int z = 0; z < volume.getDepth(); ++z) {
        const Image& currentSlice = volume.getSlice(z);
        for (int x = 0; x < currentSlice.getWidth(); ++x) {
            Pixel pixel = currentSlice.getPixel(x, y - 1);
            slice.setPixel(x, z, pixel);
        }
    }
    return slice;
}


/**
 * Function to extract a YZ slice from a given volume at a specified X coordinate.
 * 
 * The slice represents a 2D image of the volume along the YZ plane at the given X coordinate.
 *
 * @param volume The Volume object containing the 3D data.
 * @param x The X coordinate of the YZ slice to extract (1-indexed).
 * @return Image representing the YZ slice of the volume at the specified X coordinate.
 * @throws std::invalid_argument if the provided X coordinate is invalid (e.g., out of bounds).
 */

// Tang Zicheng M
// implementation of the sliceYZ function

Image Slice::sliceYZ(const Volume& volume, int x) {
    if (x < 1 || x > volume.getWidth()) {
        throw std::invalid_argument("Invalid X coordinate for YZ slice.");
    }

    Image slice(volume.getHeight(), volume.getDepth(), Pixel{0, 0, 0});
    for (int z = 0; z < volume.getDepth(); ++z) {
        const Image& currentSlice = volume.getSlice(z);
        for (int y = 0; y < currentSlice.getHeight(); ++y) {
            Pixel pixel = currentSlice.getPixel(x - 1, y);
            slice.setPixel(y, z, pixel);
        }
    }
    return slice;
}

