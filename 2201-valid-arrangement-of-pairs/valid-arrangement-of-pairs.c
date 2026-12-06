/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
typedef struct {
    int key;
    int id;
    int used;
} HashEntry;

static int getId(HashEntry* table, int capacity,
                 int key, int* count) {
    unsigned int index =
        ((uint32_t)key * 2654435761u) & (capacity - 1);

    while (table[index].used) {
        if (table[index].key == key) {
            return table[index].id;
        }

        index = (index + 1) & (capacity - 1);
    }

    table[index].used = 1;
    table[index].key = key;
    table[index].id = (*count)++;

    return table[index].id;
}
int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    int n = pairsSize;
    int capacity = 1;

    while (capacity < 4 * n) {
        capacity <<= 1;
    }

    HashEntry* table = calloc(capacity, sizeof(HashEntry));

    int* values = malloc(2 * n * sizeof(int));
    int* head = malloc(2 * n * sizeof(int));
    int* degrees = calloc(2 * n, sizeof(int));
    int* to = malloc(n * sizeof(int));
    int* next = malloc(n * sizeof(int));

    for (int i = 0; i < 2 * n; i++) {
        head[i] = -1;
    }

    int count = 0;
    int start_node = 0;

    for (int i = 0; i < n; i++) {
        int start = getId(table, capacity, pairs[i][0], &count);
        int end = getId(table, capacity, pairs[i][1], &count);

        values[start] = pairs[i][0];
        values[end] = pairs[i][1];

        to[i] = end;
        next[i] = head[start];
        head[start] = i;

        degrees[start]++;
        degrees[end]--;

        if (i == 0) {
            start_node = start;
        }
    }

    for (int i = 0; i < count; i++) {
        if (degrees[i] == 1) {
            start_node = i;
            break;
        }
    }

    int** ans = malloc(n * sizeof(int*));
    *returnColumnSizes = malloc(n * sizeof(int));
    *returnSize = n;

    int* stack = malloc((n + 1) * sizeof(int));
    int top = 0;
    int index = n - 1;

    stack[top++] = start_node;

    while (top > 0) {
        int node = stack[top - 1];

        if (head[node] != -1) {
            int edge = head[node];
            head[node] = next[edge];

            stack[top++] = to[edge];
        } else {
            top--;

            if (top > 0) {
                ans[index] = malloc(2 * sizeof(int));

                ans[index][0] = values[stack[top - 1]];
                ans[index][1] = values[node];

                (*returnColumnSizes)[index] = 2;
                index--;
            }
        }
    }

    free(table);
    free(values);
    free(head);
    free(degrees);
    free(to);
    free(next);
    free(stack);

    return ans;
}