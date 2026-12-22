long long subArrayRanges(int* nums, int numsSize) {
    long long sum = 0;
    for (int i = 0; i < numsSize; i++) {
        int mn = nums[i], mx = nums[i];
        for (int j = i + 1; j < numsSize; j++) {
            if (nums[j] < mn) mn = nums[j];
            if (nums[j] > mx) mx = nums[j];
            sum += (long long)mx - mn;
        }
    }
    return sum;
}