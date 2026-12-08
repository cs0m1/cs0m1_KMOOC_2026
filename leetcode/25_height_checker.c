/* 1051. Height Checker: https://leetcode.com/problems/height-checker/ */

int heightChecker(int* heights, int heightsSize) {
    int count[101] = {0};
    for (int i = 0; i < heightsSize; ++i) {
        count[heights[i]]++;
    }
    int mismatches = 0;
    int expected = 1;
    for (int i = 0; i < heightsSize; ++i) {
        while (count[expected] == 0) {
            expected++;
        }
        if (heights[i] != expected) {
            mismatches++;
        }
        count[expected]--;
    }
    return mismatches;
}
