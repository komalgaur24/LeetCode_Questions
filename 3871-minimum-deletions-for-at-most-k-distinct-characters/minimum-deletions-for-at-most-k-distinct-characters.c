#include <stdlib.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int minDeletion(char* s, int k) {
    int ans = 0;
    int alphabets[26] = {0};

    for(int i = 0; s[i] != '\0'; i++) {
        alphabets[s[i] - 'a']++;
    }

    qsort(alphabets, 26, sizeof(int), compare);

    for(int i = 25; i >= 0; i--) {
        if(alphabets[i] == 0) break;
        if(26 - i > k){
            ans += alphabets[i];
        }
    }
    return ans;
}