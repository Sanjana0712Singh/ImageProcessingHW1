/************************************************************
 *															*
 * This sample project include three functions:				*
 * 1. Add intensity for gray-level image.					*
 *    Input: source image, output image name, value			*
 *															*
 * 2. Image thresholding: pixels will become black if the	*
 *    intensity is below the threshold, and white if above	*
 *    or equal the threhold.								*
 *    Input: source image, output image name, threshold		*
 *															*
 * 3. Image scaling: reduction/expansion of 2 for 			*
 *    the width and length. This project uses averaging 	*
 *    technique for reduction and pixel replication			*
 *    technique for expansion.								*
 *    Input: source image, output image name, scale factor	*
 *															*
 ************************************************************/

#include "../iptools/core.h"
#include <strings.h>
#include <string.h>

using namespace std;

#define MAXLEN 256

int main (int argc, char** argv)
{
	image src, tgt;
	FILE *fp;
	char str[MAXLEN];
	char outfile[MAXLEN];
	char *pch;
	if ((fp = fopen(argv[1],"r")) == NULL) {
		fprintf(stderr, "Can't open file: %s\n", argv[1]);
		exit(1);
	}
	while(fgets(str,MAXLEN,fp) != NULL) {
        	pch = strtok(str, " ");
        	src.read(pch); // reads the input image

        	pch = strtok(NULL, " ");
        	strcpy(outfile, pch); // outputs the image name

        	pch = strtok(NULL, " ");
        	int multipleROIs = atoi(pch); // accounts fo the multiple number of ROIs to process 

        	// start with a copy of the source image 
		// so that the unmodified areas stay the same
        	tgt = src; 
		// using the variable for the number of ROIs to 
		// run that many times for the boxes
        	for(int i = 0; i < multipleROIs; i++) {
       	     		pch = strtok(NULL, " ");
            		int x = atoi(pch); // Top-left X(Row) of the  square
            		pch = strtok(NULL, " ");
            		int y = atoi(pch); // Top-left Y(Column) of the square
            		pch = strtok(NULL, " ");
            		int s = atoi(pch); // ROI Size 
	
            		// Error Check - make sure the ROI stays inside image boundaries
            		if (x < 0 || y < 0 || x + s > src.getNumberOfRows() || y + s > src.getNumberOfColumns()) {
            		    printf("ROI %d out of bounds! Skipping...\n", i);
            		    continue; 
            		}
	
            		pch = strtok(NULL, " "); // Function name
            
            		if (strncasecmp(pch,"binarize",MAXLEN)==0) {
                		pch = strtok(NULL, " ");
                		int threshold = atoi(pch);
                		utility::binarizeROI(src, tgt, x, y, s, threshold); // Call ROI version
            		}
	
            		else if (strncasecmp(pch,"add",MAXLEN)==0) {
                		/* Add Intensity ROI */
                		pch = strtok(NULL, " ");
                		int value = atoi(pch);
                		utility::addGreyROI(src, tgt, x, y, s, value);
            		}

            		else if (strncasecmp(pch,"decrease",MAXLEN)==0) {
                		/* Decrease Intensity ROI */
                		pch = strtok(NULL, " ");
                		int threshold = atoi(pch);
                		pch = strtok(NULL, " ");
                		int value = atoi(pch);
                		utility::decreaseBrightnessROI(src, tgt, x, y, s, threshold, value);
            		}

            		else if (strncasecmp(pch,"scale",MAXLEN)==0) {
                		/* Scale and Rotate ROI */
                		pch = strtok(NULL, " ");
                		float ratio = atof(pch);
                		pch = strtok(NULL, " ");
                		int angle = atoi(pch); // New parameter for HW1
                		utility::scaleRotateROI(src, tgt, x, y, s, ratio, angle);
            		}

            		else if (strncasecmp(pch,"rotate",MAXLEN)==0) {
                		/* Pure Rotation ROI */
                		pch = strtok(NULL, " ");
                		int angle = atoi(pch);
                		utility::rotateROI(src, tgt, x, y, s, angle);
	            	}

			else if (strncasecmp(pch,"brightnessRotate",MAXLEN)==0) {
                		/* Brightness then Rotate ROI */
                		pch = strtok(NULL, " ");
                		int br = atoi(pch);
                		pch = strtok(NULL, " ");
                		int angle = atoi(pch);
                		utility::brightnessRotateROI(src, tgt, x, y, s, br, angle);
            		}

			else if (strncasecmp(pch, "colorModify", MAXLEN) == 0) {
    				/* Color Augmentation: Multiplicative, Additive, and Rotation */
    				pch = strtok(NULL, " ");
    				float moreC = atof(pch); // Requirement 4c: Multiplicative factor [cite: 192, 193]
    				pch = strtok(NULL, " ");
    				int ac = atoi(pch);      // Requirement 4d: Additive value [cite: 194, 195]
    				pch = strtok(NULL, " ");
    				int angle = atoi(pch);   // Requirement 4a: Rotation angle [cite: 190]
    
    				// Call the combined color utility function
    				utility::colorModifyROI(src, tgt, x, y, s, moreC, ac, angle);
			}
		}
        	tgt.save(outfile);
    	}	
	fclose(fp);
	return 0;
}
