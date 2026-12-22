using System;
using System.Diagnostics.Contracts;

public class  Node
{
    public int Val;
    public Node Next;

    public Node(int Val = 0, Node next = null)
    {
        Val = val;
        Next = next;
    }
}

public class program
{
    public static Node ReverseList(Node head)
    {
        Node prev = null;
        Node current = head;

        while (current != null)
        {
            Node nextTemp = current.Next;
            current.Next = prev;
            prev = current;
            current = nextTemp;
        }
    }
    public static void Main()
    {
        Node head = new Node(1, new Node(2, new Node(3, new Node(4, new Node(5)))));

        Console.Write("Lista original: ");
        PrintList(head);

        head = ReverseList(head);

        Console.Write("Lista invertida: ");
        PrintList(head);
    }
    public static void PrintList(Node head)
    {
        Node current = head;
        while (current != null)
        {
            Console.Write(current.Val + (current.Next != null ? " -> " : ""));
            current = current.Next;
        }
        Console.WriteLine();
    }
}