int minimumBuckets(char* hamsters) {
    int n = strlen(hamsters);
    int i = 0, ans = 0;

    while (i < n) {
        if (hamsters[i] == 'H') {
            if (i + 1 < n && hamsters[i + 1] == '.') {
                ans++;
                i += 2;
            } else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                ans++;
            } else {
                return -1;
            }
        }

        i++;
    }

    return ans;
}