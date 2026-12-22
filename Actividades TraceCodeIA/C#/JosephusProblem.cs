using System;

public class JosephusProblem
{
    public class Node
    {
        public int Id;
        public Node Next;
        public Node(int id)
        {
            Id = id;
            Next = null;
        }
    }

    public static void Main(string[] args)
    {
        int n = 5;
        int k = 2;

        Console.WriteLine($"Resolviendo para N = {n} y K = {k}:");
        SolveJosephus(n, k);
    }

    public static void SolveJosephus(int n, int k)
    {
        if (n <= 0 || k <= 0) return;

        // 1. Construir la lista circular simple
        Node head = new Node(1);
        Node current = head;
        for (int i = 2; i <= n; i++)
        {
            current.Next = new Node(i);
            current = current.Next;
        }
        current.Next = head; // Cierra el círculo conectando el último con el primero

        // 2. Simular el proceso de eliminación
        Node prev = current; // Apunta al último nodo para poder eliminar eficientemente
        current = head;

        int ronda = 1;
        while (current.Next != current)
        {
            // Avanzar k-1 pasos para encontrar al elemento a eliminar
            for (int i = 1; i < k; i++)
            {
                prev = current;
                current = current.Next;
            }

            // Eliminar el nodo actual
            Console.WriteLine($"Ronda {ronda}: se elimina el {current.Id}");
            prev.Next = current.Next;
            current = prev.Next; 
            ronda++;
        }

        Console.WriteLine($"Superviviente: {current.Id}");
    }
}