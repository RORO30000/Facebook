#include <iostream>

using std::cout;
using std::cin;
using std::endl;

namespace Sorts {

    void swap(int &a, int &b) {
        int temp = a;
        a = b;
        b = temp;
    }

    // Bubble Sort
    void Bubble(int* data, int size) {
        for(int i = 0; i < size - 1; i++) {
            bool swapped = false;
            for(int j = 0; j < size - 1 - i; j++) {
                if(*(data + j) > *(data + j + 1)) {
                    swap(*(data + j), *(data + j + 1));
                    swapped = true;
                }
            }
            if(!swapped)
                break;
        }
    }

    // Selection Sort
    void Selection(int* data, int size) {
        for(int i = 0; i < size - 1; i++) {
            int min = i;
            for(int j = i + 1; j < size; j++) {
                if(*(data + j) < *(data + min))
                    min = j;
            }
            if(min != i)
                swap(*(data + i), *(data + min));
        }
    }

    // Insertion Sort
    void Insertion(int* data, int size) {
        for(int i = 1; i < size; i++) {
            int key = *(data + i);
            int j = i - 1;
            while(j >= 0 && *(data + j) > key) {
                *(data + j + 1) = *(data + j);
                j--;
            }
            *(data + j + 1) = key;
        }
    }

    // Cocktail Sort
    void Cocktail(int* data, int size) {
        bool swapped = true;
        int start = 0;
        int end = size - 1;
        while(swapped) {
            swapped = false;
            for(int i = start; i < end; i++) {
                if(*(data + i) > *(data + i + 1)) {
                    swap(*(data + i), *(data + i + 1));
                    swapped = true;
                }
            }
            if(!swapped)
                break;
            swapped = false;
            end--;
            for(int i = end - 1; i >= start; i--) {
                if(*(data + i) > *(data + i + 1)) {
                    swap(*(data + i), *(data + i + 1));
                    swapped = true;
                }
            }
            start++;
        }
    }

    // Shell Sort
    void Shell(int* data, int size) {
        for(int gap = size / 2; gap > 0; gap /= 2) {
            for(int i = gap; i < size; i++) {
                int temp = *(data + i);
                int j = i;
                while(j >= gap && *(data + j - gap) > temp) {
                    *(data + j) = *(data + j - gap);
                    j -= gap;
                }
                *(data + j) = temp;
            }
        }
    }

    // Quick Sort
    int Partition(int* data, int left, int right) {
        int pivot = *(data + right);
        int i = left - 1;
        for(int j = left; j < right; j++) {
            if(*(data + j) <= pivot) {
                i++;
                swap(*(data + i), *(data + j));
            }
        }
        swap(*(data + i + 1), *(data + right));
        return i + 1;
    }

    void Quick(int* data, int left, int right) {
        if(left < right) {
            int p = Partition(data, left, right);
            Quick(data, left, p - 1);
            Quick(data, p + 1, right);
        }
    }

    // Merge Sort
    void Merge(int* data, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        int* L = new int[n1];
        int* R = new int[n2];
        for(int i = 0; i < n1; i++)
            *(L + i) = *(data + left + i);

        for(int i = 0; i < n2; i++)
            *(R + i) = *(data + mid + 1 + i);
        int i = 0;
        int j = 0;
        int k = left;
        while(i < n1 && j < n2) {
            if(*(L + i) <= *(R + j))
                *(data + k++) = *(L + i++);
            else
                *(data + k++) = *(R + j++);
        }
        while(i < n1)
            *(data + k++) = *(L + i++);
        while(j < n2)
            *(data + k++) = *(R + j++);
        delete[] L;
        delete[] R;
    }

    void MergeSort(int* data, int left, int right) {
        if(left < right) {
            int mid = left + (right - left) / 2;
            MergeSort(data, left, mid);
            MergeSort(data, mid + 1, right);
            Merge(data, left, mid, right);
        }
    }
}

class Vector {
private:
    int* data;
    int size;

public:
    Vector(int _size) {
        size = _size;
        data = new int[size];
    }
    ~Vector() {
        delete[] data;
    }
    void input() {
        for(int i = 0; i < size; i++) {
            cout << "Elemento [" << i << "]: ";
            cin >> *(data + i);
        }
    }
    void print() {
        for(int i = 0; i < size; i++)
            cout << *(data + i) << " ";
        cout << endl;
    }
    int get(int pos) {
        return *(data + pos);
    }
    void set(int pos, int value) {
        *(data + pos) = value;
    }
    bool find(int value) {
        for(int i = 0; i < size; i++) {
            if(*(data + i) == value)
                return true;
        }
        return false;
    }
    void bubble() {
        Sorts::Bubble(data, size);
    }
    void selection() {
        Sorts::Selection(data, size);
    }
    void insertion() {
        Sorts::Insertion(data, size);
    }
    void cocktail() {
        Sorts::Cocktail(data, size);
    }
    void shell() {
        Sorts::Shell(data, size);
    }
    void quick() {
        Sorts::Quick(data, 0, size - 1);
    }
    void merge() {
        Sorts::MergeSort(data, 0, size - 1);
    }
};

int main() {
    int n;

    cout << "Tamaño: ";
    cin >> n;

    Vector V1(n);

    V1.input();

    cout << "\nVector original:\n";
    V1.print();

    // V1.bubble();
    // V1.selection();
    // V1.insertion();
    // V1.cocktail();
    // V1.shell();
    // V1.quick();
    V1.merge();

    cout << "\nVector ordenado:\n";
    V1.print();

    return 0;
}
