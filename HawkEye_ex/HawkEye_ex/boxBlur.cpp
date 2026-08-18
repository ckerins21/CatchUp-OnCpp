#include <vector>
#include <iostream>

using namespace std;

vector<vector<int>> boxBlur(const vector<vector<int>>& img) {
    int rows = img.size(),cols = img[0].size();

    vector<vector<int>> result(rows, vector<int>(cols, 0));
    for (int r = 1; r < rows - 1; r++) {
        for (int c = 1; c < cols - 1; c++) {
            int sum = 0;
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        sum += img[dr + r][dc + c];
                    }
                    
                };
                result[r][c] = sum / 9;
        }
        
    }
    return result;
    
}

int main() {
    // A 5x5 test image (mostly 10s, with a super bright 100 in the middle)
    vector<vector<int>> image = {
        {10, 10, 10, 10, 10},
        {10, 10, 10, 10, 10},
        {10, 10, 100, 10, 10},
        {10, 10, 10, 10, 10},
        {10, 10, 10, 10, 10}
    };

    // Run the blur algorithm
    vector<vector<int>> blurredImage = boxBlur(image);

    // Print the result
    cout << "Blurred Image:" << endl;
    for (int r = 0; r < blurredImage.size(); r++) {
        for (int c = 0; c < blurredImage[0].size(); c++) {
            cout << blurredImage[r][c] << "\t";
        }
        cout << endl;
    }

    return 0;
}