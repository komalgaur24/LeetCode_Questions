/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    *returnSize = 0;
    int *ret = (int *)malloc(sizeof(int) * 100);
    int *tmp = (int *)calloc(100, sizeof(int));

    for (int i = 0; i < bulbsSize; i++){
        tmp[bulbs[i] - 1] ^= 1;
    }

    for (int i = 0; i < 100; i++){
        if (tmp[i]){
            ret[(*returnSize)++] = i + 1;
        }
    }

    free(tmp);
    return ret;
}