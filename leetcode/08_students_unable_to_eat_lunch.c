/* 1700. Number of Students Unable to Eat Lunch: https://leetcode.com/problems/number-of-students-unable-to-eat-lunch/ */

/*
 * A diákok sora körbeforog (aki nem kéri a szendvicset, a sor végére áll), ezért a sorrendjük nem számít:
 * a verem tetején lévő szendvicset akkor viszi el valaki, ha van még ilyet kérő diák a sorban.
 * Elég tehát megszámolni, hány diák kér 0-s és hány 1-es szendvicset, és sorban fogyasztani a szendvicseket.
 * Ha a soron következőt senki nem kéri, a sor elakad: ahány szendvics maradt, annyi diák nem eszik.
 * O(n) idő, O(1) memória (a körkörös sorral való szimuláció O(n^2) lenne, és tömböt foglalna).
 */
int countStudents(int* students, int studentsSize, int* sandwiches, int sandwichesSize) {
    int wants[2] = {0, 0};                        /* wants[t]: hány diák kér t típusú szendvicset */
    for (int i = 0; i < studentsSize; ++i) {
        wants[students[i]]++;
    }
    for (int top = 0; top < sandwichesSize; ++top) {
        if (wants[sandwiches[top]] == 0) {
            return sandwichesSize - top;          /* senki nem kéri: a maradék diák éhen marad */
        }
        wants[sandwiches[top]]--;
    }
    return 0;
}
