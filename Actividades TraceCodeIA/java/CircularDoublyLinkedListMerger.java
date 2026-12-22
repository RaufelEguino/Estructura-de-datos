class Node {
    int data;
    Node prev, next;
    Node(int data) { this.data = data; this.prev = this; this.next = this; }
}

public class CircularDoublyLinkedListMerger {
    public static Node breakCircular(Node ref) {
        if (ref == null) return null;
        Node curr = ref;
        do {
            if (curr.next.data < curr.data) {
                Node head = curr.next;
                curr.next = null;
                head.prev = null;
                return head;
            }
            curr = curr.next;
        } while (curr != ref);
        ref.prev.next = null;
        ref.prev = null;
        return ref;
    }

    public static Node merge(Node ref1, Node ref2) {
        if (ref1 == null) return ref2;
        if (ref2 == null) return ref1;
        Node h1 = breakCircular(ref1);
        Node h2 = breakCircular(ref2);
        Node dummy = new Node(0), tail = dummy;
        while (h1 != null && h2 != null) {
            if (h1.data <= h2.data) {
                tail.next = h1; h1.prev = tail; h1 = h1.next;
            } else {
                tail.next = h2; h2.prev = tail; h2 = h2.next;
            }
            tail = tail.next;
        }
        tail.next = (h1 != null) ? h1 : h2;
        if (tail.next != null) tail.next.prev = tail;
        Node newHead = dummy.next;
        newHead.prev = null;
        Node newTail = newHead;
        while (newTail.next != null) newTail = newTail.next;
        newTail.next = newHead;
        newHead.prev = newTail;
        return newHead;
    }
}