#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include <chrono>
#include <utility>

void vec_write_random(std::vector<int32_t> &vec, size_t len);

void sort_insertion(int32_t arr[], int n);
void sort_radix(int32_t arr[], int n);
void sort_quick(int32_t arr[], int low, int high);
void sort_merge(int32_t arr[], int l, int r);

void time_measure(
    const char *title,
    const std::vector<int32_t> &vec,
    void (*fn)(int samples[], int length)
);

int main(int argc, const char **argv)
{
    constexpr int sample_lengths[] = {
        10, 20, 30, 40, 50, 60, 70, 80, 90, 100,
        200, 300, 400, 500, 600, 700, 800, 900, 1000,
        2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000,
        20000, 30000, 40000, 50000, 60000, 70000, 80000, 90000, 100000
    };
    std::vector<int> samples;

    for (int i = 0; i < 37; i++) {
        std::cout << "samples=" << sample_lengths[i] << std::endl;

        vec_write_random(samples, sample_lengths[i]);

        time_measure(
            "Merge Sort",
            samples,
            [](int samples[], int length) { sort_merge(samples, 0, length - 1); }
        );

        time_measure(
            "Quick Sort",
            samples,
            [](int samples[], int length) { sort_quick(samples, 0, length - 1); }
        );

        time_measure("Radix Sort", samples, sort_radix);
        time_measure("Insertion Sort", samples, sort_insertion);
    }

    return 0;
}

void vec_write_random(std::vector<int32_t> &vec, size_t len)
{
    srand(time(0));
    vec.clear();
    vec.reserve(len);
    for (int i = 0; i < len; i++) {
        vec.push_back(rand());
    }
}

void time_measure(
    const char *title,
    const std::vector<int32_t> &vec,
    void (*fn)(int samples[], int length)
) {
    auto start = std::chrono::high_resolution_clock::from_time_t(0);
    std::vector<int> vec_copy;
    double duration;

    vec_copy = vec;

    start = std::chrono::high_resolution_clock::now();
    fn(vec_copy.data(), vec_copy.size());
    duration = (std::chrono::high_resolution_clock::now() - start).count() / 1000000.0;

    std::cout << "\t" << title << ": ";
    if (duration > 300000) {
        std::cout << "time limit" << std::endl;
    } else {
        std::cout << std::fixed << std::setprecision(3) << duration << " ms" << std::endl;
    }
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    std::vector<int> L(arr + l, arr + l + n1);
    std::vector<int> R(arr + m + 1, arr + m + 1 + n2);

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void sort_merge(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        sort_merge(arr, l, m);
        sort_merge(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void sort_quick(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        sort_quick(arr, low, pi - 1);
        sort_quick(arr, pi + 1, high);
    }
}

int getMax(int arr[], int n) {
    int mx = abs(arr[0]);
    for (int i = 1; i < n; i++)
        if (abs(arr[i]) > mx) mx = abs(arr[i]);
    return mx;
}

void countingSort(int arr[], int n, int exp) {
    std::vector<int> output(n);
    std::vector<int> count(10, 0);
    for (int i = 0; i < n; i++)
        count[(abs(arr[i]) / exp) % 10]++;
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        output[count[(abs(arr[i]) / exp) % 10] - 1] = arr[i];
        count[(abs(arr[i]) / exp) % 10]--;
    }
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

void sort_radix(int arr[], int n) {
    int m = getMax(arr, n);
    for (int exp = 1; m / exp > 0; exp *= 10)
        countingSort(arr, n, exp);
}

void sort_insertion(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
