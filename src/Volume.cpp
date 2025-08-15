#include "Volume.h"
#include <filesystem>
#include <iostream>
#include <algorithm>

/*
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

namespace fs = std::filesystem;
// Leng Peiyi
Volume::Volume() : depth(0), width(0), height(0), slicesData(new std::vector<unsigned char *>) {}

// Leng Peiyi
Volume::~Volume()
{
    // Delete each dynamically allocated image slice
    for (auto *slice : *slicesData)
    {
        delete[] slice; // Assuming each slice was allocated with new[]
    }
    // Delete the vector itself
    delete slicesData;
}


/**
 * Function to merge two subarrays into a single sorted array.
 *
 * @param arr Reference to the vector containing strings to be merged.
 * @param left Starting index of the left subarray.
 * @param mid Index marking the end of the first subarray and start of the second subarray.
 * @param right Ending index of the right subarray.
 */

// Lin Tao
// Merge sort implementation
void merge(std::vector<std::string> &arr, int const left, int const mid, int const right)
{

    auto const subArrayOne = mid - left + 1;
    auto const subArrayTwo = right - mid;

    std::vector<std::string> leftArray(arr.begin() + left, arr.begin() + mid + 1);
    std::vector<std::string> rightArray(arr.begin() + mid + 1, arr.begin() + right + 1);

    auto indexOfSubArrayOne = 0;
    auto indexOfSubArrayTwo = 0;
    int indexOfMergedArray = left;

    while (indexOfSubArrayOne < subArrayOne && indexOfSubArrayTwo < subArrayTwo)
    {
        if (leftArray[indexOfSubArrayOne] <= rightArray[indexOfSubArrayTwo])
        {
            arr[indexOfMergedArray] = leftArray[indexOfSubArrayOne];
            indexOfSubArrayOne++;
        }
        else
        {
            arr[indexOfMergedArray] = rightArray[indexOfSubArrayTwo];
            indexOfSubArrayTwo++;
        }
        indexOfMergedArray++;
    }

    while (indexOfSubArrayOne < subArrayOne)
    {
        arr[indexOfMergedArray] = leftArray[indexOfSubArrayOne];
        indexOfSubArrayOne++;
        indexOfMergedArray++;
    }

    while (indexOfSubArrayTwo < subArrayTwo)
    {
        arr[indexOfMergedArray] = rightArray[indexOfSubArrayTwo];
        indexOfSubArrayTwo++;
        indexOfMergedArray++;
    }
}


/**
 * Function to perform merge sort on a vector of strings within a specified range.
 *
 * @param arr Reference to the vector of strings to be sorted.
 * @param begin Starting index of the range to be sorted.
 * @param end Ending index of the range to be sorted.
 */

// Lin Tao
// Recursive function to sort an array of strings
void mergeSort(std::vector<std::string> &arr, int const begin, int const end)
{
    if (begin >= end)
        return;


    auto mid = begin + (end - begin) / 2;
    mergeSort(arr, begin, mid);
    mergeSort(arr, mid + 1, end);
    merge(arr, begin, mid, end);
}



// bool Volume::loadVolume(const std::string& directoryPath) {
//     std::vector<std::string> fileNames;
//     for (const auto& entry : fs::directory_iterator(directoryPath)) {
//         if (entry.is_regular_file()) {
//             fileNames.push_back(entry.path().string());
//         }
//     }

//     mergeSort(fileNames, 0, fileNames.size() - 1);

//     for (const auto& fileName : fileNames) {
//         Image slice;
//         if (slice.loadImage(fileName)) {
//             if (width == 0 && height == 0) {
//                 width = slice.getWidth();
//                 height = slice.getHeight();
//             }
//             slices.push_back(std::move(slice)); 
//         } else {
//             std::cerr << "Unable to load slices: " << fileName << std::endl;
//             return false;
//         }
//     }
//     depth = static_cast<int>(slices.size());
//     if (depth == 0) {
//         std::cerr << "Slices were not found in the catalog." << std::endl;
//         return false;
//     }
//     return true;
// }

/**
 * Function to load a volume by reading image slices from a directory and storing them in memory.
 * 
 * The function loads all regular files from the specified directory, sorts them alphabetically,
 * and then loads each image slice. It populates the volume's width, height, channel, and depth
 * based on the dimensions of the loaded slices.
 *
 * @param directoryPath The path to the directory containing the image slices.
 * @return True if the volume loading is successful, false otherwise.
 */
// Leng Peiyi
bool Volume::loadVolume(const std::string &directoryPath)
{

    std::vector<std::string> fileNames;
    for (const auto &entry : fs::directory_iterator(directoryPath))
    {
        if (entry.is_regular_file())
        {
            fileNames.push_back(entry.path().string());
        }
    }

    mergeSort(fileNames, 0, fileNames.size() - 1);

    for (const auto &fileName : fileNames)
    {
        Image slice;
        // std::cout << "loading ... " << fileName << std::endl;
        if (slice.loadImage(fileName))
        {
            if (width == 0 && height == 0)
            {
                width = slice.getWidth();
                height = slice.getHeight();
                channel = slice.getChannel();
            }

            slicesData->push_back(std::move(slice.data));
            // if (slice.data == nullptr) {
            //     std::cerr << "Data for image " << fileName << " is null after loading." << std::endl;
            //     return false; // Or handle the error as appropriate for your application
            // }
            slices.push_back(std::move(slice));
        }
        else
        {
            std::cerr << "Unable to load slices: " << fileName << std::endl;
            return false;
        }
    }
    depth = static_cast<int>(slices.size());
    if (depth == 0)
    {
        std::cerr << "Slices were not found in the catalog." << std::endl;
        return false;
    }
    return true;
}


/**
 * Function to retrieve a reference to the image slice at the specified index within the volume.
 *
 * @param index The index of the slice to retrieve.
 * @return A constant reference to the image slice at the specified index.
 * @throws std::out_of_range if the index is out of bounds.
 */


/**
 * Function to save the volume by writing its image slices to PNG files in a specified directory.
 * 
 * Each slice's data is stored in a separate PNG file with a filename following the pattern
 * "blurred_i.png", where 'i' represents the index of the slice.
 *
 * @param directoryPath The path to the directory where the PNG files will be saved.
 * @return True if the volume saving is successful, false otherwise.
 */

// Lin Tao
const Image &Volume::getSlice(int index) const
{
    return slices.at(index);
}

// Leng Peiyi
// save the volume to the directory
bool Volume::saveVolume(const std::string &directoryPath)
{

    int i = 0;
    std::cout << "slice data length when storing " << slicesData->size() << std::endl;
    for (const auto &sliceData : *slicesData)
    {
        std::string outputFilename = directoryPath + "blurred_" + std::to_string(i) + ".png"; // not compatible to windows
        int success = stbi_write_png(outputFilename.c_str(), width, height, channel, sliceData, width * channel);
        if (!success)
        {
            std::cerr << "Failed to save: " << outputFilename << std::endl;
            return false;
        }
        i++;
    }
    return true;
}


/**
 * Function to update the slices of the volume with new data.
 * 
 * Clears existing slice data and transfers ownership of new slice data to the volume.
 *
 * @param newSlices A vector containing pointers to the new slice data.
 */


// Lin Tao
// update the slices
void Volume::updateSlices(std::vector<unsigned char *> &newSlices)
{

    // Clear existing data or properly manage memory as needed
    for (auto *slice : *slicesData)
    {
        delete[] slice; // Assuming dynamic allocation
    }
    slicesData->clear();

    // Transfer ownership
    for (auto *newSlice : newSlices)
    {
        slicesData->push_back(newSlice);
    }
}