#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


long long comparisons = 0;
long long swaps = 0;


void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    swaps++;
}


void bubble_sort(int arr[], int n) {
    swaps = 0;
    comparisons = 0;
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}


void insertion_sort(int arr[], int n) {
    swaps = 0;
    comparisons = 0;
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        comparisons++;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            swaps++; 
            j--;
            if (j >= 0) comparisons++;
        }
        arr[j + 1] = key;
        if (j + 1 != i) swaps++; 
    }
}


void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    

    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
        swaps++;
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
        swaps++;
    }
    

    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        swaps++;
        k++;
    }
    

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
        swaps++;
    }
    

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
        swaps++;
    }
    
    free(L);
    free(R);
}


void merge_sort_recursive(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        merge_sort_recursive(arr, left, mid);
        merge_sort_recursive(arr, mid + 1, right);
        
        merge(arr, left, mid, right);
    }
}


void merge_sort(int arr[], int n) {
    swaps = 0;
    comparisons = 0;
    merge_sort_recursive(arr, 0, n - 1);
}


int* generate_random_array(int n) {
    int *arr = (int*)malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; 
    }
    
    return arr;
}


int* copy_array(int original[], int n) {
    int *copy = (int*)malloc(n * sizeof(int));
    if (copy == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    
    memcpy(copy, original, n * sizeof(int));
    return copy;
}


int is_sorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}


void print_table_header() {
    printf("\n╔════════════╦══════════════════════════════╦══════════════════════════════╦══════════════════════════════╗\n");
    printf("║ %-10s ║ %-28s ║ %-28s ║ %-28s ║\n", "Размер", "Сортировка пузырьком", "Сортировка вставками", "Сортировка слиянием");
    printf("╠════════════╬══════════════════════════════╬══════════════════════════════╬══════════════════════════════╣\n");
}

void print_table_row(int size, double time_bubble, long long swaps_bubble, long long comp_bubble,
                    double time_insert, long long swaps_insert, long long comp_insert,
                    double time_merge, long long swaps_merge, long long comp_merge) {
    printf("║ %-10d ║ Время: %-8.6f с      ║ Время: %-8.6f с      ║ Время: %-8.6f с      ║\n", 
           size, time_bubble, time_insert, time_merge);
    printf("║            ║ Перестановки: %-12lld ║ Перестановки: %-12lld ║ Перестановки: %-12lld ║\n",
           swaps_bubble, swaps_insert, swaps_merge);
    printf("║            ║ Сравнения: %-14lld ║ Сравнения: %-14lld ║ Сравнения: %-14lld ║\n",
           comp_bubble, comp_insert, comp_merge);
    printf("╠════════════╬══════════════════════════════╬══════════════════════════════╬══════════════════════════════╣\n");
}

int main() {

    srand(time(NULL));
    

    int sizes[] = {10, 1000, 10000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("ЛАБОРАТОРНАЯ РАБОТА №4: АЛГОРИТМЫ СОРТИРОВКИ\n");
    printf("=============================================\n");
    
    print_table_header();
    
    for (int i = 0; i < num_sizes; i++) {
        int size = sizes[i];
        printf("\nГенерация массива размером %d...\n", size);
        

        int *original = generate_random_array(size);
        

        int *arr_bubble = copy_array(original, size);
        int *arr_insert = copy_array(original, size);
        int *arr_merge = copy_array(original, size);
        

        clock_t start, end;
        double time_bubble, time_insert, time_merge;
        

        long long swaps_bubble, comp_bubble;
        long long swaps_insert, comp_insert;
        long long swaps_merge, comp_merge;
        

        if (size <= 10000) { 
            start = clock();
            bubble_sort(arr_bubble, size);
            end = clock();
            time_bubble = ((double)(end - start)) / CLOCKS_PER_SEC;
            swaps_bubble = swaps;
            comp_bubble = comparisons;
            

            if (!is_sorted(arr_bubble, size)) {
                printf("Ошибка: массив не отсортирован после пузырьковой сортировки!\n");
            }
        } else {
            time_bubble = -1;
            swaps_bubble = -1;
            comp_bubble = -1;
        }
        

        if (size <= 10000) { 
            start = clock();
            insertion_sort(arr_insert, size);
            end = clock();
            time_insert = ((double)(end - start)) / CLOCKS_PER_SEC;
            swaps_insert = swaps;
            comp_insert = comparisons;
            
            if (!is_sorted(arr_insert, size)) {
                printf("Ошибка: массив не отсортирован после сортировки вставками!\n");
            }
        } else {
            time_insert = -1;
            swaps_insert = -1;
            comp_insert = -1;
        }

        start = clock();
        merge_sort(arr_merge, size);
        end = clock();
        time_merge = ((double)(end - start)) / CLOCKS_PER_SEC;
        swaps_merge = swaps;
        comp_merge = comparisons;
        
        if (!is_sorted(arr_merge, size)) {
            printf("Ошибка: массив не отсортирован после сортировки слиянием!\n");
        }
        

        print_table_row(size, time_bubble, swaps_bubble, comp_bubble,
                       time_insert, swaps_insert, comp_insert,
                       time_merge, swaps_merge, comp_merge);
        

        free(original);
        free(arr_bubble);
        free(arr_insert);
        free(arr_merge);
    }
    
    printf("╚════════════╩══════════════════════════════╩══════════════════════════════╩══════════════════════════════╝\n");
    
    printf("\nВЫВОДЫ:\n");
    printf("1. Сортировка пузырьком - самая медленная, сложность O(n²)\n");
    printf("2. Сортировка вставками - быстрее пузырьковой, также O(n²)\n");
    printf("3. Сортировка слиянием - самая эффективная для больших массивов, сложность O(n log n)\n");
    printf("4. Для массивов > 10000 элементов квадратичные сортировки нецелесообразны\n");
    
    return 0;
}