using System;

public class PilaArreglo
{
        private const int MAX_SIZE = 100;
    private int[] stack = new int[MAX_SIZE];
    private int top = -1;

    public void Push(int item)
    {
        if (!IsFull())
        {
            stack[++top] = item;
        }
    }

    public int Pop()
    {
        if (IsEmpty())
        {
            return -1;
        }
        return stack[top--];
    }

    public int Peek()
    {
        if (IsEmpty())
        {
            return -1;
        }
        return stack[top];
    }

    public bool IsEmpty() => top == -1;
    public bool IsFull() => top == MAX_SIZE - 1;

    public static void Main()
    {
        PilaArreglo pila = new PilaArreglo();

        Console.WriteLine("¿La pila esta vacia? " + pila.IsEmpty());

        pila.Push(10);
        pila.Push(20);
        pila.Push(30);

        Console.WriteLine("Cima actual: " + pila.Peek());
        Console.WriteLine("Elemento retirado: " + pila.Pop());
        Console.WriteLine("Nueva cima tras Pop: " + pila.Peek());

        Console.WriteLine("¿La pila esta vacia? " + pila.IsEmpty());
        Console.WriteLine("¿La pila esta llena? " + pila.IsFull());
    }
}
