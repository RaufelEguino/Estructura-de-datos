import threading
import time
import tkinter as tk
from tkinter import scrolledtext
from pynput.keyboard import Controller, Key, Listener

teclado = Controller()
cancelar = False


def al_presionar(tecla):
    global cancelar
    if tecla == Key.esc:
        cancelar = True


Listener(on_press=al_presionar).start()


def escribir(texto, pausa, cuenta, limpiar):
    global cancelar
    cancelar = False

    # CAMBIO: normalizar saltos de linea y convertir tabulaciones a 4 espacios
    texto = texto.replace("\r\n", "\n").replace("\t", "    ")

    # Cuenta regresiva: aqui haces clic en la ventana donde quieres escribir
    for s in range(cuenta, 0, -1):
        estado.set(f"Haz clic donde quieres escribir... empieza en {s}")
        time.sleep(1)
        if cancelar:
            estado.set("Cancelado")
            return

    estado.set("Escribiendo... (Esc para detener)")
    for caracter in texto:
        if cancelar:
            break
        if caracter == "\n":
            # CAMBIO: el Enter se manda como tecla, y despues se selecciona
            # (Shift+Inicio) la sangria que el editor puso solo. Al escribir
            # la siguiente tecla, esa sangria automatica se reemplaza.
            teclado.tap(Key.enter)
            if limpiar.get():
                time.sleep(0.03)
                with teclado.pressed(Key.shift):
                    teclado.tap(Key.home)
        else:
            teclado.type(caracter)
        time.sleep(pausa)

    estado.set("Cancelado" if cancelar else "Listo")


def iniciar():
    texto = caja.get("1.0", "end-1c")
    if not texto:
        return
    hilo = threading.Thread(
        target=escribir, args=(texto, pausa.get(), 5, limpiar), daemon=True
    )
    hilo.start()


ventana = tk.Tk()
ventana.title("Escritor automatico")
ventana.attributes("-topmost", True)

caja = scrolledtext.ScrolledText(ventana, width=60, height=15)
caja.pack(padx=10, pady=10)

marco = tk.Frame(ventana)
marco.pack(pady=(0, 10))

tk.Label(marco, text="Pausa entre teclas (seg):").grid(row=0, column=0, padx=5)
pausa = tk.Scale(marco, from_=0.0, to=0.5, resolution=0.01, orient="horizontal")
pausa.set(0.05)
pausa.grid(row=0, column=1, padx=5)

tk.Button(marco, text="Iniciar", command=iniciar).grid(row=0, column=2, padx=10)

# CAMBIO: casilla para limpiar la sangria automatica del editor (activa por defecto)
limpiar = tk.BooleanVar(value=True)
tk.Checkbutton(
    ventana, text="Modo editor de codigo (VS Code): limpiar sangria automatica",
    variable=limpiar
).pack()

estado = tk.StringVar(value="Pega tu texto y pulsa Iniciar")
tk.Label(ventana, textvariable=estado).pack(pady=(5, 10))

ventana.mainloop()