class Nodo {
    constructor(dato) {
        this.dato = dato;
        this.siguiente = null;
    }
}

class PilaLista {
    constructor() {
        this.top = null;
    }

    push(item) {
        const nuevoNodo = new Nodo(item);
        nuevoNodo.siguiente = this.top;
        this.top = nuevoNodo;
    }

    pop() {
        if (this.isEmpty()) {
            console.log("Error: Subdesbordamiento (Underflow). La pila esta vacia.");
            return null;
        }
        const datoRemovido = this.top.dato;
        this.top = this.top.siguiente;
        return datoRemovido;
    }

    peek() {
        if (this.isEmpty()) {
            console.log("La pila esta vacia.");
            return null;
        }
        return this.top.dato;
    }

    isEmpty() {
        return this.top === null;
    }

    display() {
        if (this.isEmpty()) {
            console.log("Pila vacia.");
            return;
        }
        let actual = this.top;
        let elementos = [];
        while (actual !== null) {
            elementos.push(actual.dato);
            actual = actual.siguiente;
        }
        console.log("Pila (TOP -> BOTTOM):", elementos.join(" -> "));
    }
}

const pila = new PilaLista();
console.log("¿La pila esta vacia?", pila.isEmpty());

pila.push(10);
pila.push(20);
pila.push(30);

pila.display();
console.log("Elemento en la cima:", pila.peek());

console.log("Elemento removido:", pila.pop());
pila.display();

console.log("¿La pila esta vacia?", pila.isEmpty());