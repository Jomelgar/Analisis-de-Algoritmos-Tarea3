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

void insertInTree(int* tree, int value, int index){
    tree[index] = value;
    int current = index;
    int parent = current / 2;

    while (parent >= 1 && tree[current] > tree[parent]){
        std::swap(tree[current], tree[parent]);
        current = parent;
        parent = current / 2;
    }
}

int takeOutTree(int* tree, int size){
    int root = tree[1];
    tree[1] = tree[size];
    int current = 1;
    int leftChild = current * 2;
    int rightChild = current * 2 + 1;

    while (leftChild <= size - 1){
        int largerChild = leftChild;
        if (rightChild <= size - 1 && tree[rightChild] > tree[leftChild]){
            largerChild = rightChild;
        }

        if (tree[current] < tree[largerChild]){
            std::swap(tree[current], tree[largerChild]);
            current = largerChild;
            leftChild = current * 2;
            rightChild = current * 2 + 1;
        } else {
            break;
        }
    }

    return root;
}

void HeapSort(int* arr, const int n){
    int * tree = new int[n + 1];
    
    for (int i = 0; i < n; i++)
    {
        insertInTree(tree, arr[i], i+1);
    }

    for (int i = 0; i < n; i++)
    {
        arr[n-i-1] = takeOutTree(tree,n-i+1);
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
    HeapSort(arr, n);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    if (n <= 100){
        std::cout << "\nArreglo Ordenado:\n";
        for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    }

    std::cout << "\nTiempo de HeapSort: " << duration.count() << " ms\n";

    delete[] arr;
    return 0;
}