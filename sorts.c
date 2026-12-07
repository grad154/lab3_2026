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


