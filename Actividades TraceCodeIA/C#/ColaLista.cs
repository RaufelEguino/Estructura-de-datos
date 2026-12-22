using System;

public class ColaLista
{
    private class Nodo
    {
        public int Dato;
        public Nodo Siguiente;
        public Nodo(int dato) { Dato = dato; Siguiente = null; }
    }

    private Nodo front = null;
    private Nodo rear = null;

    public void Encolar(int item)
    {
        Nodo nuevo = new Nodo(item);

        if (rear == null)
        {
            front = nuevo;
            rear = nuevo;
        } else
        {
            rear.Siguiente = nuevo;
            rear = nuevo;
        }
    }

    public int Desencolar()
    {
        if (front == null)
        {
            Console.WriteLine("La cola está vacía (underflow).");
            return -1;
        }

        int valor = front.Dato;
        front = front.Siguiente;

        if (front == null)
        {
            rear = null;
        }

        return valor;
    }

    public void Mostrar()
    {
        if (front == null)
        {
            Console.WriteLine("Cola vacía");
            return;
        }

        Nodo actual = front;
        while (actual != null)
        {
            Console.Write(actual.Dato);
            if (actual.Siguiente != null)
            {
                Console.Write(" -> ");
            }
            actual = actual.Siguiente;
        }
        Console.WriteLine();
    }

    public static void Main(string[] args)
    {
        ColaLista c = new ColaLista();
        c.Encolar(100);
        c.Encolar(200);
        c.Mostrar();
        Console.WriteLine("Desencolado: " + c.Desencolar());
        c.Mostrar();
    }
}