#include <iostream>
#include <cstdlib> 
#include <ctime> 
using namespace std;

const int MAX = 1005; // batas maksimum array

// Cetak array
void printArray(int arr[], int n) { 
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

// Sequential Search
int sequentialSearch(int arr[], int n, int key, int &cmp, int &counter) {
    cmp = 0; 
    counter = 0;
    for (int i = 0; i < n; i++) {
        cmp++; // setiap perbandingan
        if (arr[i] == key) {
            counter++;
        }
    }

    if (counter > 0) {
        cout << "Angka " << key << " ditemukan sebanyak " << counter << " kali." << endl;
        return 1; // ditemukan
    } else {
        cout << "Angka " << key << " tidak ditemukan." << endl;
        return -1; // tidak ditemukan
    }
}

// Sequential Search dengan Sentinel
int sentinelSearch(int arr[], int n, int key, int &cmp) {
    cmp = 0;
    int last = arr[n-1]; 
    arr[n-1] = key; // pasang sentinel
    int i = 0;
    while (arr[i] != key) {
        cmp++;
        i++;
    }
    arr[n-1] = last; // kembalikan nilai asli
    if (i < n-1 || arr[n-1] == key) return i;
    return -1;
}

// Binary Search (array harus terurut)
int binarySearch(int arr[], int n, int key, int &cmp) {
    int l = 0, r = n-1;
    cmp = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        cmp++;
        if (arr[mid] == key) return mid;
        else if (arr[mid] < key) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

// Interpolation Search (array harus terurut)
int interpolationSearch(int arr[], int n, int key, int &cmp) {
    int low = 0, high = n-1;
    cmp = 0;
    while (low <= high && key >= arr[low] && key <= arr[high]) {
        if (low == high) {
            cmp++;
            if (arr[low] == key) return low;
            return -1;
        }
        int pos = low + ((double)(key - arr[low]) * (high - low) / (arr[high] - arr[low]));
        cmp++;
        if (arr[pos] == key) return pos;
        if (arr[pos] < key) low = pos + 1;
        else high = pos - 1;
    }
    return -1;
}

// Bubble Sort sederhana untuk Binary/Interpolation Search
void bubbleSort(int arr[], int n) {
    for (int i=0; i<n-1; i++) {
        for (int j=0; j<n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
            }
        }
    }
}

int main() {
    srand(time(0)); 
    int arr[MAX], n, key, pilihan, cmp, counter;

    cout << "==== PROGRAM PERCOBAAN SEARCHING ==\n";
    cout << "Masukkan jumlah elemen array: ";
    cin >> n;

    cout << "Ingin input manual (1) atau random (2)? ";
    int mode; 
    cin >> mode;
    if (mode == 1) {
        for (int i=0; i<n; i++) {
            cout << "Elemen ke-" << i << ": ";
            cin >> arr[i];
        }
    } else {
        for (int i=0; i<n; i++) {
            arr[i] = rand() % 1000; // nilai acak 0–999
        }
    } 

    cout << "\nArray: ";
    printArray(arr, n);

    cout << "\nMasukkan nilai yang ingin dicari: ";
    cin >> key;

    cout << "\nPilih metode pencarian:\n";
    cout << "1. Sequential Search\n";
    cout << "2. Sequential Search dengan Sentinel\n";
    cout << "3. Binary Search (array otomatis diurutkan)\n";
    cout << "4. Interpolation Search (array otomatis diurutkan)\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    int hasil = -1;
    if (pilihan == 1) {
        hasil = sequentialSearch(arr, n, key, cmp, counter);
    } else if (pilihan == 2) {
        hasil = sentinelSearch(arr, n, key, cmp);
    } else if (pilihan == 3) {
        bubbleSort(arr, n);
        cout << "Array setelah diurutkan: ";
        printArray(arr, n);
        hasil = binarySearch(arr, n, key, cmp);
    } else if (pilihan == 4) {
        bubbleSort(arr, n);
        cout << "Array setelah diurutkan: ";
        printArray(arr, n);
        hasil = interpolationSearch(arr, n, key, cmp);
    } else {
        cout << "Pilihan tidak valid!\n";
        return 0;
    }

    if (hasil != -1) {
        cout << "\nElemen ditemukan!!" << "\n";
    } else {
        cout << "\nElemen TIDAK ditemukan.\n";
    }
    cout << "Jumlah perbandingan: " << cmp << "\n";

    return 0;
}
