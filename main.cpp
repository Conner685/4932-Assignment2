#include <fstream>
#include <iostream>
#include <vector>

std::vector<int> rlcDecoder(std::vector<std::pair<int, int>> sequence, int dc);

int main() {
    int dcVal = -26;
    std::vector<std::pair<int, int>> rlcSequence = {
        {0, -3}, {1, -3}, {0, -2}, {0, -6}, {0, 2}, {0, -4}, {0, 1}, {0,-3},
        {0, 1}, {0, 1}, {0, 5}, {0, 1}, {0, 2}, {0, -1}, {0, 2}, {5, -1},{0, -1}, {0, 0}
    };

    std::vector<int> decodedSequence = rlcDecoder(rlcSequence, dcVal);

    int zigzag[8][8] = {
        { 0,  1,  5,  6, 14, 15, 27, 28},
        { 2,  4,  7, 13, 16, 26, 29, 42},
        { 3,  8, 12, 17, 25, 30, 41, 43},
        { 9, 11, 18, 24, 31, 40, 44, 53},
        {10, 19, 23, 32, 39, 45, 52, 54},
        {20, 22, 33, 38, 46, 51, 55, 60},
        {21, 34, 37, 47, 50, 56, 59, 61},
        {35, 36, 48, 49, 57, 58, 62, 63}
    };

    int reconBlock[8][8] = {0};

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            reconBlock[i][j] = decodedSequence[zigzag[i][j]];
        }
    }

    int luminence[8][8] = {
        {16, 11, 10, 16, 24, 40, 51, 61},
        {12, 12, 14, 19, 26, 58, 60, 55},
        {14, 13, 16, 24, 40, 57, 69, 56},
        {14, 17, 22, 29, 51, 87, 80, 62},
        {18, 22, 37, 56, 68, 109, 103, 77},
        {24, 35, 55, 64, 81, 104, 113, 92},
        {49, 64, 78, 87, 103, 121, 120, 101},
        {72, 92, 95, 98, 112, 100, 103, 99}
    };

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            reconBlock[i][j] *= luminence[i][j];
        }
    }

    double idct[8][8] = {0};
    double pi = 3.14159265358979323846;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            double sum = 0.0;
            for (int u = 0; u < 8; ++u) {
                for (int v = 0; v < 8; ++v) {
                    double Cu = (u == 0) ? 1.0 / sqrt(2.0) : 1.0;
                    double Cv = (v == 0) ? 1.0 / sqrt(2.0) : 1.0;

                    sum += (Cu * Cv / 4.0) *
                           cos((2.0 * i + 1.0) * u * pi / 16.0) *
                           cos((2.0 * j + 1.0) * v * pi / 16.0) *
                           reconBlock[u][v];
                }
            }
            idct[i][j] = sum;
        }
    }

    std::ofstream outFile("output_block.pgm");
    if (!outFile) {
        std::cerr << "Error creating image file" << std::endl;
        return 1;
    }

    outFile << "P2\n";
    outFile << "8 8\n";
    outFile << "255\n";

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            double shifted_val = idct[i][j] + 128;

            int final_pixel = std::max(0, std::min(255, (int)std::round(shifted_val)));

            outFile << final_pixel << " ";
            std::cout << final_pixel << "\t";
        }
        outFile << "\n";
        std::cout << std::endl;
    }

    outFile.close();

    return 0;
}

std::vector<int> rlcDecoder(std::vector<std::pair<int, int>> sequence, int dc) {
    std::vector<int> res;
    res.push_back(dc);
    int count = 1;

    for (std::pair val : sequence) {
        if (val.first == 0 && val.second == 0) {
            break;
        }
        for (int i = 0; i < val.first; ++i) {
            res.push_back(0);
            ++count;
        }
        ++count;
        res.push_back(val.second);
    }

    while (res.size() < 64) {
        res.push_back(0);
    }

    return res;
}