#include <stdlib.h>

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize,
               int** returnColumnSizes) {

    int capacity = 16;
    int count = 0;

    int** result = malloc(capacity * sizeof(int*));
    int* colSizes = malloc(capacity * sizeof(int));

    *returnSize = 0;
    *returnColumnSizes = colSizes;

    if (result == NULL || colSizes == NULL) {
        free(result);
        free(colSizes);
        *returnColumnSizes = NULL;
        return NULL;
    }

    qsort(nums, numsSize, sizeof(int), compare);

    for (int i = 0; i < numsSize - 2; i++) {

        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {

            long long sum = (long long)nums[i]
                          + nums[left] + nums[right];

            if (sum < 0) {
                left++;
            }
            else if (sum > 0) {
                right--;
            }
            else {
                if (count == capacity) {
                    int newCapacity = capacity * 2;

                    int** newResult =
                        malloc(newCapacity * sizeof(int*));

                    int* newSizes =
                        malloc(newCapacity * sizeof(int));

                    if (newResult == NULL || newSizes == NULL) {
                        free(newResult);
                        free(newSizes);
                        goto cleanup;
                    }

                    for (int k = 0; k < count; k++) {
                        newResult[k] = result[k];
                        newSizes[k] = colSizes[k];
                    }

                    free(result);
                    free(colSizes);

                    result = newResult;
                    colSizes = newSizes;
                    capacity = newCapacity;
                }

                result[count] = malloc(3 * sizeof(int));

                if (result[count] == NULL)
                    goto cleanup;

                result[count][0] = nums[i];
                result[count][1] = nums[left];
                result[count][2] = nums[right];

                colSizes[count] = 3;
                count++;

                left++;
                right--;

                while (left < right &&
                       nums[left] == nums[left - 1])
                    left++;

                while (left < right &&
                       nums[right] == nums[right + 1])
                    right--;
            }
        }
    }

    *returnSize = count;
    *returnColumnSizes = colSizes;

    return result;

cleanup:
    for (int k = 0; k < count; k++)
        free(result[k]);

    free(result);
    free(colSizes);

    *returnSize = 0;
    *returnColumnSizes = NULL;

    return NULL;
}