# Advanced Programming Group Project
Advanced Programming course group project assessment

This project is a group assignment for the Advanced Programming course. It involves implementing various image processing algorithms, such as grayscale conversion, brightness adjustment, histogram manipulation, thresholding, salt and pepper noise removal, edge detection and image blurring. The project also includes unit tests for each algorithm. The code is organized into different directories for source code, unit tests, images, and output files.


## Structure

- **`advanced-programming-group-gradient-descent-UnitTest/`**
  - `.gitignore`
  - `AdvProgGroupAssignment2024.pdf`
  - `GroupProject-ReportTemplate.docx`
  - `GroupProject-Report.pdf`
  - `README.md`
  - `CMakeLists.txt`
  - `LICENCE`
  - **`build/`**
    - `AllTests`
    - `Project`
  - **`Images/`**
    - `dimorphos.png`
    - `gracehopper.png`
    - `stinkbug.png`
    - `tienshan.png`
    - `vh_anatomy.png`
    - `vh_anatomy_sp15.png`
    - `vh_ct.png`
  - **`Output/`**
    - `README.md`
    - **`1-grayscale/`**
      - `gracehopper.png`
      - `tienshan.png`
    - **`2-brightness/`**
      - `gracehopper_minus100.png`
      - `gracehopper_plus100.png`
      - `stinkbug_minus50.png`
      - `stinkbug_plus50.png`
    - **`3-histogram/`**
      - `vh_anatomy_HSL.png`
      - `vh_anatomy_HSV.png`
      - `vh_ct.png`
    - **`4-threshold/`**
      - `stinkbug_80.png`
      - `tienshan_HSL_127.png`
      - `tienshan_HSV_127.png`
      - `vh_ct_80.png`
    - **`5-saltandpepper/`**
      - `gracehopper_10.png`
      - `gracehopper_25.png`
      - `stinkbug_10.png`
      - `stinkbug_40.png`
    - **`6-blur/`**
      - **`box/`**
        - `stinkbug_3x3.png`
        - `stinkbug_5x5.png`
        - `tienshan_3x3.png`
        - `tienshan_5x5.png`
        - `vh_anatomy_sp15_3x3.png`
        - `vh_anatomy_sp15_5x5.png`
      - **`gaussian/`**
        - `stinkbug_3x3.png`
        - `stinkbug_5x5.png`
        - `tienshan_3x3.png`
        - `tienshan_5x5.png`
        - `vh_anatomy_sp15_3x3.png`
        - `vh_anatomy_sp15_5x5.png`
      - **`median/`**
        - `stinkbug_3x3.png`
        - `stinkbug_5x5.png`
        - `tienshan_3x3.png`
        - `tienshan_5x5.png`
        - `vh_anatomy_sp15_3x3.png`
        - `vh_anatomy_sp15_5x5.png`
    - **`7-edgedetection/`**
        - **`prewitt/`**
          - `dimorphos.png`
          - `gracehopper.png`
          - `stinkbug.png`
          - `tieshan.png`
          - `vh_anatomy.png`
          - `vh_ct.png`
        - **`robert/`**
          - `dimorphos.png`
          - `gracehopper.png`
          - `stinkbug.png`
          - `tieshan.png`
          - `vh_anatomy.png`
          - `vh_ct.png`
        - **`scharr/`**
          - `dimorphos.png`
          - `gracehopper.png`
          - `stinkbug.png`
          - `tieshan.png`
          - `vh_anatomy.png`
          - `vh_ct.png`
        - **`sobel/`**
          - `dimorphos.png`
          - `gracehopper.png`
          - `stinkbug.png`
          - `tieshan.png`
          - `vh_anatomy.png`
          - `vh_ct.png`
      - **`8-3D`**
        - **`confuciusornis/`**
          - `aip-gaussian_3x3x3.png`              # average intensity projection, 3x3x3 gaussian filter
          - `aip-gaussian_5x5x5.png`              # average intensity projection, 5x5x5 gaussian filter
          - `aip-median_3x3x3.png`                # average intensity projection, 3x3x3 median filter
          - `aip-median_5x5x5.png`                # average intensity projection, 5x5x5 median filter
          - `aip-nofilter.png`                    # average intensity projection, no filter
          - `mip-gaussian-3x3x3.png`              # maximum intensity projection, 3x3x3 gaussian filter
          - `mip-gaussian-5x5x5.png`              # maximum intensity projection, 5x5x5 gaussian filter
          - `mip-median-3x3x3.png`                # maximum intensity projection, 3x3x3 median filter
          - `mip-median-5x5x5.png`                # maximum intensity projection, 5x5x5 median filter
          - `mip-nofilter.png`                    # maximum intensity projection, no filter
          - `slice_xz_y420.png`                   # slice at y=420
          - `slice_yz_x400.png`                   # slice at x=400
          - `thinslab_10_70_nofilter_aip.png`     # thin slab between index 10-70, average intensity projection
          - `thinslab_10_70_nofilter_mip.png`     # thin slab between index 10-70, maximum intensity projection
        - **`fracture/`**
          - `minip-gaussian_3x3x3.png`            # minimum intensity projection, 3x3x3 gaussian filter
          - `minip-gaussian_5x5x5.png`            # minimum intensity projection, 5x5x5 gaussian filter
          - `minip-median_3x3x3.png`              # minimum intensity projection, 3x3x3 median filter
          - `minip-median_5x5x5.png`              # minimum intensity projection, 5x5x5 median filter
          - `minip-nofilter.png`                  # minimum intensity projection, no filter
          - `mip-gaussian-3x3x3.png`              # maximum intensity projection, 3x3x3 gaussian filter
          - `mip-gaussian-5x5x5.png`              # maximum intensity projection, 5x5x5 gaussian filter
          - `mip-median-3x3x3.png`                # maximum intensity projection, 3x3x3 median filter
          - `mip-median-5x5x5.png`                # maximum intensity projection, 5x5x5 median filter
          - `mip-nofilter.png`                    # maximum intensity projection, no filter
          - `slice_xz_y138.png`                   # slice at y=138
          - `slice_yz_x275.png`                   # slice at x=275
          - `thinslab_276_476_nofilter_aip.png`   # thin slab between index 276-476, average intensity projection
          - `thinslab_276_476_nofilter_mip.png`   # thin slab between index 276-476, maximum intensity projection



  - **`Scans/`**
    - `README.md`
  - **`src/`**
    - `Filter.cpp`
    - `Filter.h`
    - `Image.cpp`
    - `Image.h`
    - `Projection.cpp`
    - `Projection.h`
    - `Volume.cpp`
    - `Volume.h`
    - `main.cpp`
    - `slice.cpp`
    - `slice.h`
    - `stb_image.h`
    - `stb_image_write.h`
  - **`test/`**
    - `BoxTest.cpp`
    - `BoxTest.h`
    - `BrightnessTest.cpp`
    - `BrightnessTest.h`
    - `Gaussian3DTest.h`
    - `GaussianTest.cpp`
    - `GaussianTest.h`
    - `MedianTest.cpp`
    - `MedianTest.h`
    - `test_main.cpp`
    - `testgray.cpp`
    - `testgray.h`
    - `testsalt.cpp`
    - `testsalt.h`





