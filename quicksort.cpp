#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

int* Array(const int n){
    int* array = new int[n];
    for (int i = 0; i < n; i++){
        array[i] = rand() % 100;
    }
    return array;
}

int partitionQS(int* arr, int low, int high){
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++){
        if (arr[j] < pivot){
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void QuickSort(int* arr, int low, int high){
    if (low < high){
        int p = partitionQS(arr, low, high);
        QuickSort(arr, low, p - 1);
        QuickSort(arr, p + 1, high);
    }
}

int main(int argc, char* argv[]){
    if (argc < 2){
        std::cout << "Uso: " << argv[0] << " <tamano_del_arreglo>\n";
        return 1;
    }

    int n = std::atoi(argv[1]);

    std::cout << "Generando arreglo de tamaño: " << n << "\n";

    srand(time(0));

    int* arr = Array(n);

    // *** NO IMPRIMIR ARREGLO SI ES MUY GRANDE ***
    if (n <= 100){
        std::cout << "Arreglo Desordenado:\n";
        for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    }

    auto start = std::chrono::high_resolution_clock::now();
    QuickSort(arr, 0, n - 1);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    if (n <= 100){
        std::cout << "\nArreglo Ordenado:\n";
        for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    }

    std::cout << "\nTiempo de QuickSort: " << duration.count() << " ms\n";

    delete[] arr;
    return 0;
}
