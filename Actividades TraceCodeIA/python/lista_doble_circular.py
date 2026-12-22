class Nodo:
    def __init__(self, dato):
        self.dato = dato
        self.siguiente = None
        self.anterior = None

class ListaDobleCircular:
    def __init__(self):
        self.cabeza = None

    def esta__vacia(self):
        return self.cabeza is None

    def insertar_final(self, dato):
        nuevo_nodo = Nodo(dato)
        if self.esta_vacia():
            self.cabeza = nuevo_nodo
            self.cabeza.siguiente = self.cabeza
            self.cabeza.anterior = self.cabeza
        else:
            tail = self.cabeza.anterior
            tail.siguiente = nuevo_nodo
            nuevo_nodo.siguiente = self.cabeza
            self.cabeza.anterior = nuevo_nodo

        def insertar_antes(self, referencia, nuevo) :
            if self.esta_vacia():
                return False

            actual = self.cabeza
            encontrado = false 
            while True:
                if actual.dato == referencia:
                    encontrado = True
                    break
                actual = actual.siguiente
                if actual == self.cabeza:
                    break

            if not encontrado:
                return False

            nuevo_nodo = Nodo(nuevo)
            nodo_anterior = actual.anterior

            nodo_anterior.siguiente = nuevo_nodo
            nuevo_nodo.anterior = nodo_anterior
            nuevo_nodo.siguiente = actual
            actual.anterior = nuevo_nodo

            if actual == self.cabeza:
                self.cabeza = nuevo_nodo
                return False

            actual = self.cabeza
            encontrado = False

            while True:
                if actual.dato == referencia:
                    encontrado = True
                    break 
                actual = actual.siguiente
                if actual == self.cabeza:
                    break

            if not encontrado:
                return False

            nuevo_nodo = Nodo(nuevo)
            nodo_siguiente = actual.siguiente

            actual.siguiente = nuevo_nodo
            nuevo_nodo.anterior = actual
            nuevo_nodo.siguiente = nodo_siguiente
            nodo_siguiente.anterior = nuevo_nodo

            return True

        def mostrar(self):
            if self.esta_vacia():
                print("Lista vacia")
                return
            actual = self.cabeza
            resultado = []
            while True:
                resultado.append(str(actual.dato))
                actual = actual.siguiente
                if actual == self.cabeza:
                    break
                print(" <=> ".join(resultado) + f" <=> (self{self.cabeza.dato})")

    if __name__ == "__main__":
        lista = ListaDobleCircular()
        for val in ["A", "B", "C"]:
            lista.insertar_final(val)

        print("Lista inicial:")
        lista.mostrar()

        lista.insertar_antes("B", "X")
        print("Despues de insertar_antes ('B', 'X'):")
        lista,mostrar()