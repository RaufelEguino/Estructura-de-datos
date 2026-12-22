using System;

public class ColaArreglo
{
        private const int MAXSIZE = 5;
    private int[] queue = new int[MAXSIZE];
    private int front = -1;
    private int rear = -1;

    public void Insertar(int elemento)
    {
        if (rear == MAXSIZE - 1)
        {
            Console.WriteLine("OVERFLOW: La cola está llena.");
            return;
        }

        if (front == -1)
        {
            front = 0;
        }

        rear++;
        queue[rear] = elemento;
        Console.WriteLine("Elemento insertado correctamente.");
    }

    public int Eliminar()
    {
        if (front == -1 || front > rear)
        {
            Console.WriteLine("UNDERFLOW: La cola está vacía.");
            return -1;
        }

        int eliminado = queue[front];
        front++;

        if (front > rear)
        {
            front = -1;
            rear = -1;
        }

        return eliminado;
    }

    public void Mostrar()
    {
        if (front == -1 || front > rear)
        {
            Console.WriteLine("La cola está vacía.");
            return;
        }

        Console.Write("Cola: ");
        for (int i = front; i <= rear; i++)
        {
            Console.Write(queue[i] + (i < rear ? " -> " : ""));
        }
        Console.WriteLine();
    }

    public static void Main(string[] args)
    {
        ColaArreglo c = new ColaArreglo();
        c.Insertar(10);
        c.Insertar(20);
        c.Mostrar();
        c.Eliminar();
        c.Mostrar();
    }
}