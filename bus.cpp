#include <iostream>
#include <string>
using namespace std;

struct Bus {
    int busID;
    string route;
    int departureTime;
};

// -------- Merge Sort (by Bus ID) --------
void merge(Bus arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Bus L[n1], R[n2];

    for(int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for(int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while(i < n1 && j < n2) {
        if(L[i].busID <= R[j].busID) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(Bus arr[], int l, int r) {
    if(l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// -------- Quick Sort (by Departure Time) --------
int partition(Bus arr[], int low, int high) {
    int pivot = arr[high].departureTime;
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(arr[j].departureTime < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(Bus arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void display(Bus arr[], int n) {
    cout << "\nBus Details:\n";
    for(int i = 0; i < n; i++) {
        cout << arr[i].busID << " "
             << arr[i].route << " "
             << arr[i].departureTime << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of buses: ";
    cin >> n;

    Bus b[n];

    for(int i = 0; i < n; i++) {
        cout << "Enter BusID Route DepartureTime: ";
        cin >> b[i].busID >> b[i].route >> b[i].departureTime;
    }

    // Sort by Bus ID using Merge Sort
    mergeSort(b, 0, n - 1);
    cout << "\nSorted by Bus ID:\n";
    display(b, n);

    // Sort by Departure Time using Quick Sort
    quickSort(b, 0, n - 1);
    cout << "\nSorted by Departure Time:\n";
    display(b, n);

    return 0;
}
