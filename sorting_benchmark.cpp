#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <fstream>

using namespace std;

ofstream out("result.txt");

const int RUN = 32; // размер минимального подмассива для сортировки вставками

// Сортировка вставками для небольших массивов
void insertionSort(vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        int temp = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
}

// Функция слияния двух отсортированных подмассивов
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1);
    vector<int> R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];

    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    // Основной цикл слияния
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k] = L[i++];
        else
            arr[k] = R[j++];
        k++;
    }

    // Добавление оставшихся элементов
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

// Сортировка слиянием
void mergeSort(vector<int>& arr) {
    int n = arr.size();

    // Начинаем с подмассивов размером 1, затем 2, 4, 8 и т.д.
    for (int size = 1; size < n; size <<= 1) {
        for (int left = 0; left < n - size; left += size << 1) {
            int mid = left + size - 1;
            int right = min(left + (size << 1) - 1, n - 1);

            merge(arr, left, mid, right);
        }
    }
}

// Сортировка Timsort
void timSort(vector<int>& arr, int n) {
    // Сначала сортируем небольшие подмассивы вставками
    for (int i = 0; i < n; i += RUN) {
        insertionSort(arr, i, min((i + RUN - 1), (n - 1)));
    }

    // Затем объединяем подмассивы слиянием
    for (int size = RUN; size < n; size <<= 1) {
        for (int left = 0; left < n; left += size << 1) {
            int mid = min(n - 1, left + size - 1);
            int right = min((left + (size << 1) - 1), (n - 1));

            if (mid < right) {
                merge(arr, left, mid, right);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    cout << "Starting...\n";
    out << fixed << setprecision(4);

    // Тестируемые размеры массивов
    vector<int> sizes = {10, 100, 1000, 10000, 100000};
    // Количество независимых измерений для каждого размера
    int num = 1000;

    // Случайные наборы данных
    out << setw(10) << "Size" << setw(15)  << "MergeSort(ms)" << setw(15) << "Timsort(ms)" << '\n';
    for (auto size : sizes) {
        double mergeSortTime = 0.0;
        double timsortTime = 0.0;
        for (int i = 0; i < num; i++) {
            // Генерация набора данных
            vector<int> arr(size);
            for (int i = 0; i < size; i++) {
                arr[i] = rand() % 2001 - 1000;
            }
            vector<int> arrCopy = arr;
            // Замер вреемени для сортировки слиянием
            auto start = chrono::high_resolution_clock::now();
            mergeSort(arrCopy);
            auto end = chrono::high_resolution_clock::now();
            chrono::duration<double> duration = end - start;
            mergeSortTime += duration.count() * 1000;
            
            // Замер времени для Timsort
            start = chrono::high_resolution_clock::now();
            timSort(arr, size);
            end = chrono::high_resolution_clock::now();
            duration = end - start;
            timsortTime += duration.count() * 1000;
        }
        // Среднее время
        mergeSortTime /= num;
        timsortTime /= num;
        out << setw(10) << size << setw(15)  << mergeSortTime << setw(15) << timsortTime << '\n';
    }

    cout << "Done. Results in 'result.txt' file.\n";
    return 0;
}
