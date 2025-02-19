#include "union-find.h"
#include "convert_and_segment.h"

int main() {
    const char* image_paths[] = {
        "images/abstract.jpg",
        "images/tree.jpg",
        "images/flowers.jpg",
        "images/ukrainian_embroidery.jpg"
    };
    const char* output_file_paths[] = {
        "output/output_abstract.txt",
        "output/output_tree.txt",
        "output/output_flowers.txt",
        "output/output_ukrainian_embroidery.txt"
    };
    int thresholds[] = {5, 10, 15, 20, 50, 100, 150, 200};

    size_t num_images = sizeof(image_paths) / sizeof(image_paths[0]);
    size_t num_thresholds = sizeof(thresholds) / sizeof(thresholds[0]);

    for (size_t img_idx = 0; img_idx < num_images; ++img_idx) {
        const char* image_path = image_paths[img_idx];
        const char* output_file_path = output_file_paths[img_idx];
        
        FILE *output_file = fopen(output_file_path, "w");
        if (output_file == NULL) {
            printf("Error opening output file: %s\n", output_file_path);
            continue;
        }
        fclose(output_file);

        for (size_t thr_idx = 0; thr_idx < num_thresholds; ++thr_idx) {
            int threshold = thresholds[thr_idx];
            printf("\n==========\nTesting with image = %s, threshold = %d\n", image_path, threshold);
            convert_and_segment(image_path, threshold, output_file_path);
            printf("Output written to \"%s\"\n", output_file_path);
        }
    }

    return 0;
}



// To compile and run the code, use the following commands:
   
// Compile:
// gcc main.c convert_and_segment.c union-find.c -o convert_and_segment `pkg-config --cflags --libs opencv` -lopencv_core -lopencv_imgcodecs -lopencv_imgproc -lopencv_highgui -lm -O4 -g
// Run:
// ./convert_and_segment