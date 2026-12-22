class PilaArreglo:
    def __init__(self, max_size: int = 100):
        self.max_size = max_size
        self.stack = [None] * max_size
        self.top = -1

    def push(self, item: int) -> None:
        if self.is_full():
            raise IndexError("Desbordamiento de pila (Stack Overflow)")
        self.top += 1
        self.stack[self.top] = item

    def pop(self) -> int:
        if self.is_empty():
            raise IndexError("subdesbordamiento de pila (Stack Underflow)")
        item = self.stack[self.top]
        self.stack[self.top] = None
        self.top -=1
        return item

    def peek(self) -> int:
        if self.is_empty():
            raise IndexError("La pila está vacía")
        return self.top == self.max_size - 1

    def is_empty(self) -> bool:
        return self.top == -1

    def is_full(self) -> bool:
        return self.top == self.max_size -1

if __name__ == '__main__':
    pila = PilaArreglo(max_size=3)
    print("¿Vacía?:", pila.is_empty())
    pila.push(10)
    pila.push(20)
    pila.push(30)
    print("¿Llena?:", pila.is_full())
    print("Elemento en la cima:", pila.peek())
    print("Elemento extraído:", pila.pop())
    print("Nuevo tope:", pila.peek())
    pila.push(40)
    print("Cima final:", pila.peek())