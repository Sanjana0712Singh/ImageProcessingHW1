#include "utility.h"

#define MAXRGB 255
#define MINRGB 0
#define PI 3.14159265358979323846

std::string utility::intToString(int number)
{
   std::stringstream ss;//create a stringstream
   ss << number;//add number to the stream
   return ss.str();//return a string with the contents of the stream
}

int utility::checkValue(int value)
{
	if (value > MAXRGB)
		return MAXRGB;
	if (value < MINRGB)
		return MINRGB;
	return value;
}

/*-----------------------------------------------------------------------**/
void utility::addGrey(image &src, image &tgt, int value)
{
	tgt.resize(src.getNumberOfRows(), src.getNumberOfColumns());
	for (int i=0; i<src.getNumberOfRows(); i++)
		for (int j=0; j<src.getNumberOfColumns(); j++)
		{
			tgt.setPixel(i,j,checkValue(src.getPixel(i,j)+value)); 
		}
}

/*-----------------------------------------------------------------------**/
void utility::binarize(image &src, image &tgt, int threshold)
{
	tgt.resize(src.getNumberOfRows(), src.getNumberOfColumns());
	for (int i=0; i<src.getNumberOfRows(); i++)
	{
		for (int j=0; j<src.getNumberOfColumns(); j++)
		{
			if (src.getPixel(i,j) < threshold)
				tgt.setPixel(i,j,MINRGB);
			else
				tgt.setPixel(i,j,MAXRGB);
		}
	}
}

/*-----------------------------------------------------------------------**/
void utility::scale(image &src, image &tgt, float ratio)
{
	int rows = (int)((float)src.getNumberOfRows() * ratio);
	int cols  = (int)((float)src.getNumberOfColumns() * ratio);
	tgt.resize(rows, cols);
	for (int i=0; i<rows; i++)
	{
		for (int j=0; j<cols; j++)
		{	
			/* Map the pixel of new image back to original image */
			int i2 = (int)floor((float)i/ratio);
			int j2 = (int)floor((float)j/ratio);
			if (ratio == 2) {
				/* Directly copy the value */
				tgt.setPixel(i,j,checkValue(src.getPixel(i2,j2)));
			}

			if (ratio == 0.5) {
				/* Average the values of four pixels */
				int value = src.getPixel(i2,j2) + src.getPixel(i2,j2+1) + src.getPixel(i2+1,j2) + src.getPixel(i2+1,j2+1);
				tgt.setPixel(i,j,checkValue(value/4));
			}
		}
	}
}
/*-----------------------Homework0_DecreasingFunction-------------------------**/
	/* Goal is to use a threshold and value parameter, so that 
           certain pixels with the threshold are reduced by the value**/


void utility::decreaseBrightness(image &src, image &tgt, int threshold, int value)
{
    // Need to resize the target image to match the dimensions of the source image
    tgt.resize(src.getNumberOfRows(), src.getNumberOfColumns());
    // for loops to go through each of the pixels in the og image
    for (int i = 0; i < src.getNumberOfRows(); i++)
    {
        for (int j = 0; j < src.getNumberOfColumns(); j++)
        {
	    // get the intesity of the current pixel
            int curPix = src.getPixel(i, j);
	    // If statement to check whether the current pixel is less
	    // than the threshold. If so, decrease the pixel by the value
	    // if not, then just keep the og pixel
            if (curPix < threshold)
                // Just used checkValue to make sure no below 0/black
                tgt.setPixel(i, j, checkValue(curPix - value));
            else
                tgt.setPixel(i, j, curPix);
        }
    }
}

/*----------------- HW1: Add Intensity in ROI -----------------*/
void utility::addGreyROI(image &src, image &tgt, int x, int y, int s, int value)
{
    // Loop only within the specified square boundaries
    for (int i = x; i < x + s; i++)
    {
        for (int j = y; j < y + s; j++)
        {
            // Update the target pixel using the checkValue safety function
            tgt.setPixel(i, j, checkValue(src.getPixel(i, j) + value)); 
        }
    }
}

