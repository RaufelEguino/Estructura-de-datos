#include <iostream>

struct Nodo {
    int dato;
    Nodo* siguiente;
};

class PilaLista {
private:
    Nodo* top;

public:
    PilaLista() : top(nullptr) {}

    ~PilaLista() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(int item) {
        Nodo* nuevoNodo = new Nodo();
        nuevoNodo->dato = item;
        nuevoNodo->siguiente = top;
        top = nuevoNodo;
    }

    int pop() {
        if (isEmpty()) {
            std::cout << "Error: Pila vacia (Underflow)\n";
            return -1;
        }
        Nodo* temp = top;
        int valor = temp->dato;
        top = top->siguiente;
        delete temp;
        return valor;
    }

    int peek() {
        if (isEmpty()) {
            std::cout << "Error: Pila vacia\n";
            return -1;
        }
        return top->dato;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void display() {
        if (isEmpty()) {
            std::cout << "Pila vacia.\n";
            return;
        }
        Nodo* actual = top;
        std::cout << "Pila (tope a fondo): ";
        while (actual != nullptr) {
            std::cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        std::cout << "\n";
    }
};

int main() {
    PilaLista pila;

    std::cout << "=== Demostracion TDA Pila Dinamica ===\n";
    std::cout << "Esta vacia? " << (pila.isEmpty() ? "Si" : "No") << "\n\n";

    std::cout << "Apilando elementos (10, 20, 30)...\n";
    pila.push(10);
    pila.push(20);
    pila.push(30);

    pila.display();

    std::cout << "Elemento en el tope (peek): " << pila.peek() << "\n";

    std::cout << "Desapilando un elemento (pop): " << pila.pop() << "\n";
    pila.display();

    std::cout << "Esta vacia ahora? " << (pila.isEmpty() ? "Si" : "No") << "\n";

    return 0;
}