class Nodo:

    def __init__(self, dato):
        self.dato = dato
        self.sig = None

class ListaCircularSimple:

    def __init__(self):
        self.tail = None

    def esta_vacia(self):
        return self.tail is None

    def insertar_inicio(self, dato):
        nuevo = Nodo(dato)
        if self.esta_vacia():
            self.tail = nuevo
            nuevo.sig = nuevo
        else:
            nuevo.sig = self.tail.sig
            self.tail.sig = (
                nuevo
            )

    def insertar_final(self, dato):
        nuevo = Nodo(dato)
        if self.esta_vacia():
            self.tail = nuevo
            nuevo.sig = nuevo
        else:
            nuevo.sig = self.tail.sig
            self.tail.sig = nuevo
            self.tail = nuevo

    def mostrar(self):
        if self.esta_vacia():
            print("Lista vacia")
            return

        elementos = []
        actual = self.tail.sig
        while True:
            elementos.append(str(actual.dato))
            actual = actual.sig
            if actual == self.tail.sig:
                break

        print(" -> ".join(elementos) + f" -> ({elementos[0]})")

    #Ejemplo de uso
    if __name__ == "__main__":
        lista = ListaCircularSimple()

        lista.insertar_final(30)
        lista.insertar_final(20)
        lista.insertar_final(
            10
        )

        lista = ListaCircularSimple()
        for val in [10, 20, 30]:
            lista.insertar_final(val)

        print("Lista inicial:")
        lista.mostrar()

        print("insertar al inicio (5):")
        lista.insertar_inicio(5)
        lista.mostrar()

        print("insertar al final (40):")
        lista.insertar_final(40)
        lista.mostrar()