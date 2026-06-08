#include <stdio.h>
#include <time.h>

// Function to find maximum of two numbers
int max(int a, int b) {
    if (a > b)
        return a;
    else
        return b;
}

// Dynamic Programming Knapsack
int dynamic_knapsack(int n, int M, int W[], int P[]) {
    int table[n + 1][M + 1];

    // Initialize table
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= M; j++) {
            if (i == 0 || j == 0)
                table[i][j] = 0;
            else if (W[i] <= j)
                table[i][j] = max(table[i - 1][j],
                                  P[i] + table[i - 1][j - W[i]]);
            else
                table[i][j] = table[i - 1][j];
        }
    }

    return table[n][M];
}

int main() {
    int n, M;
    int W[100], P[100];

    printf("Enter the total number of items: ");
    scanf("%d", &n);

    printf("Enter the capacity of knapsack: ");
    scanf("%d", &M);

    // Using 1-based indexing
    W[0] = 0;
    P[0] = 0;

    printf("Enter the weights of items:\n");
    for (int i = 1; i <= n; i++) {
        printf("Weight of item %d: ", i);
        scanf("%d", &W[i]);
    }

    printf("Enter the profits of items:\n");
    for (int i = 1; i <= n; i++) {
        printf("Profit of item %d: ", i);
        scanf("%d", &P[i]);
    }

    // Start time
    clock_t start = clock();

    int profit = dynamic_knapsack(n, M, W, P);

    // End time
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Maximum profit = %d\n", profit);
    printf("Execution time = %f seconds\n", time_taken);

    return 0;
}
