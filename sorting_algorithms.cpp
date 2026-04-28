// Sorting Algorithms — Merge Sort, Quick Sort, Heap Sort
#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

//  MERGE SORT  — O(n log n) stable
void merge(vector<int>& arr, int l, int m, int r) {
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)left.size() && j < (int)right.size())
        arr[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < (int)left.size())  arr[k++] = left[i++];
    while (j < (int)right.size()) arr[k++] = right[j++];
}

void merge_sort(vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    merge_sort(arr, l, m);
    merge_sort(arr, m + 1, r);
    merge(arr, l, m, r);
}
//  QUICK SORT  — O(n log n) avg, O(n²) worst
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quick_sort(vector<int>& arr, int low, int high) {
    if (low >= high) return;
    int pi = partition(arr, low, high);
    quick_sort(arr, low, pi - 1);
    quick_sort(arr, pi + 1, high);
}

//  HEAP SORT  — O(n log n) in-place
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

void print(const vector<int>& v, const string& label) {
    cout << label << ": ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

// Benchmark helper
template <typename Func>
long long benchmark(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto end   = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    vector<int> base = {38, 27, 43, 3, 9, 82, 10, 1, 55, 17};

    // Merge Sort
    vector<int> a = base;
    long long t1 = benchmark([&]{ merge_sort(a, 0, a.size()-1); });
    print(a, "Merge Sort ");
    cout << "  Time: " << t1 << " µs\n";

    // Quick Sort
    vector<int> b = base;
    long long t2 = benchmark([&]{ quick_sort(b, 0, b.size()-1); });
    print(b, "Quick Sort ");
    cout << "  Time: " << t2 << " µs\n";

    // Heap Sort
    vector<int> c = base;
    long long t3 = benchmark([&]{ heap_sort(c); });
    print(c, "Heap Sort  ");
    cout << "  Time: " << t3 << " µs\n";

    return 0;
}
