/* 88. Merge Sorted Array: https://leetcode.com/problems/merge-sorted-array/ */

/* Hátulról töltjük a nums1-et a két tömb nagyobbik végével, így semmit nem írunk felül. O(m + n). */
void merge(int* nums1, int nums1Size, int m, int* nums2, int nums2Size, int n) {
    (void)nums1Size;                              /* = m + n */
    (void)nums2Size;                              /* = n */
    int i = m - 1;
    int j = n - 1;
    int k = m + n - 1;
    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j]) {
            nums1[k--] = nums1[i--];
        } else {
            nums1[k--] = nums2[j--];
        }
    }
}
