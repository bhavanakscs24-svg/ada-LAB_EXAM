#include <stdio.h>
#include <time.h>

void swapInt(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swapFloat(float *a, float *b)
{
    float temp = *a;
    *a = *b;
    *b = temp;
}

// Sort items in descending order of ratio
void sortItems(int weight[], int value[], float ratio[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(ratio[j] < ratio[j + 1])
            {
                swapFloat(&ratio[j], &ratio[j + 1]);
                swapInt(&weight[j], &weight[j + 1]);
                swapInt(&value[j], &value[j + 1]);
            }
        }
    }
}

float fractionalKnapsack(int capacity, int weight[], int value[],
                         float ratio[], int n)
{
    float totalValue = 0.0;

    for(int i = 0; i < n; i++)
    {
        if(capacity >= weight[i])
        {
            totalValue += value[i];
            capacity -= weight[i];
        }
        else
        {
            totalValue += ratio[i] * capacity;
            break;
        }
    }

    return totalValue;
}

int main()
{
    int n, capacity;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int weight[n], value[n];
    float ratio[n];

    printf("Enter weights of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter values of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &value[i]);

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    clock_t start, end;
    start = clock();

    // Calculate value/weight ratio
    for(int i = 0; i < n; i++)
    {
        ratio[i] = (float)value[i] / weight[i];
    }

    // Sort according to ratio
    sortItems(weight, value, ratio, n);

    // Apply greedy approach
    float maxValue = fractionalKnapsack(capacity,
                                        weight,
                                        value,
                                        ratio,
                                        n);

    end = clock();

    double time_taken =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nMaximum value in Knapsack = %.2f\n",
           maxValue);

    printf("Execution time = %f seconds\n",
           time_taken);

    return 0;
}
