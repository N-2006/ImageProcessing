#include "Projection.h"
#include <algorithm>


/**
 * Function to perform Maximum Intensity Projection (MIP) on a given volume along the z-axis.
 * 
 * MIP creates a 2D image where each pixel intensity represents the maximum intensity
 * encountered along the z-axis for the corresponding pixel position in the volume.
 *
 * @param volume The Volume object representing the 3D data.
 * @param zStart Starting index of the z-axis for projection. If less than 0, it's set to 0.
 * @param zEnd Ending index of the z-axis for projection. If -1, it's set to the maximum depth of the volume.
 * @return Image containing the maximum intensity projection along the z-axis.
 */

/*
*  Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

// Lin Tao
//maximum intensity projection

Image Projection::maximumIntensityProjection(const Volume& volume, int zStart, int zEnd) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();

    Image mipImage(width, height, 3); 

    zStart = std::max(0, zStart - 1);
    zEnd = (zEnd == -1) ? depth : std::min(depth, zEnd);

    // Iterate over each pixel in the image
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            unsigned char maxIntensity = 0;
            for (int z = zStart; z < zEnd; ++z) {
                const Image& slice = volume.getSlice(z);
                Pixel p = slice.getPixel(x, y);
                // unsigned char intensity = std::max({p.r, p.g, p.b});
                unsigned char intensity = p.r;
                maxIntensity = std::max(maxIntensity, intensity);
            }
            mipImage.setPixel(x, y, Pixel{maxIntensity, maxIntensity, maxIntensity});
        }
    }
    
    return mipImage;
}


/**
 * Function to perform Minimum Intensity Projection (MinIP) on a given volume along the z-axis.
 * 
 * MinIP creates a 2D image where each pixel intensity represents the minimum intensity
 * encountered along the z-axis for the corresponding pixel position in the volume.
 *
 * @param volume The Volume object representing the 3D data.
 * @param zStart Starting index of the z-axis for projection. If less than 0, it's set to 0.
 * @param zEnd Ending index of the z-axis for projection. If -1, it's set to the maximum depth of the volume.
 * @return Image containing the minimum intensity projection along the z-axis.
 */


// Lin Tao
//minimum intensity projection

Image Projection::minimumIntensityProjection(const Volume& volume, int zStart, int zEnd) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();

    Image minIPImage(width, height, 3); 

    zStart = std::max(0, zStart - 1);
    zEnd = (zEnd == -1) ? depth : std::min(depth, zEnd);
    // Iterate over each pixel in the image
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            unsigned char minIntensity = 255; 
            for (int z = zStart; z < zEnd; ++z) {
                const Image& slice = volume.getSlice(z);
                Pixel p = slice.getPixel(x, y);
                unsigned char intensity = std::min({p.r, p.g, p.b});
                minIntensity = std::min(minIntensity, intensity);
            }
            minIPImage.setPixel(x, y, Pixel{minIntensity, minIntensity, minIntensity});
        }
    }

    return minIPImage;
}


/**
 * Function to perform Average Intensity Projection (AIP) on a given volume along the z-axis.
 * 
 * AIP creates a 2D image where each pixel intensity represents the average intensity
 * encountered along the z-axis for the corresponding pixel position in the volume.
 *
 * @param volume The Volume object representing the 3D data.
 * @param zStart Starting index of the z-axis for projection. If less than 0, it's set to 0.
 * @param zEnd Ending index of the z-axis for projection. If -1, it's set to the maximum depth of the volume.
 * @return Image containing the average intensity projection along the z-axis.
 */


// Lin Tao
//average intensity projection

Image Projection::averageIntensityProjection(const Volume& volume, int zStart, int zEnd) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();

    Image aipImage(width, height, 3); // Allocate space for RGB image

    zStart = std::max(0, zStart - 1);
    zEnd = (zEnd == -1) ? depth : std::min(depth, zEnd);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            unsigned long long sumIntensity = 0; // Use a large enough type to avoid overflow
            for (int z = zStart; z < zEnd; ++z) {
                const Image& slice = volume.getSlice(z);
                Pixel p = slice.getPixel(x, y);
                sumIntensity += static_cast<unsigned long long>(std::max({p.r, p.g, p.b}));
            }
            unsigned char avgIntensity = static_cast<unsigned char>(sumIntensity / (zEnd - zStart));
            aipImage.setPixel(x, y, Pixel{avgIntensity, avgIntensity, avgIntensity});
        }
    }

    return aipImage;
}


/**
 * Function to perform Median Intensity Projection on a given volume along the z-axis.
 * 
 * Median Intensity Projection creates a 2D image where each pixel intensity represents the median intensity
 * encountered along the z-axis for the corresponding pixel position in the volume.
 *
 * @param volume The Volume object representing the 3D data.
 * @param zStart Starting index of the z-axis for projection. If less than 0, it's set to 0.
 * @param zEnd Ending index of the z-axis for projection. If -1, it's set to the maximum depth of the volume.
 * @return Image containing the median intensity projection along the z-axis.
 */

// Lin Tao
//median intensity projection

Image Projection::medianIntensityProjection(const Volume& volume, int zStart, int zEnd) {
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();

    Image mipImage(width, height, 3); // Allocate space for RGB image

    zStart = std::max(0, zStart - 1);
    zEnd = (zEnd == -1) ? depth : std::min(depth, zEnd);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            std::vector<unsigned char> intensities;
            for (int z = zStart; z < zEnd; ++z) {
                const Image& slice = volume.getSlice(z);
                Pixel p = slice.getPixel(x, y);
                // Assuming the image is grayscale and R=G=B for simplicity
                intensities.push_back(p.r); // You can choose r, g, or b since it's grayscale
            }
            std::nth_element(intensities.begin(), intensities.begin() + intensities.size() / 2, intensities.end());
            unsigned char medianIntensity = intensities[intensities.size() / 2];
            if (intensities.size() % 2 == 0) {
                auto max_it = std::max_element(intensities.begin(), intensities.begin() + intensities.size() / 2);
                medianIntensity = (*max_it + medianIntensity) / 2;
            }
            mipImage.setPixel(x, y, Pixel{medianIntensity, medianIntensity, medianIntensity});
        }
    }

    return mipImage;
}