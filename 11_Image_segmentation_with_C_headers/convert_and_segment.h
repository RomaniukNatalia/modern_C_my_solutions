#ifndef CONVERT_AND_SEGMENT_H
#define CONVERT_AND_SEGMENT_H

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "union-find.h"
#include "convert_and_segment.h"
#include "opencv/cv.h"
#include "opencv/highgui.h"
#include <opencv2/imgcodecs/imgcodecs_c.h>//sudo apt-get install libopencv-dev

/*The function checks if two pixels can be merged based on the intensity difference threshold. 
Returns true if the difference is less than or equal to the threshold.*/
bool can_merge(unsigned char *image, size_t width, size_t x1, size_t y1, size_t x2, size_t y2, int threshold);

/*The function segments the image into regions and outputs region statistics. Uses the Union-Find algorithm 
to group pixels and calculates statistics for each region.*/
void segment_image(unsigned char *image, size_t width, size_t height, int threshold, FILE *output_file); 

/*The function converts and segments the image using the specified threshold and outputs the results to a file.
 Loads the image, performs segmentation, and writes the results to the output file.*/
void convert_and_segment(const char* image_path, int threshold, const char* output_file_path); 

#endif