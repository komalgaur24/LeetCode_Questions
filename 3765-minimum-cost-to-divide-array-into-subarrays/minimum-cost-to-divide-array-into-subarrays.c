typedef struct {
    long long m, c;
} Line;

static long long f(Line line, long long x) {
    return line.m * x + line.c;
}
long long minimumCost(int* nums, int numsSize, int* cost, int costSize, int k) {
    long long total = 0;

    for (int i = 0; i < costSize; i++)
        total += cost[i];

    long long a = 0, b = 0, dp = 0;

    Line* q = malloc((numsSize + 1) * sizeof(Line));
    int left = 0, right = 1;

    q[0] = (Line){0, 0};

    for (int i = 0; i < numsSize; i++) {
        a += nums[i];
        b += cost[i];

        while (right - left > 1 &&
               f(q[left], a) >= f(q[left + 1], a))
            left++;

        dp = a * b + f(q[left], a);

        long long m = -b;
        long long c = dp + k * (total - b);

        while (right - left > 1) {
            Line p1 = q[right - 2];
            Line p2 = q[right - 1];

            if ((__int128)(p2.c - p1.c) * (p2.m - m) <
                (__int128)(c - p2.c) * (p1.m - p2.m))
                break;

            right--;
        }

        q[right++] = (Line){m, c};
    }

    free(q);

    return dp + k * total;
}