/*----------------- HW1: Binarize in ROI -----------------*/
void utility::binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold)
{
    for (int i = x; i < x + s; i++)
    {
        for (int j = y; j < y + s; j++)
        {
            if (src.getPixel(i, j) < threshold)
                tgt.setPixel(i, j, MINRGB); // 0 (Black)
            else
                tgt.setPixel(i, j, MAXRGB); // 255 (White)
        }
    }
}

/*----------------- HW1: Decrease Brightness in ROI -----------------*/
void utility::decreaseBrightnessROI(image &src, image &tgt, int x, int y, int s, int threshold, int value)
{
    for (int i = x; i < x + s; i++)
    {
        for (int j = y; j < y + s; j++)
        {
            int curPix = src.getPixel(i, j);
            if (curPix < threshold)
                tgt.setPixel(i, j, checkValue(curPix - value));
            else
                tgt.setPixel(i, j, curPix);
        }
    }
}

/*----------------- HW1: Brightness then Rotate ROI -----------------*/
void utility::brightnessRotateROI(image &src, image &tgt, int x, int y, int s, int br, int angle)
{
    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            // Apply brightness first
            int modifiedVal = checkValue(src.getPixel(x + i, y + j) + br);
            
            // Then place it in the rotated target position
            if (angle == 90)
                tgt.setPixel(x + j, y + (s - 1 - i), modifiedVal);
            else if (angle == 180)
                tgt.setPixel(x + (s - 1 - i), y + (s - 1 - j), modifiedVal);
            else if (angle == 270)
                tgt.setPixel(x + (s - 1 - j), y + i, modifiedVal);
        }
    }
}

/*----------------- HW1: Scale then Rotate ROI -----------------*/
void utility::scaleRotateROI(image &src, image &tgt, int x, int y, int s, float ratio, int angle)
{
    /* Requirement: Scale ROI up by ratio (SC), then rotate around the center.
       Note: The output ROI size remains S x S. We map 'backwards' from the target
       to the source to find which pixel to use.
    */
    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            // 1. Determine the 'un-rotated' coordinates (i2, j2) based on the angle
            int i_rot, j_rot;
            if (angle == 90) {
                i_rot = s - 1 - j;
                j_rot = i;
            } else if (angle == 180) {
                i_rot = s - 1 - i;
                j_rot = s - 1 - j;
            } else if (angle == 270) {
                i_rot = j;
                j_rot = s - 1 - i;
            } else {
                i_rot = i;
                j_rot = j;
            }

            // 2. Map back to the original source coordinates based on the scale ratio
            // This effectively 'crops' the scaled image to fit back into the S x S ROI
            int i_src = (int)floor((float)i_rot / ratio);
            int j_src = (int)floor((float)j_rot / ratio);

            // 3. Set the pixel if it stays within the square ROI bounds
            if (i_src < s && j_src < s) {
                tgt.setPixel(x + i, y + j, src.getPixel(x + i_src, y + j_src));
            }
        }
    }
}

