#include "convert_and_segment.h"

/*The function checks if two pixels can be merged based on the intensity difference threshold. 
Returns true if the difference is less than or equal to the threshold.*/
bool can_merge(unsigned char *image, size_t width, size_t x1, size_t y1, size_t x2, size_t y2, int threshold) {
    int diff = abs(image[y1 * width + x1] - image[y2 * width + x2]);
    return diff <= threshold;
}

/*The function segments the image into regions and outputs region statistics. Uses the Union-Find algorithm 
to group pixels and calculates statistics for each region.*/
void segment_image(unsigned char *image, size_t width, size_t height, int threshold, FILE *output_file) {
    size_t n = width * height;
    size_t *parent = (size_t *)malloc(n * sizeof(size_t));
    size_t *size = (size_t *)malloc(n * sizeof(size_t));
    
    initialize(parent, size, n);
    
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            if (x > 0 && can_merge(image, width, x, y, x - 1, y, threshold)) {
                union_sets(parent, size, y * width + x, y * width + x - 1);
            }
            if (y > 0 && can_merge(image, width, x, y, x, y - 1, threshold)) {
                union_sets(parent, size, y * width + x, (y - 1) * width + x);
            }
        }
    }

    size_t *region_size = (size_t *)calloc(n, sizeof(size_t));
    size_t *region_sum = (size_t *)calloc(n, sizeof(size_t));

    for (size_t i = 0; i < n; ++i) {
        size_t root = find(parent, i);
        region_size[root]++;
        region_sum[root] += image[i];
    }

    fprintf(output_file, "Region statistics:\n");
    for (size_t i = 0; i < n; ++i) {
        if (region_size[i] > 0) {
            double mean_value = (double)region_sum[i] / region_size[i];
            fprintf(output_file, "Region %zu: Size = %zu, Sum = %zu, Mean = %.2f\n", i, region_size[i], region_sum[i], mean_value);
        }
    }

    free(parent);
    free(size);
    free(region_size);
    free(region_sum);
}

/*The function converts and segments the image using the specified threshold and outputs the results to a file.
 Loads the image, performs segmentation, and writes the results to the output file.*/
void convert_and_segment(const char* image_path, int threshold, const char* output_file_path) {
    IplImage* image = cvLoadImage(image_path, CV_LOAD_IMAGE_GRAYSCALE);//see https://docs.opencv.org/3.4/index.html
    if (!image) {
        printf("Error loading image: %s\n", image_path);
        return;
    }

    unsigned char *image_data = (unsigned char *)image->imageData;
    size_t width = image->width;
    size_t height = image->height;

    FILE* output_file = fopen(output_file_path, "a");
    if(output_file == NULL) {
        printf("Error reopening output file: %s\n", output_file_path);
        cvReleaseImage(&image);
        return;
    }

    fprintf(output_file, "\n==========\nTesting with threshold = %d\n", threshold);
    fprintf(output_file, "Image size: %zux%zu\n", width, height);
    fprintf(output_file, "Number of pixels: %zu\n", width * height);

    segment_image(image_data, width, height, threshold, output_file);
    fclose(output_file);
    cvReleaseImage(&image);
}

