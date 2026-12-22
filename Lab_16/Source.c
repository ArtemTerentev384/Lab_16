#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
void NumberOne();

void fill_random(double* ptr_arr, int size);
int put_elementsTwo(double* ptr_arr, int size);
int delete_k(double* ptr_arr, int size, int k);
double* insert(double* ptr_arr, int* size, int index, double num);
void NumberTwo();

double max3(double x, double y, double z);
double* create_random_array(int size);
void print_array(const char* name, double* arr, int size);
double* calc_d(double* a, int size_a, double* b, int size_b, double* c, int size_c, int* size_d);
void HomeWork();

int main() {
    setlocale(LC_ALL, "Russian");
    //NumberOne();
    //NumberTwo();
    HomeWork();

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("Введите элемент [%d]: ", i);
        scanf_s("%lf", &ptr_array[i]);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* result_array = (double*)malloc(size * sizeof(double));
    if (result_array == NULL) {
        puts("error");
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        result_array[i] = ptr_array[i] * ptr_array[i];
    }

    return result_array;
}

int put_elements(double* ptr_array, int size) {
    if (ptr_array == NULL) return -1;
    for (int i = 0; i < size; i++) {
        printf("%.2lf ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

void NumberOne() {
    double* ptr_array = NULL;
    double* new_array = NULL;
    int size;

    printf("Введите размер массива: ");
    if (scanf_s("%d", &size) != 1 || size <= 0) {
        puts("Ошибка ввода размера массива");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    printf("Заполнение исходного массива:\n");
    full_elements(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    new_array = calc_elements(ptr_array, size);
    if (new_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nПреобразованный массив:\n");
    put_elements(new_array, size);

    free(ptr_array);
    free(new_array);
}


void fill_random(double* ptr_arr, int size) {
    for (int i = 0; i < size; i++) {
        ptr_arr[i] = (rand() % 2001 - 1000) / 1000.0;
    }
}

int put_elementsTwo(double* ptr_arr, int size) {
    if (ptr_arr == NULL) return -1;
    for (int i = 0; i < size; i++) {
        printf("%.3lf ", ptr_arr[i]);
    }
    printf("\n");
    return 0;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}

double* insert(double* ptr_arr, int* size, int index, double num) {
    int size_n = (*size) + 1;
    if (ptr_arr == NULL) return NULL;

    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL) {
        puts("error realloc");
        return NULL;
    }
    ptr_arr = ptr_arr_n;

    for (int i = size_n - 1; i > index; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }

    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}

void NumberTwo() {
    srand((unsigned int)time(NULL));

    int size;
    printf("Введите размер массива: ");
    if (scanf_s("%d", &size) != 1 || size <= 0) {
        puts("Ошибка ввода размера");
        return -1;
    }

    double* ptr_arr = (double*)malloc(size * sizeof(double));
    if (ptr_arr == NULL) {
        puts("error");
        return -1;
    }

    fill_random(ptr_arr, size);

    printf("\nИсходный массив (случайные числа от -1 до 1):\n");
    put_elements(ptr_arr, size);

    int k;
    printf("\n[2.1] Введите индекс элемента для удаления (от 0 до %d): ", size - 1);
    scanf_s("%d", &k);

    if (k >= 0 && k < size) {
        size = delete_k(ptr_arr, size, k);
        ptr_arr = (double*)realloc(ptr_arr, size * sizeof(double));

        printf("Массив после удаления:\n");
        put_elements(ptr_arr, size);
    }
    else {
        printf("Некорректный индекс!\n");
    }

    int insert_index = rand() % (size + 1); 
    printf("\n[2.2] Вставка числа -999 в случайную позицию (индекс %d):\n", insert_index);

    ptr_arr = insert(ptr_arr, &size, insert_index, -999.0);
    if (ptr_arr == NULL) {
        puts("error");
        return -1;
    }

    printf("Массив после вставки:\n");
    put_elements(ptr_arr, size);

    free(ptr_arr);
}


double max3(double x, double y, double z) {
    double m = x;
    if (y > m) m = y;
    if (z > m) m = z;
    return m;
}

double* create_random_array(int size) {
    double* arr = (double*)malloc(size * sizeof(double));
    if (arr == NULL) {
        puts("error memory");
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        arr[i] = (rand() % 10000) / 100.0;
    }
    return arr;
}

void print_array(const char* name, double* arr, int size) {
    printf("Массив %s (размер %d):\n", name, size);
    for (int i = 0; i < size; i++) {
        printf("%.2lf ", arr[i]);
    }
    printf("\n\n");
}

double* calc_d(double* a, int size_a, double* b, int size_b, double* c, int size_c, int* size_d) {

    int limit = size_a;
    if (size_b - 1 < limit) limit = size_b - 1;
    if (size_c < limit) limit = size_c;

    if (limit <= 1) {
        *size_d = 0;
        return NULL;
    }

    int n = limit - 1;
    *size_d = n;

    double* d = (double*)malloc(n * sizeof(double));
    if (d == NULL) {
        puts("error memory");
        return NULL;
    }

    for (int i = 1; i <= n; i++) {
        d[i - 1] = max3(c[i - 1], a[i], b[i + 1]);
    }

    return d;
}

void HomeWork() {
    srand((unsigned int)time(NULL));

    int size_a = 10 + rand() % 41;
    int size_b = 10 + rand() % 41;
    int size_c = 10 + rand() % 41;

    double* a = create_random_array(size_a);
    double* b = create_random_array(size_b);
    double* c = create_random_array(size_c);

    if (a == NULL || b == NULL || c == NULL) {
        free(a); 
        free(b); 
        free(c);
        return -1;
    }

    int size_d = 0;
    double* d = calc_d(a, size_a, b, size_b, c, size_c, &size_d);

    print_array("A", a, size_a);
    print_array("B", b, size_b);
    print_array("C", c, size_c);

    if (d != NULL) {
        print_array("D", d, size_d);
    }
    else {
        printf("Массив D не может быть сформирован.\n");
    }

    free(a);
    free(b);
    free(c);
    free(d);
}