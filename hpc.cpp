#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// ------------------ UTILITY FUNCTION ------------------
void printArray(vector<int> &arr)
{
    for (int x : arr)
        cout << x << " ";
    cout << endl;
}

// ------------------ SEQUENTIAL BUBBLE SORT ------------------
void bubbleSortSequential(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// ------------------ PARALLEL BUBBLE SORT ------------------
void bubbleSortParallel(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        // Even phase
        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }

        // Odd phase
        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// ------------------ MERGE FUNCTION ------------------
void merge(vector<int> &arr, int left, int mid, int right)
{
    vector<int> temp(right - left + 1);

    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right)
    {
        if (arr[i] < arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    for (int p = 0; p < k; p++)
        arr[left + p] = temp[p];
}

// ------------------ SEQUENTIAL MERGE SORT ------------------
void mergeSortSequential(vector<int> &arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSortSequential(arr, left, mid);
    mergeSortSequential(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

// ------------------ PARALLEL MERGE SORT ------------------
void mergeSortParallel(vector<int> &arr, int left, int right)
{
    if (left >= right)
        return;

    // Small arrays are handled sequentially
    if (right - left < 1000)
    {
        mergeSortSequential(arr, left, right);
        return;
    }

    int mid = (left + right) / 2;

    #pragma omp task shared(arr)
    mergeSortParallel(arr, left, mid);

    #pragma omp task shared(arr)
    mergeSortParallel(arr, mid + 1, right);

    #pragma omp taskwait
    merge(arr, left, mid, right);
}

// ------------------ MAIN FUNCTION ------------------
int main()
{
    int n;

    cout << "Enter size of the array: ";
    cin >> n;

    vector<int> arr(n), arr1, arr2, arr3, arr4;

    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    // Copy original array into four arrays
    arr1 = arr2 = arr3 = arr4 = arr;

    double start, end;

    // -------- SEQUENTIAL BUBBLE SORT --------
    start = omp_get_wtime();
    bubbleSortSequential(arr1);
    end = omp_get_wtime();
    cout << "Sequential Bubble Sort Time: "
         << (end - start) << " sec\n";

    // -------- PARALLEL BUBBLE SORT --------
    start = omp_get_wtime();
    bubbleSortParallel(arr2);
    end = omp_get_wtime();
    cout << "Parallel Bubble Sort Time: "
         << (end - start) << " sec\n";

    // -------- SEQUENTIAL MERGE SORT --------
    start = omp_get_wtime();
    mergeSortSequential(arr3, 0, n - 1);
    end = omp_get_wtime();
    cout << "Sequential Merge Sort Time: "
         << (end - start) << " sec\n";

    // -------- PARALLEL MERGE SORT --------
    start = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp single
        mergeSortParallel(arr4, 0, n - 1);
    }

    end = omp_get_wtime();
    cout << "Parallel Merge Sort Time: "
         << (end - start) << " sec\n";

    // Display sorted arrays for small input sizes
    if (n <= 20)
    {
        cout << "Sorted Array (Bubble Sort Parallel): ";
        printArray(arr2);

        cout << "Sorted Array (Merge Sort Parallel): ";
        printArray(arr4);
    }

    return 0;
}