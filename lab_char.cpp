#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>

int32_t countNulls(char* word) {
    int32_t sum{ 0 };
    for (size_t i = 0; i < strlen(word); ++i) {
        if (word[i] == '0') ++sum;
    }
    return sum;
}

int32_t findMax(char* string) {
    int32_t max{ 0 };
    int32_t prev{ -1 };
    int32_t cur{ -1 };
    char* word = strtok(string, " ");
    while (word) {
        if (!atoi(word)) throw std::invalid_argument("Line should consist of numbers");
        if (countNulls(word) > max) {
            max = countNulls(word);
            prev = -1;
            cur = -1;
        }
        if (countNulls(word) == max) {
          /*  std::cout << prev << '\t' << cur << '\n';*/
            prev = cur;
            max = countNulls(word);
            cur = std::atoi(word);
           /* std::cout << prev << '\t' << cur << '\t' << max<< '\n';*/
        }
        word = strtok(nullptr, " ");
    }
    if (max == 0) return -1;
    if (prev == -1) return cur;
    else return prev;
}

int main() {
    char test[] = "200 1 -20 8";
    /*std::cout << findMax(test);*/
    try {
        int32_t result = findMax(test);
        if (result == -1) std::cout << "There are no numbers containing 0";
        else std::cout << result;
    }
    catch (std::exception& e) {
        std::cout << e.what();
    }
}