#include <iostream>
#include <string>
using namespace std;
 
// Nodo de la lista doblemente enlazada
struct Nodo {
    string clave;
    Nodo* anterior;
    Nodo* siguiente;
};
 
class Cache {
private:
    Nodo* cabeza;   // mas recientemente usado
    Nodo* cola;     // menos recientemente usado
    int capacidad;
    int tamano;
 
    // Quita un nodo de la lista sin borrarlo de memoria
    void desenlazar(Nodo* n) {
        if (n->anterior != NULL)
            n->anterior->siguiente = n->siguiente;
        else
            cabeza = n->siguiente;
 
        if (n->siguiente != NULL)
            n->siguiente->anterior = n->anterior;
        else
            cola = n->anterior;
 
        n->anterior = NULL;
        n->siguiente = NULL;
    }
 
    // Pone un nodo al inicio de la lista
    void moverACabeza(Nodo* n) {
        n->anterior = NULL;
        n->siguiente = cabeza;
        if (cabeza != NULL)
            cabeza->anterior = n;
        cabeza = n;
        if (cola == NULL)
            cola = n;
    }
 
    Nodo* buscar(string clave) {
        Nodo* actual = cabeza;
        while (actual != NULL) {
            if (actual->clave == clave)
                return actual;
            actual = actual->siguiente;
        }
        return NULL;
    }
 
public:
    Cache(int cap) {
        cabeza = NULL;
        cola = NULL;
        capacidad = cap;
        tamano = 0;
    }
 
    ~Cache() {
        Nodo* actual = cabeza;
        while (actual != NULL) {
            Nodo* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
    }
 
    // Inserta un elemento (si ya existe, solo lo sube a la cabeza)
    void insertar(string clave) {
        Nodo* existente = buscar(clave);
        if (existente != NULL) {
            desenlazar(existente);
            moverACabeza(existente);
            return;
        }
 
        Nodo* nuevo = new Nodo;
        nuevo->clave = clave;
        nuevo->anterior = NULL;
        nuevo->siguiente = NULL;
        moverACabeza(nuevo);
        tamano++;
 
        if (tamano > capacidad) {
            Nodo* victima = cola;
            desenlazar(victima);
            cout << "Se desaloja " << victima->clave << endl;
            delete victima;
            tamano--;
        }
    }
 
    // Consulta un elemento, si existe lo sube a la cabeza
    bool consultar(string clave) {
        Nodo* n = buscar(clave);
        if (n == NULL) {
            cout << "Consulta " << clave << ": no esta en cache" << endl;
            return false;
        }
        desenlazar(n);
        moverACabeza(n);
        cout << "Consulta " << clave << ": encontrado" << endl;
        return true;
    }
 
    void mostrar() {
        Nodo* actual = cabeza;
        cout << "[";
        while (actual != NULL) {
            cout << actual->clave;
            if (actual->siguiente != NULL)
                cout << " <-> ";
            actual = actual->siguiente;
        }
        cout << "]" << endl;
    }
};
 
int main() {
    Cache c(3);
 
    c.insertar("A");
    c.insertar("B");
    c.insertar("C");
    c.mostrar();      // [C <-> B <-> A]
 
    c.consultar("A");
    c.mostrar();      // [A <-> C <-> B]
 
    c.insertar("D");  // se desaloja B
    c.mostrar();      // [D <-> A <-> C]
 
    return 0;
}