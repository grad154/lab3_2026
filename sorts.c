#include "sorts.h"
#include <stdlib.h>
#include <stdio.h>

// I-2 простейший алгоритм
void prostaya(int* arr, int n)
{
    if (arr == NULL || n <= 1) return;

    int i = 0;
    while (i < n - 1) {
        if (arr[i] > arr[i + 1]) {
            int tmp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = tmp;
            i = 0;
        } else {
            i++;
        }
    }
}

// I-3 обменная сортировка
void obmennaya(int* arr, int n)
{
    if (arr == NULL || n <= 1) return;

    for (int i = 1; i < n; i++) {
        for (int j = i; j > 0 && arr[j - 1] > arr[j]; j--) {
            int tmp = arr[j];
            arr[j] = arr[j - 1];
            arr[j - 1] = tmp;
        }
    }
}
