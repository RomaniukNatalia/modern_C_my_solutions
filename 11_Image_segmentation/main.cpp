#include "union-find.h"
#include "convert_and_segment.hpp"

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


// Compile:
// g++ main.cpp convert_and_segment.cpp union-find.c -o convert_and_segment `pkg-config --cflags --libs opencv`
// Run:
// ./convert_and_segment



    //https://pixabay.com/illustrations/abstract-background-hexagonal-5035370/
    //const char* image_path = "images/abstract-5035370_640.jpg";
    
    //https://www.pexels.com/photo/big-tree-photo-922610/
    //const char* image_path = "images/pexels-rodolfoclix-922610.jpg";

    //https://www.pexels.com/photo/monochrome-photo-of-flowers-1624630/
    //const char* image_path = "images/pexels-hannah-smid-177728-1624630.jpg";

    //https://www.freepik.com/free-vector/geometric-black-icons-collection_868197.htm#fromView=keyword&page=1&position=3&uuid=40c2c148-3795-4aea-9a37-8e79f94d186c&query=Ukrainian+Embroidery
    //const char* image_path = "images/868197_O6NNSB0.jpg";

   
// Compile:
//g++ main.cpp convert_and_segment.cpp union-find.c -o convert_and_segment `pkg-config --cflags --libs opencv`
// Run:
//./convert_and_segment
