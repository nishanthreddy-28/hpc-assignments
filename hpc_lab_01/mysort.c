#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 18250

// Swap two integers
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort
void bubbleSort(int arr[], int n)
{
    int swapped;

    for (int i = 0; i < n - 1; i++)
    {
        swapped = 0;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }

        if (!swapped)
            break;
    }
}

// Partition function for Quick Sort
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Quick Sort
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Verify sorting
int isSorted(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        if (arr[i - 1] > arr[i])
            return 0;
    }
    return 1;
}

int main()
{
    int *bubbleArray = (int *)malloc(SIZE * sizeof(int));
    int *quickArray = (int *)malloc(SIZE * sizeof(int));

    if (bubbleArray == NULL || quickArray == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    srand(time(NULL));

    // Generate random temperature values
    for (int i = 0; i < SIZE; i++)
    {
        bubbleArray[i] = rand() % 100;
    }

    // Copy data for Quick Sort
    memcpy(quickArray, bubbleArray, SIZE * sizeof(int));

    clock_t start, end;
    double bubbleTime, quickTime;

    // Bubble Sort timing
    start = clock();
    bubbleSort(bubbleArray, SIZE);
    end = clock();

    bubbleTime = (double)(end - start) / CLOCKS_PER_SEC;

    // Quick Sort timing
    start = clock();
    quickSort(quickArray, 0, SIZE - 1);
    end = clock();

    quickTime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n=========================================\n");
    printf("      Sorting Performance Analysis\n");
    printf("=========================================\n\n");

    printf("Dataset Size      : %d\n\n", SIZE);

    printf("Bubble Sort Time  : %.6f seconds\n", bubbleTime);
    printf("Quick Sort Time   : %.6f seconds\n\n", quickTime);

    printf("Bubble Sort       : %s\n",
           isSorted(bubbleArray, SIZE) ? "PASS" : "FAIL");

    printf("Quick Sort        : %s\n\n",
           isSorted(quickArray, SIZE) ? "PASS" : "FAIL");

    if (bubbleTime > quickTime)
        printf("Result            : Quick Sort is faster.\n");
    else
        printf("Result            : Bubble Sort is faster.\n");

    printf("\n=========================================\n");

    free(bubbleArray);
    free(quickArray);

    return 0;
}