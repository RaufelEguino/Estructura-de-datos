#include <iostream>
#include <string>

using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
    Nodo(int val) : dato(val), siguiente(nullptr) {}
};

void agregarNodo(Nodo*& cabeza, int val) {
    Nodo* nuevo = new Nodo(val);
    if (cabeza == nullptr) {
        cabeza = nuevo;
        cabeza -> siguiente = cabeza;
    } else {
        Nodo* actual = cabeza;
        while (actual->siguiente != cabeza) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
        nuevo->siguiente = cabeza;
    }
}

void imprimirLista(Nodo* cabeza, string nombre) {
    if (!cabeza) return;
    Nodo* actual = cabeza;
    cout << nombre << ": ";
    do {
        cout << actual->dato <<" -> ";
        actual = actual->siguiente;
    } while (actual != cabeza);
    cout << "(" << cabeza->dato << ")\n";
}

void dividirListaCircular(Nodo* cabeza, Nodo** cabeza1, Nodo** cabeza2) {
    if (cabeza == nullptr || cabeza->siguiente == cabeza) return;

    Nodo* lento = cabeza;
    Nodo* rapido = cabeza;

    while (rapido->siguiente != cabeza && rapido->siguiente->siguiente != cabeza) {
        rapido = rapido->siguiente->siguiente;
        lento = lento->siguiente;
    }
    if (rapido->siguiente->siguiente == cabeza) {
        rapido = rapido->siguiente;
    }
    
    *cabeza2 = lento->siguiente;
    rapido->siguiente = *cabeza2;
    lento->siguiente = cabeza;
    *cabeza1 = cabeza;
}

int main() {
    Nodo* cabeza = nullptr;
    for (int i = 1; i <= 6; i++) {
        agregarNodo(cabeza, i);
    }

    cout <<"Lista inicial:\n";
    imprimirLista(cabeza, "Original");

    Nodo* mitad1 = nullptr;
    Nodo* mitad2 = nullptr;

    dividirListaCircular(cabeza, &mitad1, &mitad2);

    cout << "\nResultado:\n";
    imprimirLista(mitad1, "Mitad 1");
    imprimirLista(mitad2, "Mitad 2");

    return 0;
}