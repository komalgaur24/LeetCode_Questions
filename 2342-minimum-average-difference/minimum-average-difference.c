int minimumAverageDifference(int* nums, int numsSize) {
    long long p_cur = 0;
    int n = numsSize;
    long long total = 0;
    long long res = LLONG_MAX;
    int idx = -1;
    for (int i = 0; i < n; i++) {
        total += nums[i];
    }
    for (int i = 0; i < n; i++) {
        p_cur += nums[i];
        long long rest = (i == n - 1)
            ? 0
            : (total - p_cur) / (n - i - 1);
        long long avg_diff = llabs(p_cur / (i + 1) - rest);
        if (avg_diff < res) {
            res = avg_diff;
            idx = i;
        }
        if (res == 0) {
            return idx;
        }
    }
    return idx;
}