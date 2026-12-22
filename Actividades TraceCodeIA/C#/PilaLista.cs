using System;

public class PilaLista
{
    private class Nodo
    {
        public int Dato { get; set; }
        public Nodo Siguiente { get; set; }
        public Nodo(int dato) { Dato = dato; Siguiente = null; }
    }

    private Nodo top = null;

    public void Push(int item)
    {
        Nodo nuevo = new Nodo(item);
        nuevo.Siguiente = top;
        top = nuevo;
    }

    public int Pop()
    {
        if (IsEmpty())
        {
            Console.WriteLine("Pila vacia");
            return -1;
        }
        int dato = top.Dato;
        top = top.Siguiente;
        return dato;
    }

    public int Peek()
    {
        if (IsEmpty())
        {
            Console.WriteLine("Pila vacia");
            return -1;
        }
        return top.Dato;
    }

    public bool IsEmpty() => top == null;

    public void Display()
    {
                Nodo actual = top;
        Console.Write("Top -> ");
        while (actual != null)
        {
            Console.Write(actual.Dato + " -> ");
            actual = actual.Siguiente;
        }
        Console.WriteLine("Null");
    }

    public static void Main()
    {
        PilaLista pila = new PilaLista();
        pila.Push(10);
        pila.Push(20);
        pila.Push(30);
        pila.Display();
        Console.WriteLine("Peek: " + pila.Peek());
        Console.WriteLine("Pop: " + pila.Pop());
        pila.Display();
        Console.WriteLine("Vacia? " + pila.IsEmpty());
    }
}