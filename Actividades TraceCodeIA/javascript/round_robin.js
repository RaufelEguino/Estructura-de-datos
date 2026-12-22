class Nodo {
    constructor(id, burstTime) {
        this.id = id;
        this.burstTime = burstTime;
        this.siguiente = null;
    }
}

class ListaCircular {
    constructor() {
        this.cabeza = null;
        this.cola = null;
        this.tamano = 0;
    }

    agregar(id, burstTime) {
        const nuevo = new Nodo(id, burstTime);
        if (!this.cabeza) {
            this.cabeza = nuevo;
            this.cola = nuevo;
            nuevo.siguiente = this.cabeza;
        } else {
            this.cola.siguiente = nuevo;
            this.cola = nuevo;
            this.cola.siguiente = this.cabeza;
        }
        this.tamano++;
    }

    simularRoundRobin(quantum) {
        if (!this.cabeza) return;

        let actual = this.cabeza;
        let anterior = this.cola;
        let turno = 1;

        console.log(`--- Inicio de Simulación (Quantum = ${quantum}ms) ---\n`);

        while (this.tamano > 0) {
            const ejecucion = Math.min(actual.burstTime, quantum);
            actual.burstTime -= ejecucion;

            console.log(`[Turno ${turno}] Proceso ${actual.id} ejecutó ${ejecucion}ms. Restante: ${actual.burstTime}ms.`);

            if (actual.burstTime === 0) {
                console.log(`  -> Proceso ${actual.id} ha finalizado y se elimina de la lista.`);
                this.tamano--;

                if (this.tamano === 0) {
                    this.cabeza = null;
                    this.cola = null;
                    break;
                }

                if (actual === this.cabeza) {
                    this.cabeza = actual.siguiente;
                }
                if (actual === this.cola) {
                    this.cola = anterior;
                }

                anterior.siguiente = actual.siguiente;
                actual = actual.siguiente;
            } else {
                anterior = actual;
                actual = actual.siguiente;
            }
            turno++;
        }

        console.log("\n--- Todos los procesos han sido completados ---");
    }
}

const lista = new ListaCircular();
lista.agregar("P1", 10);
lista.agregar("P2", 4);
lista.agregar("P3", 7);
lista.agregar("P4", 3);

const quantum = 2;
lista.simularRoundRobin(quantum);