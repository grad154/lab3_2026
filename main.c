#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "sorts.h" // Подключаем заголовочный файл с функциями сортировки

/// функция создает массив в памяти
int* sozdat_massiv(int razmer, int ot, int do_chisla)
{
    int* massiv = (int*)malloc(razmer * sizeof(int));
    if (massiv == NULL) {
        printf("ошибка память не выделилась\n");
        return NULL;
    }

    for (int k = 0; k < razmer; k++) {
        massiv[k] = ot + rand() % (do_chisla - ot + 1);
    }
    return massiv;
}

// копируем массив чтобы каждый раз сортировать чистый
void kopiya(int* otkuda, int* kuda, int razmer) {
    for (int i = 0; i < razmer; i++) {
        kuda[i] = otkuda[i];
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned int)time(NULL));

    int razmer;
    printf("введите размер массива: ");
    if (scanf("%d", &razmer) != 1 || razmer <= 0) {
        printf("ошибка размер неверный\n");
        return 1;
    }

    int* ishodniy = sozdat_massiv(razmer, -1000, 1000);
    if (ishodniy == NULL) return 1;

    int* dlya_testa = (int*)malloc(razmer * sizeof(int));
    if (dlya_testa == NULL) {
        printf("ошибка память не выделилась\n");
        free(ishodniy);
        return 1;
    }

    clock_t start, end;
    double vremya;

    printf("\nмассив на %d элементов создан\n", razmer);

    kopiya(ishodniy, dlya_testa, razmer);
    start = clock();
    prostaya(dlya_testa, razmer);
    end = clock();
    vremya = (double)(end - start) / CLOCKS_PER_SEC;
    printf("1 простая сортировка время: %f сек\n", vremya);

    kopiya(ishodniy, dlya_testa, razmer);
    start = clock();
    obmennaya(dlya_testa, razmer);
    end = clock();
    vremya = (double)(end - start) / CLOCKS_PER_SEC;
    printf("2 обменная сортировка время: %f сек\n", vremya);
   

    return 0;
}

