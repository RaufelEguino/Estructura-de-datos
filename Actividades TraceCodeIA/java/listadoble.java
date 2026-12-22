public class listadoble {

    public static class Nodo {
        int dato;
        Nodo siguiente;
        Nodo anterior;

        public Nodo(int dato) {
            this.dato = dato;
            this.siguiente = null;
            this.anterior = null;

        }
    }
    private Nodo cabeza;
    private Nodo cola;

    public listadoble() {
        this.cabeza = null;
        this.cola = null;
    }

    public void insertarOrdenado(int valor) {
        Nodo nuevoNodo = new Nodo(valor);

        if (cabeza == null) {
            cabeza = nuevoNodo;
            cola = nuevoNodo;
            return;
        }

        if (valor <= cabeza.dato) {
            nuevoNodo.siguiente = cabeza;
            cabeza.anterior = nuevoNodo;
            return;
        }

        if (valor >= cola.dato) {
            nuevoNodo.anterior = cola;
            cola.siguiente = nuevoNodo;
            cola = nuevoNodo;
            return;
        }

        Nodo actual = cabeza;
        while (actual != null && actual.dato < valor) {
            actual = actual.siguiente;
        }

        Nodo nodoAnterior = actual.anterior;

        nuevoNodo.siguiente = actual;
        nuevoNodo.anterior = nodoAnterior;
        nodoAnterior.siguiente = nuevoNodo;
        actual.anterior = nuevoNodo;
    }
    public void mostrarLista() {
        Nodo actual = cabeza;
        while (actual != null) {
            System.out.print(actual.dato);
            if (actual.siguiente != null) {
                System.out.print(" <=> ");
            }
            actual = actual.siguiente;
        }
        System.out.println();
    }

    public static void main(String[] args) {
        listadoble lista = new listadoble();

        lista.insertarOrdenado(10);
        lista.insertarOrdenado(30);
        lista.insertarOrdenado(50);

        System.out.print("Lista actual: ");
        lista.mostrarLista();

        System.out.print("Insertar 25: ");
        lista.insertarOrdenado(25);
        lista.mostrarLista();
    }
}
