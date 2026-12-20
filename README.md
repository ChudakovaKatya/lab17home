# Домашнее задание 
## Вариант: 30. 

## Условие задачи
Дан динамический одномерный массив из `n` элементов. Написать функцию, которая формирует и возвращает новый динамический массив с помощью пошагового изменения размера памяти через `realloc` (без предварительного подсчёта итогового размера).

Функция принимает массив и два указателя на функции-предикаты: `start_cond` и `stop_cond`. Необходимо начать собирать элементы через `realloc` (с удвоением `capacity`), когда сработает `start_cond`, и завершить сбор (с финальным урезанием памяти), когда сработает `stop_cond`.

**Обязательные требования:**
- Использовать безопасный вызов `realloc` через временный указатель (с проверкой на `NULL`).
- В конце программы освободить всю выделенную динамическую память (`free`).
- Если подходящих элементов не найдено, функция должна возвращать `NULL` и размер `0`.

## 1. Алгоритм и блок схема
1. **Начало**
2. Установить русскую локаль (`setlocale`).
3. Запросить количество элементов `n`, проверить корректность ввода.
4. Выделить память под исходный динамический массив через `malloc` с проверкой на `NULL`.
5. Заполнить массив `n` целыми числами с клавиатуры.
6. Вызвать функцию `slice_array`, передав исходный массив, `n`, функции-предикаты `start_cond` и `stop_cond`, а также указатель на переменную размера результата.
7. В функции `slice_array`:
   - Проходить по исходному массиву.
   - Ожидать срабатывания `start_cond` для начала сбора.
   - При заполнении буфера удваивать `capacity` через безопасный `realloc` (через временный указатель).
   - При срабатывании `stop_cond` завершить сбор.
   - Если элементы не найдены — вернуть `NULL` и размер `0`.
   - Выполнить финальное урезание памяти до точного размера через `realloc`.
8. Вывести полученный срез в консоль.
9. Освободить память (`free`) для результирующего и исходного массивов.
10. **Конец**



### Блок-схема
 ![Блок-схема алгоритма](sch17.png) 
 ### Блок-схема функции slice_array
 ![Блок-схема функции](slicesch17.png) 


## 2 Реализация программы

```c
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef int (*cond_t)(int);

int *slice_array(const int *src, size_t n, cond_t start_cond, cond_t stop_cond, size_t *out_size);
int start_cond(int x);
int stop_cond(int x);

int main(void)
{
#ifdef _WIN32
    setlocale(LC_ALL, "Russian");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    size_t n = 0;

    printf("Введите количество элементов: ");
    if (scanf("%zu", &n) != 1 || n == 0)
    {
        printf("Некорректный размер\n");
        return 1;
    }

    int *src = malloc(n * sizeof(int));
    if (src == NULL)
    {
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    printf("Введите %zu элементов:\n", n);
    for (size_t i = 0; i < n; i++)
    {
        if (scanf("%d", &src[i]) != 1)
        {
            printf("Ошибка ввода\n");
            free(src);
            return 1;
        }
    }

    size_t out_size = 0;
    int *res = slice_array(src, n, start_cond, stop_cond, &out_size);

    if (res != NULL)
    {
        printf("Результат (%zu элементов): ", out_size);
        for (size_t i = 0; i < out_size; i++)
        {
            printf("%d ", res[i]);
        }
        printf("\n");
        free(res);
    }
    else
    {
        printf("Подходящих элементов не найдено (NULL, размер = %zu)\n", out_size);
    }

    free(src);
    return 0;
}

int *slice_array(const int *src, size_t n, cond_t start_cond, cond_t stop_cond, size_t *out_size)
{
    if (src == NULL || start_cond == NULL || stop_cond == NULL || out_size == NULL)
    {
        return NULL;
    }

    *out_size = 0;

    int *result = NULL;
    size_t capacity = 0;
    size_t size = 0;
    int collecting = 0;

    for (size_t i = 0; i < n; i++)
    {
        if (!collecting)
        {
            if (start_cond(src[i]))
            {
                collecting = 1;
            }
            else
            {
                continue;
            }
        }

        if (size == capacity)
        {
            size_t new_capacity = (capacity == 0) ? 1 : capacity * 2;

            int *tmp = realloc(result, new_capacity * sizeof(int));
            if (tmp == NULL)
            {
                free(result);
                *out_size = 0;
                return NULL;
            }
            result = tmp;
            capacity = new_capacity;
        }

        result[size++] = src[i];

        if (stop_cond(src[i]))
        {
            break;
        }
    }

    if (size == 0)
    {
        free(result);
        *out_size = 0;
        return NULL;
    }

    if (size < capacity)
    {
        int *tmp = realloc(result, size * sizeof(int));
        if (tmp != NULL)
        {
            result = tmp;
        }
    }

    *out_size = size;
    return result;
}

int start_cond(int x)
{
    return x > 0;
}

int stop_cond(int x)
{
    return x == 0;
}
```
## 3. Результаты работы программы  
 ![Результат работы](image.png)  

## 4.Информация о разработчике  
>Чудакова Екатерина бИЦТ-261