/*----------------- HW1: Color ROI Augmentation - FIXED VERSION -----------------*/
void utility::colorModifyROI(image &src, image &tgt, int x, int y, int s, float moreC, int ac, int angle)
{
    /* Requirement 4a: Rotate to any user-defined angle
       Requirement 4c: Multiplicative modification (R1 = R * More-C)
       Requirement 4d: Additive modification (R1 = R + AC)
       
       STRATEGY: Use BACKWARD MAPPING for all angles to avoid segfaults
    */
    
    // For 90/180/270 degree rotations, use simple backward mapping
    if (angle == 90 || angle == 180 || angle == 270)
    {
        for (int i = 0; i < s; i++)
        {
            for (int j = 0; j < s; j++)
            {
                // Calculate source position based on rotation (backward mapping)
                int srcI, srcJ;
                if (angle == 90) {
                    srcI = s - 1 - j;
                    srcJ = i;
                } else if (angle == 180) {
                    srcI = s - 1 - i;
                    srcJ = s - 1 - j;
                } else { // 270
                    srcI = j;
                    srcJ = s - 1 - i;
                }
                
                // Process each color channel
                for (int channel = 0; channel < 3; channel++)
                {
                    int originalVal = src.getPixel(x + srcI, y + srcJ, channel);
                    int modifiedVal = (int)((float)originalVal * moreC) + ac;
                    modifiedVal = checkValue(modifiedVal);
                    tgt.setPixel(x + i, y + j, modifiedVal, channel);
                }
            }
        }
    }
    else if (angle == 0)
    {
        // No rotation, just apply color modifications
        for (int i = 0; i < s; i++)
        {
            for (int j = 0; j < s; j++)
            {
                for (int channel = 0; channel < 3; channel++)
                {
                    int originalVal = src.getPixel(x + i, y + j, channel);
                    int modifiedVal = (int)((float)originalVal * moreC) + ac;
                    modifiedVal = checkValue(modifiedVal);
                    tgt.setPixel(x + i, y + j, modifiedVal, channel);
                }
            }
        }
    }
    else
    {
        // Arbitrary angle rotation with backward mapping
        double angleRad = angle * PI / 180.0;
        double cosA = cos(angleRad);
        double sinA = sin(angleRad);
        
        // Center of the ROI
        double centerX = s / 2.0;
        double centerY = s / 2.0;
        
        // Iterate through each pixel in the output ROI
        for (int i = 0; i < s; i++)
        {
            for (int j = 0; j < s; j++)
            {
                // Calculate position relative to center
                double relX = i - centerX;
                double relY = j - centerY;
                
                // Rotate backwards to find source position
                double srcRelX = relX * cosA + relY * sinA;
                double srcRelY = -relX * sinA + relY * cosA;
                
                // Convert back to absolute coordinates
                int srcI = (int)round(srcRelX + centerX);
                int srcJ = (int)round(srcRelY + centerY);
                
                // Check if source position is within ROI bounds
                if (srcI >= 0 && srcI < s && srcJ >= 0 && srcJ < s)
                {
                    // Process each color channel
                    for (int channel = 0; channel < 3; channel++)
                    {
                        int originalVal = src.getPixel(x + srcI, y + srcJ, channel);
                        int modifiedVal = (int)((float)originalVal * moreC) + ac;
                        modifiedVal = checkValue(modifiedVal);
                        tgt.setPixel(x + i, y + j, modifiedVal, channel);
                    }
                }
                else
                {
                    // For pixels outside the rotated ROI, keep original values
                    // This avoids black pixels (Requirement 4b - Extra Credit)
                    for (int channel = 0; channel < 3; channel++)
                    {
                        tgt.setPixel(x + i, y + j, src.getPixel(x + i, y + j, channel), channel);
                    }
                }
            }
        }
    }
}

/*----------------- HW1: Rotate ROI -----------------*/
void utility::rotateROI(image &src, image &tgt, int x, int y, int s, int angle)
{
    // Use backward mapping for safety
    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            // Calculate source position based on rotation (backward mapping)
            int srcI, srcJ;
            if (angle == 90) {
                srcI = s - 1 - j;
                srcJ = i;
            } else if (angle == 180) {
                srcI = s - 1 - i;
                srcJ = s - 1 - j;
            } else if (angle == 270) {
                srcI = j;
                srcJ = s - 1 - i;
            } else {
                srcI = i;
                srcJ = j;
            }
            
            // Get the pixel value and write to target
            int srcVal = src.getPixel(x + srcI, y + srcJ);
            tgt.setPixel(x + i, y + j, srcVal);
        }
    }
}
