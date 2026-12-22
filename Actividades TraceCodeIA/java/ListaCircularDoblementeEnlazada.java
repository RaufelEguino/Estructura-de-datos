public class ListaCircularDoblementeEnlazada<T> {

    private static class Nodo<T> {
        T dato;
        Nodo<T> siguiente;
        Nodo<T> anterior;

        public Nodo(T dato) {
            this.dato = dato;
        }
    }
    private Nodo<T> cabeza;
    private Nodo<T> actual;
    private int tamano;

    public ListaCircularDoblementeEnlazada() {
        this.cabeza = null;
        this.actual = null;
        this.tamano = 0;
    }
    public void agregar(T dato) {
        Nodo<T> nuevo = new Nodo<>(dato);
        if (cabeza == null) {
            cabeza = nuevo;
            cabeza.siguiente = cabeza;
            cabeza.anterior = cabeza;
            actual = cabeza;
        } else {
            Nodo<T> cola = cabeza.anterior;
            cola.siguiente = nuevo;
            nuevo.siguiente = cabeza;
            cabeza.anterior = nuevo;
        }
        tamano++;
    }
    public void siguiente() {
        if (actual != null) {
            actual = actual.siguiente;
        }
    }
    public void anterior() {
        if (actual != null) {
            actual = actual.anterior;
        }
    }

    public T obtenerActual() {
        return actual != null ? actual.dato : null;
    }
    public static void main(String[] args) {
        ListaCircularDoblementeEnlazada<String> lista = new ListaCircularDoblementeEnlazada<>();
        lista.agregar("Elemento 1");
        lista.agregar("Elemento 2");
        lista.agregar("Elemento 3");

        System .out.println("posicion inicial: " + lista.obtenerActual());

        lista.anterior();
        System.out.println("Ir atras (desde El. 1): " + lista.obtenerActual());

        lista.anterior();
        System.out.println("Ir adelante (desde El. 3):" + lista.obtenerActual());
    }
}
