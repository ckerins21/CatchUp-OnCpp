#include <iostream>
#include <vector>
#include <cstdint>
#include <cmath>
#include "image.h"


Image createTestImage(int rows, int cols) {
    Image img(rows, std::vector<uint8_t>(cols, 0));
    img[rows / 2][cols / 2] = 255; // Core pulse pixel
    return img;
}

Image BoxBlur(const Image& img) {
    int rows = img.size();
    int cols = img[0].size();
    Image result(rows, std::vector<uint8_t>(cols, 0));

    for (int r = 1; r < rows - 1; r++) {
        for (int c = 1; c < cols - 1; c++) {
            int sum = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    sum += img[r + dr][c + dc];
                }
            }
            result[r][c] = sum / 9;
        }
    }
    return result;
}

Image GaussBlur(const Image& img) {
    int rows = img.size();
    int cols = img[0].size();
    Image result(rows, std::vector<uint8_t>(cols, 0));

    constexpr int kernel[3][3] = {
        {1, 2, 1},
        {2, 4, 2},
        {1, 2, 1}
    };

    for (int r = 1; r < rows - 1; r++) {
        for (int c = 1; c < cols - 1; c++) {
            int weighted_sum = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    weighted_sum += img[r + dr][c + dc] * kernel[dr + 1][dc + 1];
                } 
            } 

            result[r][c] = weighted_sum / 16; // Safely runs AFTER kernel convolution finishes
        }
    }
    return result;
}

Image sobelEdge(const Image& img) {
    int rows = img.size();
    int cols = img[0].size();

    Image result(rows, std::vector<uint8_t>(cols, 0));

    int kernelX[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };

    int kernelY[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };

    for (int r = 1; r < rows - 1; r++) {
        for (int c = 1; c < cols - 1; c++) {
            int gx = 0;
            int gy = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    gx += img[r + dr][c + dc] * kernelX[dr + 1][dc + 1];
                    gy += img[r + dr][c + dc] * kernelY[dr + 1][dc + 1];
                }
            }

            result[r][c] = sqrt(gx * gx + gy * gy);
        }
    }
    return result;
}

Image threshold(const Image& img, uint8_t cutoff) {
    int rows = img.size();
    int cols = img[0].size();

    Image result(rows, std::vector<uint8_t>(cols, 0));

    for (int j = 0; j < rows; j++) {
        for (int i = 0; i < cols; i++) {
            if (img[j][i] > cutoff) {
                result[j][i] = 255;
            }
            else {
                result[j][i] = 0;
            }
        }

    }
    return result;
}


void printImage(const Image& img) {
    int rows = img.size();
    int cols = img[0].size();

    for (int j = 0; j < rows; j++) {
        for (int i = 0; i < cols; i++) {
            if (img[j][i] == 255) {
                std::cout << "#";
            }
            else if (img[j][i] > 0 && img[j][i] <= 50) {
                std::cout << '.';
            }
            else if (img[j][i] > 50 && img[j][i] <= 150) {
                std::cout << "+";
            }
            else if (img[j][i] > 150 && img[j][i] <= 254) {
                std::cout << "*";
            }
            else {
                std::cout << " ";
            }
            // Fixed: Removed std::cout << "\n" from inside the pixel loop
        }
        std::cout << "\n"; // Prints a newline only when a full row finishes
    }
    std::cout << "\n"; // Extra padding between separate images
    // Fixed: Removed early 'return;' that was cutting off the execution loop
}

int main() {
    Image img = createTestImage(10, 10);

    std::cout << "--- Original Image ---\n";
    printImage(img);

    std::cout << "--- Box Blurred Image ---\n";
    Image blurred = BoxBlur(img);
    printImage(blurred);

    std::cout << "--- Gaussian Blurred Image ---\n";
    Image Gaussed = GaussBlur(img);
    printImage(Gaussed);

    std::cout << "--- Sobel Edge Image ---\n";
    Image SolelEdged = sobelEdge(img);
    printImage(SolelEdged);

    std::cout << "--- Threshold Image ---\n";
    Image Thresholed = threshold(img,100);
    printImage(Thresholed);

    return 0;
}