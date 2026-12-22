using System;
using System.ComponentModel.DataAnnotations.Schema;
using System.Diagnostics;
using ListaDobleEjemplo;

namespace ListaDobleEjemplo
{
    public class NodoDoble<T>
    {
        public T Dato { get; set; }
        public NodoDoble<T> Siguiente { get; set; }
        public NodoDoble<T> Anterior { get; set; }

        public NodoDoble(T dato)
        {
            Dato = dato;
            Siguiente = null;
            Anterior = null;
        }
    }
    public class ListaDoble<T>
    {
        private NodoDoble<T> cabeza;
        private NodoDoble<T> cola;

        public ListaDoble()
        {
            cabeza = null;
            cola = null;
        }
        public void InsertarAlFinal(T dato)
        {
            NodoDoble<T> nuevoNodo = new NodoDoble<T>(dato);

            if(cabeza == null)
            {
                cabeza = nuevoNodo;
                cola = nuevoNodo;
            }
            else
            {
                cola.Siguiente = nuevoNodo;
                nuevoNodo.Anterior = cola;
                cola = nuevoNodo;
            }
        }
        {
            if (cabeza == null)
            {
                Console.WriteLine("La lista esta vacia.");
                return;
            }

            NodoDoble<T> actual = cabeza;
            string resultado = "";

            while (actual != null)
            {
                resultado += actual.Dato;
                if (actual.Siguiente != null)
                {
                    resultado += " <=> ";
                }
                actual = actual.Siguiente;
            }
            Console.WriteLine("Recorrido directo: " + resultado);
        }

        public void ImprimirHaciaAtras()
{
    if (cola == null)
    {
        Console.WriteLine("La lista esta vacia");
        return;
    }
    NodoDoble<T> actual = cola;
    string resultado = "";

    while (actual != null)
    {
        resultado += actual.Dato;
        if (actual.Anterior != null)
        {
            resultado += " <=> ";
        }
        actual = actual.Anterior;
    }

    Console.WriteLine("Recorrido inverso: " + resultado);
}
    }

class program
{
    static void Main(string[] args)
    {
        ListaDoble<int> lista = new ListaDoble<int>();

        lista.InsertarAlFinal(10);
        lista.InsertarAlFinal(20);
        lista.InsertarAlFinal(30);
        lista.InsertarAlFinal(40);

        lista.ImprimirHaciaAdelante();
        lista.ImprimirHaciaAtras();

        Console.WriteLine("\nPresiona cualquier tecla para salir...");
        Console.ReadKey();
        }
    }
}