// main.cpp
#include <iostream>
#include <string>
#include <vector>
#include "Image.h"
#include "Filter.h"
#include "Volume.h"
#include "slice.h"
#include "Projection.h"

/*
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

// Lin Tao
//apply grayscale filter to an image
int applyGrayscale(const std::string &inputPath, const std::string &outputPath)
{
    std::cout << "Applying Grayscale to " << inputPath << "...\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }
    // change the image to grayscale
    Filter::Grayscale(image);
    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save image." << std::endl;
        return 2;
    }
    std::cout << "Grayscale applied and saved to " << outputPath << ".\n";

    return 0;
}

// Lin Tao
//apply brightness filter to an image
int adjustBrightness(const std::string &inputPath, const std::string &outputPath, int brightness)
{
    std::cout << "Adjusting Brightness of " << inputPath << " by " << brightness << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }
    // change the image brightness
    Filter::AdjustBrightness(image, brightness);
    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save image." << std::endl;
        return 2;
    }
    std::cout << "Brightness adjusted and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
//apply histogram equalization filter to an image
int adjustHistogram(const std::string &inputPath, const std::string &outputPath, const std::string &method)
{
    std::cout << "Applying Histogram Equalization (" << method << ") on " << inputPath << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }
    if (method == "HSL")
    {
        // change the image to HSL and apply histogram equalization
        Filter::histogramEqualizationHSL(image);
    }
    else if (method == "HSV")
    {
        // change the image to HSV and apply histogram equalization
        Filter::histogramEqualizationHSV(image);
    }
    else if (method == "Grayscale")
    {
        // change the image to grayscale and apply histogram equalization
        Filter::histogramEqualizationGrayscale(image);
    }
    else
    {
        std::cerr << "Unknown histogram equalization method." << std::endl;
        return 3;
    }

    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save image." << std::endl;
        return 2;
    }
    std::cout << "Histogram Equalization applied and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
//apply threshold filter to an image
int applyThreshold(const std::string &inputPath, const std::string &outputPath, const std::string &method, int thresholdValue)
{
    std::cout << "Applying Threshold (" << method << ", Value: " << thresholdValue << ") on " << inputPath << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }

    if (method == "HSL")
    {
        // change the image to HSL and apply threshold
        Filter::applyThresholdHSL(image, static_cast<unsigned char>(thresholdValue));
    }
    else if (method == "HSV")
    {
        // change the image to HSV and apply threshold
        Filter::applyThresholdHSV(image, static_cast<unsigned char>(thresholdValue));
    }
    else if (method == "Grayscale")
    {
        // change the image to grayscale and apply threshold
        Filter::applyThresholdGrayscale(image, static_cast<unsigned char>(thresholdValue));
    }
    else
    {
        std::cerr << "Unknown threshold method." << std::endl;
        return 3;
    }

    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save image." << std::endl;
        return 2;
    }
    std::cout << "Threshold applied and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
int applySaltAndPepper(const std::string &inputPath, const std::string &outputPath, int noisePercentage)
{
    std::cout << "Adding " << noisePercentage << "Salt and Pepper Noise to " << inputPath << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }

    //Filter::SaltandPepper(image, noisePercentage);
    Filter::SaltandPepper(image, noisePercentage);

    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save image with Salt and Pepper Noise." << std::endl;
        return 2;
    }
    std::cout << "Salt and Pepper Noise added and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
//apply blur filter to an image
int applytheBlur(const std::string &inputPath, const std::string &outputPath, const std::string &filterType, int kernelSize)
{
    std::cout << "Applying " << filterType << " Blur (Kernel Size: " << kernelSize << "x" << kernelSize << ") on " << inputPath << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }

    if (filterType == "box")
    {
        // apply box blur
        Filter::applyBlur(image, "box", kernelSize);
    }
    else if (filterType == "gaussian")
    {
        // apply gaussian blur
        Filter::applyBlur(image, "gaussian", kernelSize);
    }
    else if (filterType == "median")
    {
        // apply median blur
        Filter::applyBlur(image, "median", kernelSize);
    }
    else
    {
        std::cerr << "Unknown blur method." << std::endl;
        return 3;
    }

    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save blurred image." << std::endl;
        return 2;
    }
    std::cout << filterType << " Blur applied and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
int applyEdgeDetection(const std::string &inputPath, const std::string &outputPath, const std::string &method)
{
    std::cout << "Applying " << method << " Edge Detection on " << inputPath << "\n";
    Image image;
    if (!image.loadImage(inputPath))
    {
        std::cerr << "Failed to load image." << std::endl;
        return 1;
    }

    // Your Filter class should have a method to apply edge detection
    // The method could be static or might require an instance of Filter
    if (method == "Prewitt")
    {
        // apply Prewitt edge detection
        Filter::applyEdgeDetection(image, "Prewitt", PaddingMethod::REPLICATE);
    }
    else if (method == "Robert")
    {
        // apply Robert edge detection
        Filter::applyEdgeDetection(image, "Robert", PaddingMethod::REPLICATE);
    }
    else if (method == "Scharr")
    {
        // apply Scharr edge detection
        Filter::applyEdgeDetection(image, "Scharr", PaddingMethod::REPLICATE);
    }
    else if (method == "Sobel")
    {
        // apply Sobel edge detection
        Filter::applyEdgeDetection(image, "Sobel", PaddingMethod::REPLICATE);
    }
    else
    {
        std::cerr << "Unknown edge detection method." << std::endl;
        return 3;
    }

    if (!image.saveImage(outputPath))
    {
        std::cerr << "Failed to save edge detected image." << std::endl;
        return 2;
    }
    std::cout << method << " Edge Detection applied and saved to " << outputPath << ".\n";
    return 0;
}

// Lin Tao
// Display the main menu
void showMainMenu()
{
    std::cout << "Image Processing Tool\n";
    std::cout << "1. Grayscale\n";
    std::cout << "2. Brightness\n";
    std::cout << "3. Histogram\n";
    std::cout << "4. Threshold\n";
    std::cout << "5. Salt and Pepper Noise\n";
    std::cout << "6. Blur\n";
    std::cout << "7. Edge Detection\n";
    std::cout << "8. 3D Projection\n";
    std::cout << "9. Slice\n";
    std::cout << "10. Exit\n";
    std::cout << "Select an option: ";
}

// Lin Tao
// Display the Grayscale menu
void grayscaleMenu()
{
    std::cout << "Select an image for Grayscale conversion:\n";
    std::cout << "1. gracehopper.png\n";
    std::cout << "2. tienshan.png\n";
    std::cout << "3. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        applyGrayscale("../Images/gracehopper.png", "../Output/1-grayscale/gracehopper.png");
        break;
    case 2:
        applyGrayscale("../Images/tienshan.png", "../Output/1-grayscale/tienshan.png");
        break;
    case 3:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

// Lin Tao
// Display the Brightness menu
void brightnessMenu()
{
    std::cout << "Select an image for Brightness Adjustment:\n";
    std::cout << "1. gracehopper.png\n";
    std::cout << "2. stinkbug.png\n";
    std::cout << "3. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    int brightness;
    switch (choice)
    {
    case 1:
        std::cout << "Enter brightness value (-255 to 255) for gracehopper.png: ";
        std::cin >> brightness;
        if (brightness > 0)
        {
            std::string outputpath = "../Output/2-brightness/gracehopper_plus" + std::to_string(brightness) + ".png";
            adjustBrightness("../Images/gracehopper.png", outputpath, brightness);
        }
        else
        {
            std::string outputpath = "../Output/2-brightness/gracehopper_minus" + std::to_string(std::abs(brightness)) + ".png";
            adjustBrightness("../Images/gracehopper.png", outputpath, brightness);
        }
        break;
    case 2:
        std::cout << "Enter brightness value (-255 to 255) for stinkbug.png: ";
        std::cin >> brightness;
        if (brightness > 0)
        {
            std::string outputpath = "../Output/2-brightness/stinkbug_plus" + std::to_string(brightness) + ".png";
            adjustBrightness("../Images/stinkbug.png", outputpath, brightness);
        }
        else
        {
            std::string outputpath = "../Output/2-brightness/stinkbug_minus" + std::to_string(std::abs(brightness)) + ".png";
            adjustBrightness("../Images/stinkbug.png", outputpath, brightness);
        }
        break;
    case 3:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

// Lin Tao
// Display the Histogram menu
void histogramMenu()
{
    std::cout << "Select histogram equalization type:\n";
    std::cout << "1. Equalise histogram of L channel (HSL)\n";
    std::cout << "2. Equalise histogram of V channel (HSV)\n";
    std::cout << "3. Equalise histogram of grayscale image\n";
    std::cout << "4. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        adjustHistogram("../Images/vh_anatomy.png", "../Output/3-histogram/vh_anatomy_HSL.png", "HSL");
        break;
    case 2:
        adjustHistogram("../Images/vh_anatomy.png", "../Output/3-histogram/vh_anatomy_HSV.png", "HSV");
        break;
    case 3:
        adjustHistogram("../Images/vh_ct.png", "../Output/3-histogram/vh_ct.png", "Grayscale");
        break;
    case 4:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

// Lin Tao
// Display the Threshold menu
void thresholdMenu()
{
    std::cout << "Select threshold type:\n";
    std::cout << "1. Threshold Grayscale Image\n";
    std::cout << "2. Threshold L channel (HSL)\n";
    std::cout << "3. Threshold V channel (HSV)\n";
    std::cout << "4. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        applyThreshold("../Images/stinkbug.png", "../Output/4-threshold/stinkbug_80.png", "Grayscale", 80);
        applyThreshold("../Images/vh_ct.png", "../Output/4-threshold/vh_ct_80.png", "Grayscale", 80);
        break;
    case 2:
        applyThreshold("../Images/tienshan.png", "../Output/4-threshold/tienshan_HSL_127.png", "HSL", 127);
        break;
    case 3:
        applyThreshold("../Images/tienshan.png", "../Output/4-threshold/tienshan_HSV_127.png", "HSV", 127);
        break;
    case 4:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

// Lin Tao
// Display the Salt and Pepper Noise menu
void saltAndPepperMenu()
{
    std::cout << "Select an image to add Salt and Pepper Noise:\n";
    std::cout << "1. Grace Hopper (10% noise)\n";
    std::cout << "2. Grace Hopper (25% noise)\n";
    std::cout << "3. Stinkbug (10% noise)\n";
    std::cout << "4. Stinkbug (40% noise)\n";
    std::cout << "5. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        applySaltAndPepper("../Images/gracehopper.png", "../Output/5-saltandpepper/gracehopper_10.png", 10);
        break;
    case 2:
        applySaltAndPepper("../Images/gracehopper.png", "../Output/5-saltandpepper/gracehopper_25.png", 25);
        break;
    case 3:
        applySaltAndPepper("../Images/stinkbug.png", "../Output/5-saltandpepper/stinkbug_10.png", 10);
        break;
    case 4:
        applySaltAndPepper("../Images/stinkbug.png", "../Output/5-saltandpepper/stinkbug_40.png", 40);
        break;
    case 5:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

// Lin Tao
// Display the Blur menu
void blurMenu()
{
    std::cout << "Select an image and blur type:\n";
    std::cout << "1. Box Blur\n";
    std::cout << "2. Gaussian Blur\n";
    std::cout << "3. Median Blur\n";
    std::cout << "4. Back\n";
    std::cout << "Select an option: ";

    int choice, kernelSize;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
    case 2:
    case 3:
        std::cout << "Enter kernel size (3 for 3x3, 5 for 5x5): ";
        std::cin >> kernelSize;
        break;
    case 4:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
        return;
    }

    std::cout << "Select an image:\n";
    std::cout << "1. Stinkbug\n";
    std::cout << "2. Tienshan\n";
    std::cout << "3. VH Anatomy SP15\n";
    std::cout << "Select an image: ";

    int imageChoice;
    std::cin >> imageChoice;
    std::string imagePath, outputPath;
    switch (imageChoice)
    {
    case 1:
        imagePath = "../Images/stinkbug.png";
        break;
    case 2:
        imagePath = "../Images/tienshan.png";
        break;
    case 3:
        imagePath = "../Images/vh_anatomy_sp15.png";
        break;
    default:
        std::cout << "Invalid image selection. Please try again.\n";
        return;
    }

    std::string filterType = (choice == 1) ? "box" : (choice == 2) ? "gaussian"
                                                                   : "median";

    size_t lastSlashIndex = imagePath.find_last_of('/');
    std::string filename = imagePath.substr(lastSlashIndex + 1);

    size_t dotIndex = filename.find(".png");
    if (dotIndex != std::string::npos)
    {

        filename = filename.substr(0, dotIndex) + "_" + std::to_string(kernelSize) + "x" + std::to_string(kernelSize) + ".png";
    }
    else
    {

        std::cerr << "Error: Invalid image file extension." << std::endl;
        return;
    }

    outputPath = "../Output/6-blur/" + filterType + "/" + filename;

    applytheBlur(imagePath, outputPath, filterType, kernelSize);
}

// Lin Tao
// Display the Edge Detection menu
void edgeDetectionMenu()
{
    std::cout << "Select an edge detection method:\n";
    std::cout << "1. Prewitt\n";
    std::cout << "2. Robert\n";
    std::cout << "3. Scharr\n";
    std::cout << "4. Sobel\n";
    std::cout << "5. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    std::string method;
    switch (choice)
    {
    case 1:
        method = "Prewitt";
        break;
    case 2:
        method = "Robert";
        break;
    case 3:
        method = "Scharr";
        break;
    case 4:
        method = "Sobel";
        break;
    case 5:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
        return;
    }

    // Assuming images are stored in a predefined directory
    std::vector<std::string> images = {"dimorphos.png", "gracehopper.png", "stinkbug.png", "tienshan.png", "vh_anatomy.png", "vh_ct.png"};

    for (const auto &imageName : images)
    {
        std::string inputPath = "../Images/" + imageName;
        std::string outputPath = "../Output/7-edgedetection/" + method + "/" + imageName;
        applyEdgeDetection(inputPath, outputPath, method);
    }
}

// Lin Tao
// Display the 3D Projection menu
void theprojectionMenu() {
    std::cout << "Select the scans for 3D Projection:\n";
    std::cout << "1. confuciusornis\n";
    std::cout << "2. fracture\n";
    std::cout << "3. Back\n";
    std::cout << "Select an option: ";

    int choice;
    std::cin >> choice;

    std::string inputPath, outputPath;

    switch (choice) {
    case 1:
        inputPath = "../Scans/confuciusornis/";
        outputPath = "../Output/8-3D/confuciusornis/";
        break;
    case 2:
        inputPath = "../Scans/fracture/";
        outputPath = "../Output/8-3D/fracture/";
        break;
    case 3:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
        return;
    }

    std::cout << "Applying 3D Projection on " << inputPath << "\n";
    std::cout << "1. maximum intensity projection, no filter\n";
    std::cout << "2. thin slab between index 10-70, average intensity projection\n";
    std::cout << "3. thin slab between index 10-70, maximum intensity projection\n";
    std::cout << "4. Back\n";
    std::cout << "Select an option: ";
    std::cin >> choice;

    // Directly initialize Image object during declaration to avoid move assignment.
    Volume volume;
    if (!volume.loadVolume(inputPath)) {
        std::cerr << "Failed to load volume." << std::endl;
        return;
    }

    std::string outputFile;
    bool saveSuccess = false;

    // Direct initialization in switch cases
    switch (choice) {
    case 1:
        outputFile = outputPath + "mip-nofilter.png";
        saveSuccess = Projection::maximumIntensityProjection(volume, 1, -1).saveImage(outputFile);
        break;
    case 2:
        outputFile = outputPath + "thinslab_10_70_nofilter_aip.png";
        saveSuccess = Projection::averageIntensityProjection(volume, 10, 70).saveImage(outputFile);
        break;
    case 3:
        outputFile = outputPath + "thinslab_10_70_nofilter_mip.png";
        saveSuccess = Projection::maximumIntensityProjection(volume, 10, 70).saveImage(outputFile);
        break;
    case 4:
        return;
    default:
        std::cout << "Invalid choice. Please try again.\n";
        return;
    }

    if (!saveSuccess) {
        std::cerr << "Failed to save image." << std::endl;
    } else {
        std::cout << "Projection saved to " << outputFile << ".\n";
    }
}

// Lin Tao
// Save the slice image to the output directory
void saveSlice( Image& slice, const std::string& outputFile) {
    if (!slice.saveImage(outputFile)) {
        std::cerr << "Failed to save slice image." << std::endl;
    } else {
        std::cout << "Slice saved to " << outputFile << ".\n";
    }
}

// Lin Tao
// Display the Slice menu
void sliceMenu() {
    std::cout << "Select the volume for slicing:\n";
    std::cout << "1. confuciusornis\n";
    std::cout << "2. fracture\n";
    std::cout << "3. Back\n";
    std::cout << "Select an option: ";

    int volumeChoice;
    std::cin >> volumeChoice;

    std::string inputPath, outputPath;
    
    switch (volumeChoice) {
    case 1:
        inputPath = "../Scans/confuciusornis/";
        outputPath = "../Output/8-3D/confuciusornis/";
        break;
    case 2:
        inputPath = "../Scans/fracture/";
        outputPath = "../Output/8-3D/fracture/";
        break;
    case 3:
        return; 
    default:
        std::cout << "Invalid choice. Please try again.\n";
        return;
    }

    Volume volume;
    if (!volume.loadVolume(inputPath)) {
        std::cerr << "Failed to load volume." << std::endl;
        return;
    }

    std::cout << "Select the slice type:\n";
    std::cout << "1. Slice XZ\n";
    std::cout << "2. Slice YZ\n";
    std::cout << "3. Back\n";
    std::cout << "Select an option: ";
    int sliceChoice, coordinate;
    std::cin >> sliceChoice;
    std::string sliceType; 
    switch (sliceChoice) {
    case 1:
        std::cout << "Enter Y coordinate for XZ slice: ";
        std::cin >> coordinate;
        
        {
            Image slice = Slice::sliceXZ(volume, coordinate); 
            sliceType = "slice_xz_y" + std::to_string(coordinate) + ".png";
            saveSlice(slice, outputPath + sliceType); 
        }
        break;
    case 2:
        std::cout << "Enter X coordinate for YZ slice: ";
        std::cin >> coordinate;
        
        {
            Image slice = Slice::sliceYZ(volume, coordinate); 
            sliceType = "slice_yz_x" + std::to_string(coordinate) + ".png";
            saveSlice(slice, outputPath + sliceType); 
        }
        break;
    case 3:
        return; 
    default:
        std::cout << "Invalid choice. Please try again.\n";
    }
}

int main()
{
    int choice;

    while (true)
    {
        // Display the main menu
        showMainMenu();
        std::cin >> choice;

        // Process the user's choice
        switch (choice)
        {
        case 1:
            grayscaleMenu();
            break;
        case 2:
            brightnessMenu();
            break;
        case 3:
            histogramMenu();
            break;
        case 4:
            thresholdMenu();
            break;
        case 5:
            saltAndPepperMenu();
            break;
        case 6:
            blurMenu();
            break;
        case 7:
            edgeDetectionMenu();
            break;
        case 8:
            theprojectionMenu();
            break;
        case 9:
            sliceMenu();
            break;
        case 10:
            std::cout << "Exiting...\n";
            return 0;
        default:
            std::cout << "Invalid choice. Please try again.\n";
        }
    }
}