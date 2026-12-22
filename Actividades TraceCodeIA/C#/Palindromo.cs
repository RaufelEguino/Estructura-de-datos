using System;

public class Nodo
{
    public char Caracter;
    public Nodo Siguiente;
    public Nodo Anterior;

    public Nodo(char caracter)
    {
        Caracter = caracter;
    }
}

public class ListaCircularDoble
{
    public Nodo Cabeza;

    public void Agregar(char caracter)
    {
        Nodo nuevo = new Nodo(caracter);
        if (Cabeza == null)
        {
            Cabeza = nuevo;
            Cabeza.Siguiente = Cabeza;
            Cabeza.Anterior = Cabeza;
        }
        else
        {
            Nodo cola = Cabeza.Anterior;
            cola.Siguiente = nuevo;
            nuevo.Anterior = cola;
            nuevo.Siguiente = Cabeza;
            Cabeza.Anterior = nuevo;
        }
    }

    public bool EsPalindromo()
    {
        if (Cabeza == null) return true;

        Nodo adelante = Cabeza;
        Nodo atras = Cabeza.Anterior;

        while (adelante != atras && adelante.Anterior != atras)
        {
            if (adelante.Caracter != atras.Caracter)
                return false;

            adelante = adelante.Siguiente;
            atras = atras.Anterior;
        }

        if (adelante.Caracter != atras.Caracter)
            return false;

        return true;
        }
    }
