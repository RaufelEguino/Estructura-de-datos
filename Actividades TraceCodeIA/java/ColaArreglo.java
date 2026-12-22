import java.util.Scanner;

public class ColaArreglo {
    private static final int MAXSIZE = 5;
    private int[] queue = new int[MAXSIZE];
    private int front = -1;
    private int rear = -1;

    public void insertar(int elemento) {
        if (rear == MAXSIZE - 1) {
            System.out.println("OVERFLOW: La cola está llena. No se puede insertar " + elemento);
            return;
        }
        if (front == -1) {
            front = 0;
        }
        rear++;
        queue[rear] = elemento;
        System.out.println("Insertado: " + elemento);
    }

    public int eliminar() {
        if (front == -1 || front > rear) {
            System.out.println("UNDERFLOW: La cola está vacía. No se puede eliminar.");
            return -1;
        }
        int eliminado = queue[front];
        System.out.println("Eliminado: " + eliminado);

        if (front == rear) {
            front = -1;
            rear = -1;
        } else {
            front++;
        }
        return eliminado;
    }

    public void mostrar() {
        if (front == -1 || front > rear) {
            System.out.println("La cola está vacía.");
            return;
        }
        System.out.print("Cola actual: ");
        for (int i = front; i <= rear; i++) {
            System.out.print(queue[i] + (i < rear ? " -> " : ""));
        }
        System.out.println();
    }

    public static void main(String[] args) {
        ColaArreglo cola = new ColaArreglo();
        cola.insertar(10);
        cola.insertar(20);
        cola.mostrar();
        cola.eliminar();
        cola.mostrar();
    }
}