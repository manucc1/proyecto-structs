import numpy as np
import random

# ----------------------------------------------------------------------
# La selva es un cuadrado de N x N. La serpiente vive en el centro,
# justo sobre la diagonal, en la casilla (FILA_SERPIENTE, COL_SERPIENTE).
# ----------------------------------------------------------------------
N = 5
FILA_SERPIENTE = 2
COL_SERPIENTE = 2


def crear_selva_numerica():
    # Cada casilla es una distancia en metros (100-200).
    # El centro no es metros: ahi esta la serpiente, asi que lo marcamos -1.
    selva = np.array([[0] * N] * N)
    for i in range(0, N, 1):
        for j in range(0, N, 1):
            if i == FILA_SERPIENTE and j == COL_SERPIENTE:
                selva[i, j] = -1
            else:
                selva[i, j] = random.randint(100, 200)
    return selva


def crear_selva_visual():
    # dtype=object para que los emojis de varios code points (los detectives)
    # no se trunquen a un solo caracter, como pasa con el tipo por defecto <U1.
    selva = np.array([["🌳"] * N] * N, dtype=object)
    for i in range(0, N, 1):
        for j in range(0, N, 1):
            if i == FILA_SERPIENTE and j == COL_SERPIENTE:
                selva[i, j] = "🐍"
            elif i == 0 and j == 0:
                selva[i, j] = "🕵️‍♀️"
            elif i == N - 1 and j == N - 1:
                selva[i, j] = "🕵🏻‍♀️"
    return selva


def recorrido_zigzag(matriz):
    # Serpentea fila por fila sumando metros: filas pares de izquierda a derecha,
    # filas impares de derecha a izquierda. Se detiene al pisar a la serpiente
    # y devuelve los metros acumulados (sin sumar la casilla de la serpiente).
    metros: int = 0
    for i in range(0, N, 1):
        if i % 2 == 0:
            recorrido_fila = range(0, N, 1)
        else:
            recorrido_fila = range(N - 1, -1, -1)
        for j in recorrido_fila:
            if i == FILA_SERPIENTE and j == COL_SERPIENTE:
                return metros
            metros += matriz[i, j]
    return metros


def mostrar_selva(matriz):
    for i in range(0, N, 1):
        for j in range(0, N, 1):
            print(matriz[i, j], end=" ")
        print()
    print()


def main():
    explorador1: int
    explorador2: int

    print("UCAB Elaborado por: ")
    print("Isai Giron")
    print("Jesus Manucci")
    print("Maria Marcacci")
    print("Isaac Salinas")
    

    selva_numeros = crear_selva_numerica()
    selva_emojis = crear_selva_visual()

    print("Matriz de numeros del 100-200: ")
    mostrar_selva(selva_numeros)

    print("Matriz de Selva: ")
    mostrar_selva(selva_emojis)
    input()

    # Explorador 1: serpentea en horizontal sobre la selva.
    # Explorador 2: serpentea en vertical. Serpentear vertical es lo mismo que
    # serpentear horizontal sobre la transpuesta, y numpy nos la da gratis con .T,
    # asi que reutilizamos la MISMA funcion en vez de escribir una casi identica.
    explorador1 = recorrido_zigzag(selva_numeros)
    explorador2 = recorrido_zigzag(selva_numeros.T)

    print("Metros recorridos por el explorador 1: ", explorador1, "metros")
    print("Metros recorridos por el explorador 2: ", explorador2, "metros")
    input()

    # Llega primero (y lo muerden) quien recorrio MENOS metros.
    if explorador1 < explorador2:
        faltantes = explorador2 - explorador1
        print("El explorador 1 ha sido mordido por la serpiente 🐍")
        print(f"Al explorador 2 le faltaron {faltantes} metros para llegar a la serpiente.")
    elif explorador2 < explorador1:
        faltantes = explorador1 - explorador2
        print("El explorador 2 ha sido mordido por la serpiente 🐍")
        print(f"Al explorador 1 le faltaron {faltantes} metros para llegar a la serpiente.")
    else:
        print("Ambos llegaron exactamente con la misma cantidad de metros. ¡Ambos fueron mordidos! 🐍")


main()


#elaborado por Jesus Manucci-Maria Marcacci-Isai Giron- Isaac Salinas