class ColaArreglo:
    def __init__(self, maxsize=5):
        self.maxsize = maxsize
        self.queue = [None] * maxsize
        self.front = -1
        self.rear = -1

    def esta_vacia(self):
        return self.front == -1
    
    def esta_llena(self):
        return self.rear == self.maxsize - 1

    # Insertar elemento al final (rear) en O(1)
    def insertar(self, elemento):
        if self.esta_llena():
            print("Error: Desbordamiento (Overflow). La cola está llena.")
            return False
        
        if self.esta_vacia():
            self.front = 0
            self.rear = 0
        else:
            self.rear += 1

        self.queue[self.rear] = elemento
        print("Elemento insertado correctamente.")
        return True
    # Eliminar elemento del frente (front) en O(1)
    def eliminar(self):
        if self.esta_vacia():
            print("Error: Subdesbordamiento (Underflow). La cola está vacía.")
            return None
        
        elemento_eliminado = self.queue[self.front]
        self.queue[self.front] = None
                                                                
        if self.front == self.rear:
            # Se eliminó el último elemento; se reinicia la cola
            self.front = -1
            self.rear = -1
        else:
            self.front += 1

        print(f"Elemento eliminado: {elemento_eliminado}")
        return elemento_eliminado
    
    # Mostrar elementos activos desde front hasta rear
    def mostrar(self):
        if self.esta_vacia():
            print("Cola vacía.")
            return
                                                                                
        elementos = [str(self.queue[i]) for i in range(self.front, self.rear + 1)]
        print("Cola (FIFO):", " -> ".join(elementos))


if __name__ == "__main__":
    cola = ColaArreglo()
    cola.insertar(10)
    cola.insertar(20)
    cola.mostrar()
    cola.eliminar()
    cola.mostrar()