public class elim_nodo {
    static class Node {
        int data;
        Node prev;
        Node next;

        public Node(int data) {
            this.data = data;
            this.prev = null;
            this.next = null;
        }
    }
    private Node head;
    private Node tail;
    
    public elim_nodo() {
        this.head = null;
        this.tail = null;
    }

    public void append(int data) {
        Node newNode = new Node(data);
        if (head == null) {
            head = newNode;
            tail = newNode;
        } else {
            tail.next = newNode;
            newNode.prev = tail;
            tail = newNode;
        }
    }
    
    public void printList() {
        if (head == null) {
            System.out.println("Lista vacia");
            return;
        }
        Node current = head;
        StringBuilder sb = new StringBuilder();
        while (current != null) {
            sb.append(current.data);
            if(current.next != null) { 
                sb.append(" <=> ");
            }
            current = current.next;
        }
        System.out.println(sb.toString());
    }

    public boolean deleteByValue(int value) {
        if (head == null) {
            System.out.println("La lista esta vacia. No se puede eliminar el valor " + value);
            return false;
        }

        Node current = head;

        while (current != null && current.data != value) {
            current = current.next;
        }
        if (current == null) {
            System.out.println("El valor " + value + " no existe en la lista");
            return false;
        }
        if (head == tail && head == current) {
            head = head.next;
            head.prev = null;
        }

        else if (current == tail) {
            tail = tail.prev;
            tail.next = null;
        }

        else if (current == tail) {
            tail = tail.prev;
            tail.next = null;
        }
        else {
            current.prev.next = current.next;
            current.next.prev = current.prev;
        }
        current.prev = null;
        current.next = null;

        System.out.println("Valor " + value + " eliminado exitosamente");
        return true;
    }

    public static void main(String[] args) {
        elim_nodo list = new elim_nodo();

        list.append(5);
        list.append(15);
        list.append(25);
        list.append(35);

        System.out.println("Lista inicial:");
        list.printList();

        System.out.println("\nEliminar valor 15:");
        list.deleteByValue(15);
        list.printList();

        System.out.println("\nEliminar la cabeza (5):");
        list.deleteByValue(5);
        list.printList();
        
        System.out.println("\nEliminar la cola (35):");
        list.deleteByValue(35);
        list.printList();
        
        System.out.println("\nEliminar el unico nodo restante (25):");
        list.deleteByValue(25);
        list.printList();

        System.out.println("\nIntentar eliminar un valor que no existe (100):");
        list.deleteByValue(100);
    }
    
}
