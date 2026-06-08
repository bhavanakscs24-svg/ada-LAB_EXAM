#include <stdio.h>
#include <time.h>

int comparisons = 0;

// Merge function (core of Merge Sort)
void merge(int arr[], int low, int mid, int high) {
    int i = low, j = mid + 1, k = 0;

    int temp[100000];  // temporary array

    while (i <= mid && j <= high) {
        comparisons++;
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= high) {
        temp[k++] = arr[j++];
    }

    // Copy back to original array
    for (i = 0; i < k; i++) {
        arr[low + i] = temp[i];
    }
}

int main() {

    int arr[100000];

    int low, mid, high;

    printf("Enter low index: ");
    scanf("%d", &low);

    printf("Enter mid index: ");
    scanf("%d", &mid);

    printf("Enter high index: ");
    scanf("%d", &high);

    // Input first sorted half
    printf("\nEnter elements of FIRST half (sorted):\n");
    for (int i = low; i <= mid; i++) {
        scanf("%d", &arr[i]);
    }

    // Input second sorted half
    printf("\nEnter elements of SECOND half (sorted):\n");
    for (int i = mid + 1; i <= high; i++) {
        scanf("%d", &arr[i]);
    }

    clock_t start, end;

    comparisons = 0;

    start = clock();
    merge(arr, low, mid, high);
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Output merged array
    printf("\nMerged Array:\n");
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n\nTime Taken: %f seconds", time_taken);
    printf("\nNumber of Comparisons: %d", comparisons);

    int size = high - low + 1;
    printf("\nTime Complexity: O(%d)", size);

    return 0;
}
