============================================================
README: Image Processing Homework 1 - Image Augmentation
Author: Sanjana
Date: February 7, 2026
Course: CAI 4842 - Image Processing Fundamentals
============================================================

1. PROJECT DESCRIPTION
----------------------
This project implements an image augmentation tool capable of processing 
grayscale (.pgm) and color (.ppm) images. It uses Region of Interest (ROI) 
selection to apply geometric transformations (rotation, scaling) and 
intensity modifications (brightness, color multiplication) to specific 
sub-sections of an image while maintaining the original image dimensions.

2. COMPILATION AND EXECUTION
----------------------------
To compile the project:
    g++ -o iptool iptool.cpp utility.cpp image.cpp

To run the project:
    ./iptool parameters.txt

3. IMPLEMENTED FUNCTIONS (utility.cpp)
--------------------------------------

[ROI Selection & Basic Logic]
- addGreyROI: Increases or decreases pixel intensity within a specified 
  square ROI. Handles grayscale values to ensure they stay between 0-255.
- binarizeROI: Converts pixels within the ROI to black or white based 
  on a user-defined threshold.
- decreaseBrightnessROI: Lowers the intensity of pixels within the ROI 
  that are above a certain threshold.

[Augmentation & Geometric Functions]
- rotateROI: Rotates the specified ROI by 90, 180, or 270 degrees. 
  Uses backward mapping to ensure every target pixel is filled.
- scaleRotateROI: Scales the ROI by a ratio (expansion) and then 
  rotates the result by a specified angle.
- colorModifyROI: A multi-channel function for .ppm files. It applies 
  multiplicative brightness (More-C), additive brightness (AC), and 
  geometric rotation to the Red, Green, and Blue channels simultaneously.

4. PARAMETER FILE DEFINITIONS & EXAMPLES
----------------------------------------
The parameter file follows this format:
[Input_File] [Output_File] [Num_ROIs] [X] [Y] [Size] [Function] [Param1] [Param2]

Examples:

A. Grayscale Brightness + Rotation (add)
   Input: snowman.pgm 
   Output: snowman_br40_rot90.pgm 
   Parameters: X=300, Y=800, Size=500, Function=add, Value=40, Angle=90
   Example: snowman.pgm snowman_br40_rot90.pgm 1 300 800 500 add 40 90

B. Pure Rotation (rotate)
   Input: snowman.pgm 
   Output: snowman_rot180.pgm 
   Parameters: X=300, Y=800, Size=500, Function=rotate, Angle=180
   Example: snowman.pgm snowman_rot180.pgm 1 300 800 500 rotate 180

C. Scaling + Rotation (scale)
   Input: snowman.pgm 
   Output: snowman_sc2_rot90.pgm 
   Parameters: X=300, Y=800, Size=500, Function=scale, Ratio=2.0, Angle=90
   Example: snowman.pgm snowman_sc2_rot90.pgm 1 300 800 500 scale 2.0 90

D. Color Augmentation (colorModify)
   Input: minecraft.ppm 
   Output: mine_mult90.ppm 
   Parameters: X=500, Y=500, Size=500, Function=colorModify, More-C=1.5, AC=0, Angle=90
   Example: minecraft.ppm mine_mult90.ppm 1 500 500 500 colorModify 1.5 0 90

5. KNOWN ISSUES & TROUBLESHOOTING
---------------------------------
- Segmentation Faults: Ensure ROI coordinates (X + Size) do not exceed 
  the input image width/height.
- File Headers: If saving as .ppm, the code automatically writes a P6 
  header. If .pgm, it writes P5. Ensure your output file extensions 
  match the intended data format.