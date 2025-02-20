**Challenge 10 (Image segmentation).** *In addition to the C standard library, there are many other support libraries out there that provide very different features. Among those are a lot that do image processing of some kind. Try to find a suitable such image-processing library that is written in or interfaced to C and allows you to treat grayscale images as two-dimensional matrices of base type unsigned char.
The goal of this challenge is to perform a segmentation of such an image: to group the pixels (the unsigned char elements of the matrix) into connected regions that are “similar” in some sense or another. Such a segmentation forms a partition of the set of pixels, much as we saw in challenge 4. Therefore, you should use a Union-Find structure to represent regions, one per pixel at the start.
Can you implement a statistics function that computes a statistic for all regions? This should be another array (the third array in the game) that for each root holds the number of pixels and the sum of all values.
Can you implement a merge criterion for regions? Test whether the mean values of two regions are not too far apart: say, no more than five gray values.
Can you implement a line-by-line merge strategy that, for each pixel on a line of the image, tests whether its region should be merged to the left and/or to the top?
Can you iterate line by line until there are no more changes, such that the resulting regions/sets all test negatively with their respective neighboring regions?
Now that you have a complete function for image segmentation, try it on images with assorted subjects and sizes. Vary your merge criterion with different values for the the mean distance instead of five.*

# Image Segmentation using Union-Find Algorithm

This code implements image segmentation using the Union-Find structure from [Challenge 4](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/4_Union_Find_data_structure_8.c). It merges regions based on a given threshold for the mean difference in gray values and computes statistics for each region.

This version of the code includes the correct ***C headers*** for **OpenCV** and replaces the C++ specific functions with their C equivalents (see [11_Image_segmentation](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/11_Image_segmentation)).

## Functions
**initialize(size_t parent[], size_t size[], size_t n)** - 
Initializes the parent and size arrays for the Union-Find data structure. Each element is its own parent, and the size of each tree is initialized to 1.

**find(size_t parent[], size_t i)** -
Finds the root of the tree containing the given element. Uses path compression to flatten the structure, making future queries faster.

**union_sets(size_t parent[], size_t size[], size_t x, size_t y)** -
Unions the sets containing the two given elements. Uses the size of the trees to decide which tree should become the parent, ensuring the smaller tree is added under the root of the larger tree.

**can_merge(unsigned char \*image, size_t width, size_t x1, size_t y1, size_t x2, size_t y2, int threshold)** -
Checks if two pixels can be merged based on the intensity difference threshold. Returns true if the difference is less than or equal to the threshold.

**segment_image(unsigned char \*image, size_t width, size_t height, int threshold, FILE \*output_file)** -
Segments the image into regions and outputs region statistics. Uses the Union-Find algorithm to group pixels and calculates statistics for each region.

**convert_and_segment(const char \*image_path, int threshold, const char \*output_file_path)** -
Converts and segments the image using the specified threshold and outputs the results to a file. Loads the image, performs segmentation, and writes the results to the output file.

## Input Images
The code includes paths to several sample images in the ***images*** directory.

## Output
The program outputs the segmentation results and region statistics to the ***.txt*** files in the ***output*** directory.

## Example
To test the algorithm with different thresholds, modify the thresholds array in the main function. The program will iterate through the thresholds and output the results for each one.

## Compilation and running

To compile and run the code, use the following command:

```bash
gcc main.c convert_and_segment.c union-find.c -o convert_and_segment `pkg-config --cflags --libs opencv` -lopencv_core -lopencv_imgcodecs -lopencv_imgproc -lopencv_highgui -lm -O4 -g
./convert_and_segment
```
## Links to images:
1) [abstract](https://pixabay.com/illustrations/abstract-background-hexagonal-5035370/)
2) [tree](https://www.pexels.com/photo/big-tree-photo-922610/)
3) [flowers](https://www.pexels.com/photo/monochrome-photo-of-flowers-1624630/)
4) [ukrainian_embroidery](https://www.freepik.com/free-vector/geometric-black-icons-collection_868197.htm#fromView=keyword&page=1&position=3&uuid=40c2c148-3795-4aea-9a37-8e79f94d186c&query=Ukrainian+Embroidery)
   
