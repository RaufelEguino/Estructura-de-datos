class ColaArreglo {
    constructor() {
        this.MAXSIZE = 5;
        this.queue = new Array(this.MAXSIZE).fill(null);
        this.front = -1;
        this.rear = -1;
    }

    insertar(elemento) {
        if (this.rear === this.MAXSIZE - 1) {
            console.log("OVERFLOW: La cola esta llena.");
            return false;
        }

        if (this.front === -1) {
            this.front = 0;
        }

        this.rear = this.rear + 1;
        this.queue[this.rear] = elemento;
        console.log("Elemento insertado correctamente.");
        return true;
    }

    eliminar() {
        if (this.front === -1 || this.front > this.rear) {
            console.log("UNDERFLOW: La cola esta vacia.");
            return null;
        }

        const eliminado = this.queue[this.front];
        this.queue[this.front] = null;

        if (this.front === this.rear) {
            this.front = -1;
            this.rear = -1;
        } else {
            this.front = this.front + 1;
        }

        return eliminado;
    }

    mostrar() {
        if (this.front === -1 || this.front > this.rear) {
            console.log("Cola vacia: []");
            return;
        }

        let salida = "[";
        for (let i = this.front; i <= this.rear; i++) {
            salida += this.queue[i];
            if (i < this.rear) {
                salida += ", ";
            }
        }
        salida += "]";
        console.log(salida);
    }
}

const c = new ColaArreglo();
c.insertar(10);
c.insertar(20);
c.mostrar();
c.eliminar();
c.mostrar();