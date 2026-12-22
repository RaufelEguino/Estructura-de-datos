public class PilaLista {
    private static class Nodo {
        int dato;
        Nodo siguiente;
        Nodo(int dato) { 
            this.dato = dato; 
            this.siguiente = null; 
        }
    }

    private Nodo top = null;

    public void push(int item) {
        Nodo nuevoNodo = new Nodo(item);
        nuevoNodo.siguiente = top;
        top = nuevoNodo;
    }

    public int pop() {
        if (isEmpty()) {
            System.out.println("Error: Pila vacia (Underflow)");
            return -1;
        }
        int valor = top.dato;
        top = top.siguiente;
        return valor;
    }

    public int peek() {
        if (isEmpty()) {
            System.out.println("Error: Pila vacia");
            return -1;
        }
        return top.dato;
    }

    public boolean isEmpty() {
        return top == null;
    }

    public void display() {
        if (isEmpty()) {
            System.out.println("Pila vacia.");
            return;
        }
        Nodo actual = top;
        System.out.print("Pila (tope a fondo): ");
        while (actual != null) {
            System.out.print(actual.dato + " ");
            actual = actual.siguiente;
        }
        System.out.println();
    }

    public static void main(String[] args) {
        PilaLista pila = new PilaLista();

        System.out.println("=== Demostracion TDA Pila Dinamica ===");
        System.out.println("Esta vacia? " + pila.isEmpty());

        System.out.println("\nApilando elementos (10, 20, 30)...");
        pila.push(10);
        pila.push(20);
        pila.push(30);

        pila.display();

        System.out.println("Elemento en el tope: " + pila.peek());

        System.out.println("Desapilando un elemento: " + pila.pop());
        pila.display();

        System.out.println("Esta vacia ahora? " + pila.isEmpty());
    }
}