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

// I-4 сортировка вставками
void vstavkami(int* arr, int n)
{
    if (arr == NULL || n <= 1) return;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// I-5 сортировка выбором
void vyborom(int* arr, int n)
{
    if (arr == NULL || n <= 1) return;

    for (int i = n - 1; i > 0; i--) {
        int max_i = 0;

        for (int j = 1; j <= i; j++) {
            if (arr[j] > arr[max_i]) {
                max_i = j;
            }
        }

        int tmp = arr[i];
        arr[i] = arr[max_i];
        arr[max_i] = tmp;
    }
}

// I-6 вспомогательная функция для слияния двух частей
void sliyanie(int* arr, int* vspomogatelniy, int a, int c, int b)
{
    int i = a;
    int j = c + 1;
    int k = a;

    while (i <= c && j <= b) {
        if (arr[i] <= arr[j]) {
            vspomogatelniy[k] = arr[i];
            i++;
        } else {
            vspomogatelniy[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= c) {
        vspomogatelniy[k] = arr[i];
        i++;
        k++;
    }

    while (j <= b) {
        vspomogatelniy[k] = arr[j];
        j++;
        k++;
    }

    for (int x = a; x <= b; x++) {
        arr[x] = vspomogatelniy[x];
    }
}

// I-6 сортировка слиянием (рекурсивная)
void sort_sliyaniem_rekursiya(int* arr, int* vspomogatelniy, int left, int right)
{
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    sort_sliyaniem_rekursiya(arr, vspomogatelniy, left, mid);
    sort_sliyaniem_rekursiya(arr, vspomogatelniy, mid + 1, right);

    sliyanie(arr, vspomogatelniy, left, mid, right);
}

// I-6 обертка для сортировки слиянием
void sliyaniem(int* arr, int n)
{
    if (arr == NULL || n <= 1) return;

    int* vspomogatelniy = (int*)malloc(n * sizeof(int));
    if (vspomogatelniy == NULL) {
        printf("ошибка память не выделилась для слияния\n");
        return;
    }

    sort_sliyaniem_rekursiya(arr, vspomogatelniy, 0, n - 1);

    free(vspomogatelniy);
}
