#ifndef UTILITY_H
#define UTILITY_H

#include "../image/image.h"
#include <sstream>
#include <math.h>

class utility
{
	public:
		utility();
		virtual ~utility();
		static std::string intToString(int number);
		static int checkValue(int value);

		/*----------------- HW0 Global Functions -----------------*/
		static void addGrey(image &src, image &tgt, int value);
		static void binarize(image &src, image &tgt, int threshold);
		static void scale(image &src, image &tgt, float ratio);
		static void decreaseBrightness(image &src, image &tgt, int threshold, int value);

		/*----------------- HW1 ROI Functions -----------------*/
		// Requirement: Modify all HW0 functions to operate within specified ROIs [cite: 183]
		static void addGreyROI(image &src, image &tgt, int x, int y, int s, int value);
		static void binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold);
		static void decreaseBrightnessROI(image &src, image &tgt, int x, int y, int s, int threshold, int value);

		/*----------------- HW1 Augmentation Functions -----------------*/
		// Requirement: Rotate ROI by 90, 180, and 270 degrees [cite: 186]
		static void rotateROI(image &src, image &tgt, int x, int y, int s, int angle);

		// Requirement: Scale ROI up by (SC), then rotate [cite: 187]
		static void scaleRotateROI(image &src, image &tgt, int x, int y, int s, float ratio, int angle);

		// Requirement: Color Augmentation (Multiplicative and Additive) 
		static void colorModifyROI(image &src, image &tgt, int x, int y, int s, float moreC, int ac, int angle);
		static void brightnessRotateROI(image &src, image &tgt, int x, int y, int s, int br, int angle);
};

#endif
