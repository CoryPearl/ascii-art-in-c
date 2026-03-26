// Made by Cory Pearl

#include <sys/ioctl.h>
#include <stdio.h>
#include <unistd.h>
#include "stb_image.h"
#include "stb_image_write.h"

unsigned char *resizeImage(unsigned char *img, int inputW, int inputH, int outputW, int outputH, int channels) { // Nearest neibor implimentation
    unsigned char *resizedImg = malloc(outputH * outputW * channels); // Create space for newly sized img

    for (int y = 0; y < outputH; y++) { // Iterate for every pixel in new img
        for ( int x = 0; x < outputW; x++ ) {

            int srcX = x * inputW / outputW; // Find which pixel from original img to use using this formula
            int srcY = y * inputH / outputH;

            int inputIndex = (srcY * inputW + srcX) * channels;
            int outputIndex = (y * outputW + x) * channels;

            for (int c = 0; c < channels; c++) { // write pixel data to resized img in grey scale: gray = 0.299*r + 0.587*g + 0.114*b;
                resizedImg[outputIndex + c] = img[inputIndex + c];
            }

             if (channels >= 3) { // Convert to gray scale;
                float gray = 0.299*resizedImg[outputIndex] + 0.587*resizedImg[outputIndex + 1] + 0.114*resizedImg[outputIndex + 2];

                resizedImg[outputIndex] = (unsigned char)gray;
                resizedImg[outputIndex + 1] = (unsigned char)gray;
                resizedImg[outputIndex + 2] = (unsigned char)gray;
            }

        }
    }

    return resizedImg;
}

int main(int argc, char **argv) {
    struct winsize w;
    // Use STDOUT_FILENO or STDIN_FILENO (0)
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

    int width, height, channels;

    unsigned char *img = stbi_load(argv[1], &width, &height, &channels, 3); // 3 channels (rgb)

    char *scale = "@%#*+=-:. ";
    // char *scale = " .:-=+*#%@";

    // int maxWidth = w.ws_row;
    // int maxHeight = w.ws_col;

    int maxWidth = w.ws_col;
    int maxHeight = w.ws_row;

    int newW = width;
    int newH = height;

    // first check width
    if (newW > maxWidth) {
        newH = (newH * maxWidth) / newW;
        newW = maxWidth;
    }

    // then check height
    if (newH > maxHeight) {
        newW = (newW * maxHeight) / newH;
        newH = maxHeight;
    }

    newH = newH * 0.5f; // To look better in ascii

    newH *= 1.5;
    newW *= 1.5;

    unsigned char *newImg = resizeImage(img, width, height, newW, newH, channels);

    for (int y = 0; y < newH; y++) {
        for (int x = 0; x < newW; x++) {

            int pixelIndex = (y * newW + x) * channels;
            int scaleIndex = (int)newImg[pixelIndex] * (sizeof(scale) - 1) / 255;
            char charToWrite = scale[scaleIndex];

            printf("%c", charToWrite);

        }
        printf("\n");
    }

    // stbi_write_png("output.png", newW, newH, channels, newImg, newW * channels);

    // printf("Image loaded with width = %d, height = %d, channels = %d\n", width, height, channels);
    // int y = 200;
    // int x = 160;
    // int index = (y * width + x) * 3; 
    // printf("r: %d g: %d b: %d\n", img[index], img[index + 1], img[index + 2]);

    free(newImg);
    stbi_image_free(img);
    return 0;
}