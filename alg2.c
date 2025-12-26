#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 49

// пузырек
void bubble(int arr[], int n) 
{
    for (int i = 0; i < n-1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j+1])
            {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
        }
    }
}

// подсчетом
void counting(int arr[], int n)
{
    // создаем массив подсчёта из 50 ячеек
    int count[MAX + 1] = {0};
    int i;

    for(i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    //начинаем перезаписывать изначальный массив 
    int index = 0;
    for (i = 0; i <= MAX; i++)
    {
        while(count[i] > 0)
        {
            arr[index] = i;
            index++;
            count[i]--;
        }
    }
}

//вывод массива
void printarr(int arr[], int n)
{
    printf("Массив : ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}


int main()
{
    int n;
    int choisesort;
    int choisefill;

    srand(time(NULL));

    printf("Введите длину массива: ");
    scanf("%d", &n);

    int arr[n];

    printf("Выберите алгоритм сортировки:\n");
    printf("1 – пузырьком\n");
    printf("2 – подсчётом\n");
    scanf("%d", &choisesort);

    printf("Выберите способ заполнения массива:\n");
    printf("1 – ввод с клавиатуры\n");
    printf("2 – генерация случайных чисел\n");
    printf("3 – чтение из файла\n");
    scanf("%d", &choisefill);

    //заполнение массива
    if (choisefill == 1) // с клавы
    {
        printf("Введите %d чисел через пробел\n", n);
        for (int i = 0; i < n; i++)
        {
            scanf("%d", &arr[i]);

        }
    }
    else if (choisefill == 2) // генерация
    {
        for (int i = 0; i < n; i++)
        {
            if (choisesort == 2)
            {
                arr[i] = rand() % (MAX + 1);
            }
            else
            {
                arr[i] = rand() % 100;
            }
        }
        printf("Сгенерирован массив случайных чисел.\n");
    }
    // файл
    else if (choisefill == 3)
    {
        char filename[100];
        printf("Введите имя файла: ");
        scanf("%s", filename);

        FILE *file = fopen(filename, "r");
        if (file == NULL)
        {
            printf("Не удалось открыть файл!\n");
            return 1;
        }
        for (int i = 0; i < n; i++)
        {
            if(fscanf(file, "%d", &arr[i]) != 1)
            {
                printf("Недостаточно чисел в файле!\n");
                fclose(file);
                return 1;
            }
        }
        fclose(file);
        printf("Массив считан из файла.\n");
    }
    else
    {
        printf("Неверный выбор способа заполнения массива.\n");
        return 1;
    }

    //вывод исходного массива
    printf("Исходный массив:\n");
    printarr(arr, n);

    //сотрировка
    if (choisesort == 1)
    {
        bubble(arr, n);
        printf("Массив после пузырьковой сортировки:\n");
    }
    else if (choisesort == 2)
    {
        counting(arr, n);
        printf("Массив после сортировки подсчётом:\n");
    }
    else
    {
        printf("Неверный выбор алгоритма сортировки.\n");
        return 1;
    }
    printarr(arr, n);
    return 0;
}

