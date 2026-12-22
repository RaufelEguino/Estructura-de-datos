#include <iostream>
using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
};

class ColaLista {
private:
    Nodo* front;
    Nodo* rear;

public:
    ColaLista() : front(nullptr), rear(nullptr) {}

    ~ColaLista() {
        while (front != nullptr) {
            Nodo* temp = front;
            front = front->siguiente;
            delete temp;
        }
        rear = nullptr;
    }

    void encolar(int item) {
        Nodo* nuevo = new Nodo{item, nullptr};
        if (estaVacia()) {
            front = rear = nuevo;
        } else {
            rear->siguiente = nuevo;
            rear = nuevo;
        }
    }

    int desencolar() {
        if (estaVacia()) {
            cout << "Error: subdesbordamiento (la cola esta vacia)." << endl;
            return -1;
        }
        Nodo* temp = front;
        int valor = temp->dato;
        front = front->siguiente;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return valor;
    }

    void mostrar() {
        if (estaVacia()) {
            cout << "Cola vacia" << endl;
            return;
        }
        Nodo* actual = front;
        while (actual != nullptr) {
            cout << actual->dato;
            if (actual->siguiente != nullptr) {
                cout << " -> ";
            }
            actual = actual->siguiente;
        }
        cout << endl;
    }

    bool estaVacia() {
        return front == nullptr;
    }
};

int main() {
    ColaLista c;
    c.encolar(100);
    c.encolar(200);
    c.encolar(300);
    c.mostrar();
    cout << "Desencolado: " << c.desencolar() << endl;
    c.mostrar();
    return 0;
}