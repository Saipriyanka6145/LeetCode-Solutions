#include <stdlib.h>
#include <string.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* arrayChange(int* nums, int numsSize, int** operations, int operationsSize, int* operationsColSize, int* returnSize) {
    *returnSize = numsSize;
    int* result = (int*)malloc(numsSize * sizeof(int));
    memcpy(result, nums, numsSize * sizeof(int));

    // Constraints state values are between 1 and 10^6
    int* pos = (int*)malloc(1000001 * sizeof(int));

    // Map each number to its initial index
    for (int i = 0; i < numsSize; i++) {
        pos[result[i]] = i;
    }

    // Apply each operation in O(1) time
    for (int i = 0; i < operationsSize; i++) {
        int oldVal = operations[i][0];
        int newVal = operations[i][1];

        int idx = pos[oldVal];
        result[idx] = newVal;
        pos[newVal] = idx;
    }

    free(pos);
    return result;
}