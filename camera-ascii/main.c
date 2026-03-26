// Made by AI using my code as a baseline, AI made camera work

#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "stb_image.h"
#include "stb_image_write.h"

// called from camera.m
void process_frame(unsigned char *img, int width, int height);

unsigned char *resizeImage(unsigned char *img, int inputW, int inputH, int outputW, int outputH, int channels) {
    unsigned char *resizedImg = malloc(outputH * outputW * channels);

    for (int y = 0; y < outputH; y++) {
        for (int x = 0; x < outputW; x++) {

            int srcX = x * inputW / outputW;
            int srcY = y * inputH / outputH;

            int inputIndex = (srcY * inputW + srcX) * channels;
            int outputIndex = (y * outputW + x) * channels;

            for (int c = 0; c < channels; c++) {
                resizedImg[outputIndex + c] = img[inputIndex + c];
            }

            // grayscale
            float gray =
                0.299f * resizedImg[outputIndex] +
                0.587f * resizedImg[outputIndex + 1] +
                0.114f * resizedImg[outputIndex + 2];

            resizedImg[outputIndex] =
            resizedImg[outputIndex + 1] =
            resizedImg[outputIndex + 2] = (unsigned char)gray;
        }
    }

    return resizedImg;
}

void process_frame(unsigned char *img, int width, int height) {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

    int channels = 3;
    char *scale = "@%#*+=-:. ";

    int maxWidth = w.ws_col;
    int maxHeight = w.ws_row;

    int newW = width;
    int newH = height;

    if (newW > maxWidth) {
        newH = (newH * maxWidth) / newW;
        newW = maxWidth;
    }

    if (newH > maxHeight) {
        newW = (newW * maxHeight) / newH;
        newH = maxHeight;
    }

    newH = newH * 0.5f;

    unsigned char *newImg = resizeImage(img, width, height, newW, newH, channels);

    // move cursor to top (for video effect)
    printf("\033[H");

    for (int y = 0; y < newH; y++) {
        for (int x = newW - 1; x > -1; x--) {
            int i = (y * newW + x) * channels;
            int scaleIndex = newImg[i] * (sizeof("@%#*+=-:. ") - 1) / 255;
            putchar("@%#*+=-:. "[scaleIndex]);
        }
        putchar('\n');
    }

    fflush(stdout);
    free(newImg);
}

void start_camera();

int main() {
    printf("\033[2J"); // clear screen once
    start_camera();
    return 0;
}