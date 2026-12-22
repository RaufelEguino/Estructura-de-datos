class Nodo {
    int valor;
    Nodo siguiente;

    public Nodo(int valor) {
        this.valor = valor;
        this.siguiente = null;
    }
}

public class listaenlazada {
    private Nodo head;

    public listaenlazada() {
        this.head = null;
    }

    public void agregar(int valor) {
        Nodo nuevoNodo = new Nodo(valor);
        if (this.head == null) {
            this.head = nuevoNodo;
            return;
        }
        Nodo actual = this.head;
        while (actual.siguiente != null) {
            actual = actual.siguiente;
        }
        actual.siguiente = nuevoNodo;
    }
    public void mostrar() {
        Nodo actual = this.head;
        if (actual == null) {
            System.out.println("Lista vacia");
            return;
        }
        StringBuilder sb = new StringBuilder();
        while (actual != null) {
            sb.append(actual.valor);
            if (actual.siguiente != null) {
                sb.append(" → ");
            }
            actual = actual.siguiente;
    }
    System.out.println(sb.toString());
}

public void eliminarPrimero(){
    if (this.head == null) {
        System.out.println("La lista está vacía");
        return;
    }
    this.head = this.head.siguiente;
}

public void eliminarUltimo(){
    if (this.head == null) {
        System.out.println("La lista está vacía");
        return;
    }
    if (this.head.siguiente == null){
        this.head = null;
        return;
    }

    Nodo actual = this.head;
    while (actual.siguiente.siguiente != null) {
        actual = actual.siguiente;
    }
    actual.siguiente = null;
}

public void elimarPorValor(int valor) {
    if (this.head.valor == valor) {
        System.out.println("la lista esta vacia");
        return;
    }
    if (this.head.valor == valor) {
        this.head = this.head.siguiente;
        return;
    }
    Nodo actual = this.head;
    while (actual.siguiente != null && actual.siguiente.valor != valor) {
        actual = actual.siguiente;
    }
    if (actual.siguiente == null) {
        System.out.println("El valor" + valor + " no se encuentra en la lista");
        return;
    }
    actual.siguiente = actual.siguiente.siguiente;
}

public static void main(String[] args) {
    listaenlazada lista = new listaenlazada();
    int[] valores = {10, 20, 30, 40};
    for (int v : valores) {
        lista.agregar(v);
    }

    System.out.println("Lista inicial:");
    lista.mostrar();

    System.out.println("\nEliminar valor 30:");
    lista.elimarPorValor(30);
    lista.mostrar();

    System.out.println("\nEliminar primer nodo:");
    lista.eliminarPrimero();
    lista.mostrar();

    System.out.println("\nEliminar ultimo nodo");
    lista.eliminarUltimo();
    lista.mostrar();

    }
}