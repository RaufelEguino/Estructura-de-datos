public class NodosCirculares {
    static class Node {
        int data;
        Node next;

        Node(int data) {
            this.data = data;
            this.next = null;
        }
    }

    private Node head = null;
    private Node tail = null;

    public void append(int data) {
        Node newNode = new Node(data);
        if (head == null) {
            head = newNode;
            tail = newNode;
            tail.next = head;
        } else {
            tail.next = newNode;
            tail = newNode;
            tail.next = head;
        }
    }
    public void contarYRecorrer() {
        if (head == null) {
            System.out.println("Elemenos: (vacia) | Total de nodos: 0");
            return;
        }
        Node current = head;
        int count = 0;
        StringBuilder elementos = new StringBuilder();
        
        do {
            elementos.append(current.data).append(" ");
            count++;
            current = current.next;
        } while (current != head);

        System.out.println("Elementos: " + elementos.toString().trim() + " | Total de nodos: " + count);
    }
    public static void main(String[] args) {
        NodosCirculares lista = new NodosCirculares();
        lista.append(10);
        lista.append(20);
        lista.append(30);

        lista.contarYRecorrer();
    }
}