#ifndef VOLUME_H
#define VOLUME_H

#include <string>
#include <vector>
#include "Image.h"

/**
 * @brief   Class for volume.
 * @details This class provides methods for loading and saving a volume.
 * 
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
 */
class Volume {
private:

    std::vector<Image> slices;
    int depth;
    int width, height, channel; 

public:
/**
 * @brief Construct a new Volume object
 */
    Volume();
    /**
     * @brief Destroy the Volume object
     */
    ~Volume();

    std::vector<unsigned char*> *slicesData;

    /**
     * @brief Load volume.
     * @details This method loads a volume from a directory.
     * @param directoryPath The directory path of the volume.
     * @return bool True if the volume is successfully loaded, false otherwise.
     */
    bool loadVolume(const std::string& directoryPath); 

    /**
     * @brief Save volume.
     * @details This method saves the volume to a directory.
     * @param directoryPath The directory path to save the volume.
     * @return bool True if the volume is successfully saved, false otherwise.
     */
    bool saveVolume(const std::string& directoryPath);

    /**
     * @brief update slices
     * @details This method updates the slices of the volume.
     * @param newSlices 
     */
    void updateSlices(std::vector<unsigned char*>& newSlices);

    /**
     * @brief Get slice.
     * @details This method returns the slice of the volume at the specified index.
     * @param index The index of the slice.
     * @return Image The slice of the volume.
     */
    const Image& getSlice(int index) const;

    /**
     * @brief Get depth.
     * @details This method returns the depth of the volume.
     * @return int The depth of the volume.
     */
    int getDepth() const { return depth; }

    /**
     * @brief Get width.
     * @details This method returns the width of the volume.
     * @return int The width of the volume.
     */
    int getWidth() const { return width; }

    /**
     * @brief Get height.
     * @details This method returns the height of the volume.
     * @return int The height of the volume.
     */
    int getHeight() const { return height; }

    /**
     * @brief Get channel.
     * @details This method returns the channel of the volume.
     * @return int The channel of the volume.
     */
    int getChannel() const { return channel; }
};
#endif
