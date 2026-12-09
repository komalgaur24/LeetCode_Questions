bool matchReplacement(char* s, char* sub, char** mappings, int mappingsSize, int* mappingsColSize) {
    bool allowed[128][128] = {false};

    for (int i = 0; i < mappingsSize; i++) {
        allowed[(unsigned char)mappings[i][0]]
               [(unsigned char)mappings[i][1]] = true;
    }

    int n = strlen(s);
    int m = strlen(sub);

    for (int start = 0; start <= n - m; start++) {
        bool valid = true;

        for (int j = 0; j < m; j++) {
            unsigned char c = sub[j];
            unsigned char actual = s[start + j];

            if (actual != c && !allowed[c][actual]) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return true;
        }
    }

    return false;
}