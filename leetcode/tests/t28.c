#include "common.h"
#include "../28_destination_city.c"
int main(void) {
    char *p1[][2] = {{"London", "New York"}, {"New York", "Lima"}, {"Lima", "Sao Paulo"}};
    char **a[3] = {p1[0], p1[1], p1[2]}; int cols[3] = {2, 2, 2};
    CHECK(strcmp(destCity(a, 3, cols), "Sao Paulo") == 0);
    char *p2[][2] = {{"B", "C"}, {"D", "B"}, {"C", "A"}};
    char **b[3] = {p2[0], p2[1], p2[2]}; CHECK(strcmp(destCity(b, 3, cols), "A") == 0);
    char *p3[][2] = {{"A", "Z"}};
    char **c[1] = {p3[0]}; CHECK(strcmp(destCity(c, 1, cols), "Z") == 0);
    return finish("28 Destination City");
}
