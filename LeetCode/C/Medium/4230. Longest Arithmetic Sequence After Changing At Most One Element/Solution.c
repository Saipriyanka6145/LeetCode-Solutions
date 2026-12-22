#include <stdlib.h>

int longestArithmetic(int* nums, int n) {
    int *L = malloc(n * sizeof(int));
    int *R = malloc(n * sizeof(int));

    L[0] = 1; L[1] = 2;
    for (int i = 2; i < n; i++)
        L[i] = (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;

    R[n - 1] = 1; R[n - 2] = 2;
    for (int i = n - 3; i >= 0; i--)
        R[i] = (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;

    int ans = 3; // since n >= 4, we can always make length >= 3
    for (int i = 0; i < n; i++) {
        if (i > 0 && L[i - 1] + 1 > ans) ans = L[i - 1] + 1;
        if (i < n - 1 && R[i + 1] + 1 > ans) ans = R[i + 1] + 1;

        if (i > 0 && i < n - 1) {
            int diff = nums[i + 1] - nums[i - 1];
            if (diff % 2 == 0) {
                int d = diff / 2;
                int left = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
                int right = (i + 2 < n && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
                if (left + 1 + right > ans) ans = left + 1 + right;
            }
        }
    }

    free(L);
    free(R);
    return ans;
}