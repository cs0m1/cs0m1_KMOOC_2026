/* 1700. Number of Students Unable to Eat Lunch: https://leetcode.com/problems/number-of-students-unable-to-eat-lunch/ */

int countStudents(int* students, int studentsSize, int* sandwiches, int sandwichesSize) {
    int wants[2] = {0, 0};
    for (int i = 0; i < studentsSize; ++i) {
        wants[students[i]]++;
    }
    for (int top = 0; top < sandwichesSize; ++top) {
        if (wants[sandwiches[top]] == 0) {
            return sandwichesSize - top;
        }
        wants[sandwiches[top]]--;
    }
    return 0;
}
