# Encabezado
# Grupo conformado por:
# Jesus Manucci CI: 31928411 
# Maria Marcacci Ci: 32397269
# Isai Giron Ci: 32540273
# Isaac Salinas Ci: 32802797
# Materia cursante: Algoritmos y Programacion
# Profesor: Rodolfo Holguin
# Escuela de ingenieria informatica
# Proyecto Final

import numpy as np
import random
from colorama import init, Fore, Back, Style

init(autoreset=True)

A=np.random.randint(100,1000,size=4)
B=np.random.randint(100,1000,size=4)
C=np.random.randint(100,1000,size=4)
D=np.random.randint(100,1000,size=4)

def camino_1():

    suma1:int=0

    for i in range(0,4,1):
        suma1=A[i]+suma1
    for i in range(3,-1,-1):
        suma1=B[i]+suma1
    for i in range(0,2,1):
        suma1=C[i]+suma1
    return suma1

def camino_2():

    suma2:int=0
    for i in range(3,-1,-1):
        if (i==3):
            suma2=D[i]+C[i]+B[i]+A[i]
        if (i==2):
            suma2=suma2+A[i]+B[i]+C[i]+D[i]
        if (i==1):
            suma2=suma2+D[i]+C[i]
            break
    return suma2

def print_camino_1():
    for i in range (0,4,1):
        print(Fore.GREEN + str(A[i]), end=" ")
    print()
    for i in range (3,-1,-1):
        print(Fore.GREEN + str(B[i]), end=" ")
    print()
    for i in range (0,2,1):
        print(Fore.GREEN + str(C[i]), end=" ")
    print(C[len(C)-2], end=" "), print(C[len(C)-1], end=" ")
    print()
    for i in range (0,len(D),1):
        print(D[i], end=" ")
    print()

def print_camino_2():
    for i in range (0,len(A)-2,1):
        print(A[i], end=" ")
    print(Fore.RED + str(A[len(A)-2]),end=" "), print(Fore.RED + str(A[len(A)-1]),end=" ")

    print()
    for i in range (0,len(B)-2,1):
        print(B[i],end=" ")
    print(Fore.RED + str(B[len(B)-2]),end=" "), print(Fore.RED + str(B[len(B)-1]),end=" ")

    print()
    print(C[0],end=" ")
    print(Fore.RED + str(C[1]),end=" "), print(Fore.RED + str(C[2]),end=" "), print(Fore.RED + str(C[3]),end=" ")

    print()
    print(D[0],end=" ")
    print(Fore.RED + str(D[1]),end=" "), print(Fore.RED + str(D[2]),end=" "), print(Fore.RED + str(D[3]),end=" ")
        

def main():

    print("Elaborado por: ")
    print("Isai Giron")
    print("Maria Marcacci")
    print("Jesus Manucci")
    print("Isaac Salinas")
    print("Camila Fahat")
    print("UCAB")
    print("Escuela de ING INFORMATICA")

    print()

    print("Disposicion de rutas: ")
    print(A)
    print(B)
    print(C)
    print(D)

    print()

    print("Camino 1: ")
    print_camino_1()
    print()

    print("Camino 2: ")
    print_camino_2()
    print()

    total_camino_1:int=camino_1()
    total_camino_2:int=camino_2()

    print()

    print(Fore.GREEN + f"Total de la ruta 1: {total_camino_1}")
    print(Fore.RED + f"Total de la ruta 2: {total_camino_2}")

    print()

    print(Fore.CYAN + "Ruta GANADORA: ")
    if (total_camino_1 > total_camino_2):
        print(Fore.RED + "RUTA 2")
    else:
        print(Fore.GREEN + "RUTA 1")
    
main()

