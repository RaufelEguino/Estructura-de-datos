class Node:

    def __init__(self, data):
        self.data = data
        self.next = None
        self.prev = None

class DoublyLinkedList:

    def __init__(self):
        self.head = None 

        def append(self, data):
            new_node = Node(data)
            if not self.head:
                self.head = new_node
            else:
                curr = self.head
                while curr.next:
                    curr = curr.next
                curr.next = new_node
                new_node.prev = curr
            
        def reverse(self):
            curr = self.head
            temp = None
            while curr:
                temp = curr.prev
                curr.prev = curr.next
                curr.next = temp
                curr = curr.prev

            if temp:
                self.head = temp.prev

            def __str__(self):
                res = []
                curr = self.head
                while curr:
                    res.append(str(curr.data))
                    curr = curr.next
                    return " <=> ".join(res)

                    if __name__ == "__main__":
                        dll = DoublyLinkedList()
                        for val in [1, 2, 3, 4]:
                            dll.append(val)

                        print("Lista original:", dll)
                        dll.reverse()
                        print("Lista invertida:", dll)