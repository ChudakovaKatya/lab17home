#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef int (*cond_t)(int);

int* slice_array(const int* src, size_t n, cond_t start_cond, cond_t stop_cond, size_t* out_size);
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

    int* src = malloc(n * sizeof(int));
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
    int* res = slice_array(src, n, start_cond, stop_cond, &out_size);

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

int* slice_array(const int* src, size_t n, cond_t start_cond, cond_t stop_cond, size_t* out_size)
{
    if (src == NULL || start_cond == NULL || stop_cond == NULL || out_size == NULL)
    {
        return NULL;
    }

    *out_size = 0;

    int* result = NULL;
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

            int* tmp = realloc(result, new_capacity * sizeof(int));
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
        int* tmp = realloc(result, size * sizeof(int));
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