#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>

using namespace std;
using namespace std::chrono;

// --- Standard Quick Sort (Vulnerable to O(n^2)) ---
int partition(vector<int>& arr, int low, int high, long long &swaps) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
            swaps++;
        }
    }
    swap(arr[i + 1], arr[high]);
    swaps++;
    return (i + 1);
}

void standardQuickSort(vector<int>& arr, int low, int high, long long &swaps) {
    if (low < high) {
        int pi = partition(arr, low, high, swaps);
        standardQuickSort(arr, low, pi - 1, swaps);
        standardQuickSort(arr, pi + 1, high, swaps);
    }
}

// --- APSS (The Hybrid Solution) ---
void APSS_Sort(vector<int>& arr, long long &swaps) {
    int n = arr.size();
    // Phase 1: Shell Pre-Sort (Gap jumping)
    for (int gap = n / 2; gap > 1; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
                swaps++;
            }
            arr[j] = temp;
        }
    }
    // Phase 2: Quick Sort
    standardQuickSort(arr, 0, n - 1, swaps);
}

void printResult(string type, long long swaps, nanoseconds duration) {
    cout << type << " -> Swaps: " << swaps << " | Time: " << duration.count() << " ns" << endl;
}

int main() {
    // Test Case: Reverse Sorted Data (The "Quick Sort Killer")
    vector<int> reverseData = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10, 0};
    vector<int> dataCopy = reverseData;
    
    long long s1 = 0, s2 = 0;

    cout << "--- Testing on Reverse-Sorted Input (Size 11) ---" << endl;

    // Run Standard Quick Sort
    auto start1 = high_resolution_clock::now();
    standardQuickSort(reverseData, 0, reverseData.size() - 1, s1);
    auto stop1 = high_resolution_clock::now();
    printResult("Standard Quick Sort", s1, duration_cast<nanoseconds>(stop1 - start1));

    // Run APSS
    auto start2 = high_resolution_clock::now();
    APSS_Sort(dataCopy, s2);
    auto stop2 = high_resolution_clock::now();
    printResult("APSS Hybrid Sort   ", s2, duration_cast<nanoseconds>(stop2 - start2));

    return 0;
}