#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "sorts.h" // Подключаем заголовочный файл с функциями сортировки

// функция создает массив в памяти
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

    kopiya(ishodniy, dlya_testa, razmer);
    start = clock();
    vstavkami(dlya_testa, razmer);
    end = clock();
    vremya = (double)(end - start) / CLOCKS_PER_SEC;
    printf("3 вставками сортировка время: %f сек\n", vremya);

    kopiya(ishodniy, dlya_testa, razmer);
    start = clock();
    vyborom(dlya_testa, razmer);
    end = clock();
    vremya = (double)(end - start) / CLOCKS_PER_SEC;
    printf("4 выбором сортировка время: %f сек\n", vremya);

    kopiya(ishodniy, dlya_testa, razmer);
    start = clock();
    sliyaniem(dlya_testa, razmer);
    end = clock();
    vremya = (double)(end - start) / CLOCKS_PER_SEC;
    printf("5 слиянием сортировка время: %f сек\n", vremya);

    free(ishodniy);
    free(dlya_testa);

    return 0;
}

/*
ТЕСТИРОВАНИЕ ПРОГРАММЫ

--- 1. Проверка корректности работы алгоритмов (на маленьких массивах) ---
Ввод: 5
Ожидаемый вывод: 5 строк с временем, массив отсортирован (проверяется в test.c).

Ввод: 1
Ожидаемый вывод: 5 строк с временем 0.000000 (массив из 1 элемента уже отсортирован).

--- 2. Проверка граничных случаев (размер массива) ---
Ввод: 0
Ожидаемый вывод: "ошибка размер неверный"

Ввод: -5
Ожидаемый вывод: "ошибка размер неверный"

Ввод: 10
Ожидаемый вывод: 5 строк с временем, сортировки работают.

--- 3. Проверка трудоемкости (замер времени на больших данных) ---
Ввод: 10000
Ожидаемый вывод:
1 простая сортировка время: > 0.1 сек (самая медленная)
2 обменная сортировка время: ~ 0.05 сек
3 вставками сортировка время: ~ 0.01 сек
4 выбором сортировка время: ~ 0.04 сек
5 слиянием сортировка время: < 0.005 сек (самая быстрая)

--- 4. Проверка некорректного ввода ---
Ввод: abc
Ожидаемый вывод: "ошибка размер неверный"

Ввод: 5.5
Ожидаемый вывод: "ошибка размер неверный" (считывается только 5, остаток игнорируется, или программа завершается)

--- 5. Проверка на переполнение размера (защита от дурака) ---
Ввод: 2147483647 (максимальный int)
Ожидаемый вывод: "ошибка память не выделилась" (если ОЗУ не хватит) 
ИЛИ программа начнет работу (если хватит), но это займет много времени.

--- 6. Проверка работы с памятью (визуально по коду) ---
В коде есть free(ishodniy) и free(dlya_testa) в конце main.
Утечек памяти нет.
*/
