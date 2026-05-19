#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int isMultipleOfSeven(int number);
void processMultipleOfSeven(int *array, int size, int *count, int *sum);

void clearInputBuffer() {
    while (getchar() != '\n');
}

int main() {
    int choice;
    srand(time(NULL));

    while (1) {
        printf("\n=================== Меню програми ===================\n");
        printf("1. Завдання 1: Одновимірний масив (Сума елементів, кратних 5)\n");
        printf("2. Завдання 2: Двовимірна матриця (Пошук стовпців з нулями)\n");
        printf("3. Завдання 3: Робота з функціями (Елементи, кратні 7)\n");
        printf("0. Вихід з програми\n");
        printf("------------------------------------------------------------------\n");
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[ПОМИЛКА]: Введіть числове значення від 0 до 3!\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                printf("\n--- Виконується Завдання 1 ---\n");
                int n, inputMode;

                printf("Введіть розмір одновимірного масиву n: ");
                while (scanf("%d", &n) != 1 || n <= 0) {
                    printf("[ПОМИЛКА]: Розмір масиву має бути цілим додатним числом! Спробуйте ще раз: ");
                    clearInputBuffer();
                }

                int *a = (int*)malloc(n * sizeof(int));
                if (a == NULL) {
                    printf("[КРИТИЧНА ПОМИЛКА]: Не вдалося виділити пам'ять!\n");
                    break;
                }

                printf("Оберіть спосіб заповнення масиву (1 - Вручну, 2 - Генерація випадкових чисел): ");
                while (scanf("%d", &inputMode) != 1 || (inputMode != 1 && inputMode != 2)) {
                    printf("[ПОМИЛКА]: Введіть 1 або 2: ");
                    clearInputBuffer();
                }

                if (inputMode == 1) {
                    printf("Введіть %d елементів масиву:\n", n);
                    for (int i = 0; i < n; i++) {
                        printf("a[%d] = ", i);
                        while (scanf("%d", &a[i]) != 1) {
                            printf("[ПОМИЛКА]: Будь ласка, введіть ціле число для a[%d] = ", i);
                            clearInputBuffer();
                        }
                    }
                } else {
                    for (int i = 0; i < n; i++) {
                        a[i] = rand() % 201 - 100; 
                    }
                    printf("\nЗгенерований масив успішно створено.\n");
                }

                printf("\nПоточний масив: [ ");
                for (int i = 0; i < n; i++) {
                    printf("%d ", a[i]);
                }
                printf("]\n");

                int sumOfFives = 0;
                int countOfFives = 0;
                
                printf("\nЕлементи, що кратні 5:\n");
                for (int i = 0; i < n; i++) {
                    if (a[i] % 5 == 0) {
                        printf("-> Елемент a[%d] = %d\n", i, a[i]);
                        sumOfFives += a[i];
                        countOfFives++;
                    }
                }

                printf("\nРезультат обчислень:\n");
                printf("Кількість елементів, кратних 5: %d\n", countOfFives);
                printf("Сума елементів, кратних 5: %d\n", sumOfFives);

                // Обов'язкове звільнення динамічної пам'яті
                free(a);
                printf("\nДинамічну пам'ять успішно звілено.\n");
                break;
            }

            case 2: {
                printf("\n--- Виконується Завдання 2 ---\n");
                int rows, cols;

                printf("Введіть кількість рядків матриці (n): ");
                while (scanf("%d", &rows) != 1 || rows <= 0) {
                    printf("[ПОМИЛКА]: Кількість рядків має бути більшою за 0! Спробуйте ще раз: ");
                    clearInputBuffer();
                }

                printf("Введіть кількість стовпців matrix (m): ");
                while (scanf("%d", &cols) != 1 || cols <= 0) {
                    printf("[ПОМИЛКА]: Кількість стовпців має бути більшою за 0! Спробуйте ще раз: ");
                    clearInputBuffer();
                }

                // Динамічне виділення пам'яті для матриці
                int **matrix = (int**)malloc(rows * sizeof(int*));
                if (matrix == NULL) {
                    printf("[КРИТИЧНА ПОМИЛКА]: Не вдалося виділити пам'ять під рядки матриці!\n");
                    break;
                }
                for (int i = 0; i < rows; i++) {
                    matrix[i] = (int*)malloc(cols * sizeof(int));
                    if (matrix[i] == NULL) {
                        printf("[КРИТИЧНА ПОМИЛКА]: Не вдалося виділити пам'ять під стовпці матриці!\n");
                        break;
                    }
                }

                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        matrix[i][j] = rand() % 201 - 100;
                    }
                }

                printf("\nЗгенерована матриця А (%dx%d):\n", rows, cols);
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        printf("%5d ", matrix[i][j]);
                    }
                    printf("\n");
                }

                printf("\nРезультати аналізу матриці:\n");
                int totalZeroCount = 0;

                for (int j = 0; j < cols; j++) {
                    int columnHasZero = 0;
                    int zeroInThisColumn = 0;

                    for (int i = 0; i < rows; i++) {
                        if (matrix[i][j] == 0) {
                            if (!columnHasZero) {
                                printf("--------------------------------------------------\n");
                                printf("Стовпець №%d містить нулі:\n", j + 1); 
                                columnHasZero = 1;
                            }
                            printf("  [Знайдено нуль]: елемент матриці з індексами [%d][%d]\n", i, j);
                            zeroInThisColumn++;
                            totalZeroCount++;
                        }
                    }

                    if (columnHasZero) {
                        printf("Всього нульових елементів у стовпці №%d: %d\n", j + 1, zeroInThisColumn);
                    }
                }
                printf("--------------------------------------------------\n");
                printf("Загальна кількість знайдених нульових елементів у всій матриці: %d\n", totalZeroCount);

                // Покрокове звільнення пам'яті матриці
                for (int i = 0; i < rows; i++) {
                    free(matrix[i]);
                }
                free(matrix);
                printf("\nДинамічну пам'ять матриці успішно звільнено.\n");
                break;
            }

            case 3: {
                printf("\n--- Виконується Завдання 3 ---\n");
                int size;

                printf("Введіть розмір одновимірного динамічного масиву: ");
                while (scanf("%d", &size) != 1 || size <= 0) {
                    printf("[ПОМИЛКА]: Розмір має бути цілим додатним числом! Спробуйте ще раз: ");
                    clearInputBuffer();
                }

                int *array = (int*)malloc(size * sizeof(int));
                if (array == NULL) {
                    printf("[КРИТИЧНА ПОМИЛКА]: Не вдалося виділити пам'ять!\n");
                    break;
                }

                for (int i = 0; i < size; i++) {
                    array[i] = rand() % 201 - 100;
                }

                printf("\nЗгенерований масив: [ ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", array[i]);
                }
                printf("]\n");

                printf("\nЕлементи, що кратні 7:\n");
                for (int i = 0; i < size; i++) {
                    if (isMultipleOfSeven(array[i])) {
                        printf("-> Елемент з індексом [%d] = %d\n", i, array[i]);
                    }
                }

                int countSevens = 0;
                int sumSevens = 0;

                // Виклик підпрограми для обробки масиву через вказівники
                processMultipleOfSeven(array, size, &countSevens, &sumSevens);

                printf("\nРезультат роботи:\n");
                printf("Кількість елементів, кратних 7: %d\n", countSevens);
                printf("Сума елементів, кратних 7: %d\n", sumSevens);

                free(array);
                printf("\nДинамічну пам'ять успішно звільнено.\n");
                break;
            }

            case 0:
                printf("\nДякую за використання програми! Вихід...\n");
                return 0;

            default:
                printf("\n[ПОМИЛКА]: Невірний вибір опції меню! Спробуйте ще раз.\n");
                break;
        }
    }

    return 0;
}

// 1-ша функція: перевіряє, чи кратне число семи (повертає 1 якщо так, 0 якщо ні)
int isMultipleOfSeven(int number) {
    if (number % 7 == 0) {
        return 1;
    }
    return 0;
}

// 2-га функція: обчислює показники масиву
void processMultipleOfSeven(int *array, int size, int *count, int *sum) {
    *count = 0;
    *sum = 0;
    for (int i = 0; i < size; i++) {
        if (isMultipleOfSeven(array[i])) {
            (*count)++;
            (*sum) += array[i];
        }
    }
}