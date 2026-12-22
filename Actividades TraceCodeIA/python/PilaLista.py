class Nodo:
    def __init__(self, dato: int):
        self.dato = dato        
        self.siguiente = None

class PilaLista:
    def __init__(self):
        self.top = None
    
    def push(self, item: int) -> None:
        nuevo_nodo = Nodo(item)
        nuevo_nodo.siguiente = self.top
        self.top = nuevo_nodo
    
    def pop(self) -> int:
        if self.is_empty():
            raise IndexError("Error: La pila está vacía. No se puede extraer elementos.")
        dato_extraido = self.top.dato
        self.top = self.top.siguiente
        return dato_extraido
    
    def peek(self) -> int:
        if self.is_empty():
            raise IndexError("Error: La pila está vacía. No hay elementos para consultar.")
        return self.top.dato

    def is_empty(self) -> bool:
        return self.top is None

    def display(self) -> None:
        if self.is_empty():
            print("Pila vacía: [None]")
            return
        actual = self.top
        elementos = []
        while actual is not None:
            elementos.append(str(actual.dato))
            actual = actual.siguiente
        print("Cima -> " + " -> ".join(elementos) + " -> None")

    if __name__ == '__main__':
        pila = PilaLista()
        
        print("¿La pila está vacía?:", pila.is_empty())

        print("\nInsertando elementos (10, 20, 30)...")
        pila.push(10)
        pila.push(20)
        pila.push(30)
        pila.display()

        print("\nConsultando la cima (peek):", pila.peek())

        print("\nExtrayendo elemento (pop):", pila.pop())
        pila.display()

        print("\nExtrayendo el resto de elementos:")
        print("Extraído:", pila.pop())
        print("Extraído:", pila.pop())
        pila.display()
        print("¿La pila está vacía?:", pila.is_empty())