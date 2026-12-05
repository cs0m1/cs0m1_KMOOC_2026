/* 67. Add Binary: https://leetcode.com/problems/add-binary/ */
#include <stdlib.h>
#include <string.h>

/* Írásbeli összeadás hátulról, átvitellel. Az eredmény legfeljebb max(len) + 1 hosszú. */
char* addBinary(char* a, char* b) {
    int i = (int)strlen(a) - 1;
    int j = (int)strlen(b) - 1;
    int length = (i > j ? i : j) + 2;
    char *result = (char *)malloc((size_t)length + 1);
    result[length] = '\0';

    int k = length - 1;
    int carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) {
            sum += a[i--] - '0';
        }
        if (j >= 0) {
            sum += b[j--] - '0';
        }
        result[k--] = (char)('0' + sum % 2);
        carry = sum / 2;
    }
    /* ha nem volt átvitel a legelején, az első hely üres maradt: balra toljuk (a '\0'-val együtt) */
    memmove(result, result + k + 1, (size_t)(length - k));
    return result;
}
