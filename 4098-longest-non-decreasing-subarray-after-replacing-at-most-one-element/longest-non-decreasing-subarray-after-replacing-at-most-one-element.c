int longestSubarray(int* nums, int numsSize) {
    int n = numsSize;

    if (n <= 2)
        return n;

    int best = 2;
    int p = -(nums[0] <= nums[1]);
    int j = p + 1;

    for (int i = 2; i < n; i++) {
        if (nums[i - 1] > nums[i]) {
            best = best > i - p ? best : i - p;

            p = (nums[i - 2] <= nums[i] ||
                 (i + 1 < n && nums[i - 1] <= nums[i + 1]))
                ? j : i - 1;

            j = i;
        }
    }

    return p < 0 ? n : (best > n - p ? best : n - p);
}