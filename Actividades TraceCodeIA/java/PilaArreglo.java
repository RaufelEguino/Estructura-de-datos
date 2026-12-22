public public class PilaArreglo {
    private static final int MAX_SIZE = 100;
    private int[] stack = new int[MAX_SIZE];
    private int top = -1;

    public void push(int item) {
        if (isFull()) {
            System.out.println("Error: Stack Overflow. No se puede insertar " + item + ", la pila está llena.");
            return;
        }
        stack[++top] = item;
        System.out.println("Elemento insertado (push): " + item);
    }

    public int pop() {
        if (isEmpty()) {
            System.out.println("Error: Stack Underflow. La pila está vacía.");
            return -1;
        }
        int item = stack[top--];
        System.out.println("Elemento extraído (pop): " + item);
        return item;
    }

    public int peek() {
        if (isEmpty()) {
            System.out.println("La pila está vacía. No hay elemento en la cima (peek).");
            return -1;
        }
        return stack[top];
    }

    public boolean isEmpty() {
        return top == -1;
    }

    public boolean isFull() {
        return top == MAX_SIZE - 1;
    }

    public static void main(String[] args) {
        PilaArreglo pila = new PilaArreglo();

        System.out.println("=== 1. PRUEBA DE PILA VACÍA Y STACK UNDERFLOW ===");
        System.out.println("¿Está vacía?: " + pila.isEmpty());
        pila.peek();
        pila.pop();

        System.out.println("\n=== 2. PRUEBA DE INSERCIÓN (PUSH) Y CONSULTA (PEEK) ===");
        pila.push(10);
        pila.push(20);
        pila.push(30);
        System.out.println("Elemento en la cima (peek): " + pila.peek());
        System.out.println("¿Está vacía?: " + pila.isEmpty());

        System.out.println("\n=== 3. PRUEBA DE EXTRACCIÓN (POP) ===");
        pila.pop();
        System.out.println("Nueva cima después del pop (peek): " + pila.peek());

        System.out.println("\n=== 4. PRUEBA DE LLENADO Y STACK OVERFLOW ===");
        while (!pila.isFull()) {
            pila.push(99);
        }
        System.out.println("¿Está llena?: " + pila.isFull());
        pila.push(101);
    }
}