## Getting Started

To get started, please clone the directory in your local machine.

    $ git clone https://github.com/ese-msc-2023/advanced-programming-group-gradient-descent.git


Then, open the directory in your prefered terminal and execute the following command to create a folder for building.

    $ cd advanced-programming-group-gradient-descent

    $ mkdir build

    $ cd build



### Build the project

Now try to build the project

    $ cmake ..

    $ make

Then run the project

    $ ./Project

To test the project

    $ ./AllTests



### Usage

This program is an image processing tool that allows users to apply various filters and transformations to images. Here's a general guide on how to use it:

Once the program is running, you will see a main menu with the following options:

  1. Grayscale: Convert an image to grayscale.
  2. Brightness: Adjust the brightness of an image.
  3. Histogram: Apply histogram equalization to an image.
  4. Threshold: Apply a threshold filter to an image.
  5. Salt and Pepper Noise: Add salt and pepper noise to an image.
  6. Blur: Apply a blur filter (box, Gaussian, or median) to an image.
  7. Edge Detection: Apply an edge detection filter (Prewitt, Robert, Scharr, Sobel) to an image.
  8. 3D Projection: Create a 3D projection from a set of scans.
  9. Slice: Extract a slice from a 3D volume.
  10. Exit: Exit the program.

Navigating Through Menus
- After selecting an option from the main menu by entering the corresponding number, you will be directed to a submenu specific to that option. For example, if you choose "1. Grayscale," you will be asked to select an image for grayscale conversion.
- In submenus, you may be asked to enter additional parameters (e.g., brightness value, kernel size for blurring) or to choose from further options (e.g., type of blur, edge detection method).
- To navigate back to the main menu from any submenu, there is usually an option to go "Back." This option's number varies depending on the submenu but is typically the last option in the list.

Output: Processed images will be saved to a specified output directory (e.g., ../Output/). The program will notify you of the success or failure of the saving process.

Exiting the Program
To exit the program, select "10. Exit" from the main menu. The program will terminate, and you will return to your system's command line interface.


*** HTML version of Doc

open index.html in path doc/html/index.html