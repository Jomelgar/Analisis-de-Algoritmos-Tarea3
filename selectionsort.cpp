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

void SelectionSort(int* arr, const int n){
    for (int i = 0; i < n - 1; i++){
        for (int j = i+1; j < n; j++){
            if (arr[j] < arr[i]){
                int temp = arr[j];
                arr[j] = arr[i];
                arr[i] = temp;
            }
        }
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
    SelectionSort(arr, n);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    if (n <= 100){
        std::cout << "\nArreglo Ordenado:\n";
        for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    }

    std::cout << "\nTiempo de SelectionSort: " << duration.count() << " ms\n";

    delete[] arr;
    return 0;
}
