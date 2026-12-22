class PilaArreglo {
    constructor(maxSize = 100) {
        this.maxSize = maxSize;
        this.stack = new Array(maxSize);
        this.top = -1;
    }

    push(item) {
        if (this.isFull()) {
            throw new Error("Desbordamiento de pila (Stack Overflow)");
        }
        this.top++;
        this.stack[this.top] = item;
    }

    pop() {
        if (this.isEmpty()) {
            throw new Error("Subdesbordamiento de pila (Stack Underflow)");
        }
        const item = this.stack[this.top];
        this.stack[this.top] = undefined;
        this.top--;
        return item;
    }

    peek() {
        if (this.isEmpty()) {
            return null;
        }
        return this.stack[this.top];
    }

    isEmpty() {
        return this.top === -1;
    }

    isFull() {
        return this.top === this.maxSize - 1;
    }
}

const pila = new PilaArreglo(3);
console.log("¿Vacía?", pila.isEmpty());

pila.push("A");
pila.push("B");
pila.push("C");

console.log("Cima actual:", pila.peek());
console.log("¿Llena?", pila.isFull());

console.log("Pop:", pila.pop());
console.log("Nueva cima:", pila.peek());