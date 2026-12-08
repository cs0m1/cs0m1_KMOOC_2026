/* 1436. Destination City: https://leetcode.com/problems/destination-city/ */
#include <stdbool.h>
#include <string.h>

char* destCity(char*** paths, int pathsSize, int* pathsColSize) {
    (void)pathsColSize;
    for (int i = 0; i < pathsSize; ++i) {
        char *candidate = paths[i][1];
        bool isStart = false;
        for (int j = 0; j < pathsSize && !isStart; ++j) {
            isStart = strcmp(paths[j][0], candidate) == 0;
        }
        if (!isStart) {
            return candidate;
        }
    }
    return "";
}
