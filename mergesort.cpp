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

void MergeSort(int* arr, const int i,const int n){
    if( n-i <= 1) return;
    int mid = i+ (n-i)/2;
    MergeSort(arr, i, mid);
    MergeSort(arr, mid, n);

    int lado_izq = i;
    int lado_der = mid;

    while (lado_izq < lado_der && lado_der < n) {
        if (arr[lado_izq] <= arr[lado_der]) {
            lado_izq++; 
        } else {
            int temp = arr[lado_der];
            int k = lado_der;
            while (k > lado_izq) {
                arr[k] = arr[k - 1];
                k--;
            }
            arr[lado_izq] = temp;
            lado_izq++;
            lado_der++;
            mid++;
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
    MergeSort(arr, 0,n);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    if (n <= 100){
        std::cout << "\nArreglo Ordenado:\n";
        for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    }

    std::cout << "\nTiempo de MergeSort: " << duration.count() << " ms\n";

    delete[] arr;
    return 0;
}
