#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "sorts.h" // Подключаем заголовочный файл с функциями сортировки

// функция создает массив в памяти
int* sozdat_massiv(int razmer, int ot, int do_chisla) { ... }
void kopiya(int* otkuda, int* kuda, int razmer) { ... }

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

   

    return 0;
}

