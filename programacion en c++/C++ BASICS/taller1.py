import numpy as np
 
print("UCAB. Elaborado por: Jesus Manucci")
 
 
p = np.random.randint(1, 4, 12)
na = np.array([16, 8, 14, 10, 6, 19, 17, 7, 11, 9, 6, 20])
nf = np.array([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0])
 
 
print("Arreglo p (puntos adicionales):")
print(p)
print()
print("Arreglo na (notas acumuladas):")
print(na)
print()
 
 
for i in range(12):
    resultado = na[i] + p[i]
    if resultado > 20:
        nf[i] = 20
    elif resultado < 1:
        nf[i] = 1
    else:
        nf[i] = resultado
 
 
print("Arreglo nf (notas finales):")
print(nf)
print()
  
for i in range(12):
    for j in range(12 - 1 - i):
        if nf[j] > nf[j+1]:
            temp = nf[j]
            nf[j] = nf[j+1]
            nf[j+1] = temp
 
            temp2 = na[j]
            na[j] = na[j+1]
            na[j+1] = temp2
 
            temp3 = p[j]
            p[j] = p[j+1]
            p[j+1] = temp3
 
 
print("--- Arreglos ordenados de forma ascendente segun nf ---")
print("Arreglo na:")
print(na)
print()
print("Arreglo p:")
print(p)
print()
print("Arreglo nf:")
print(nf)
print()
 
 
suma_aprobados = 0
suma_reprobados = 0
cant_aprobados = 0
cant_reprobados = 0
 
for i in range(12):
    if nf[i] >= 10:
        suma_aprobados = suma_aprobados + nf[i]
        cant_aprobados = cant_aprobados + 1
    else:
        suma_reprobados = suma_reprobados + nf[i]
        cant_reprobados = cant_reprobados + 1
 
print("--- Promedios y Porcentajes ---")
 
if cant_aprobados > 0:
    promedio_aprobados = suma_aprobados / cant_aprobados
    porcentaje_aprobados = (cant_aprobados / 12) * 100
    print("Promedio de aprobados:", round(promedio_aprobados, 2))
    print("Porcentaje de aprobados:", round(porcentaje_aprobados, 2), "%")
else:
    print("No hay aprobados")
 
if cant_reprobados > 0:
    promedio_reprobados = suma_reprobados / cant_reprobados
    porcentaje_reprobados = (cant_reprobados / 12) * 100
    print("Promedio de reprobados:", round(promedio_reprobados, 2))
    print("Porcentaje de reprobados:", round(porcentaje_reprobados, 2), "%")
else:
    print("No hay reprobados")
 
print()
 
nota_buscar = int(input("Ingrese una nota (1-20) para buscar en el arreglo nf: "))
 
encontrado = False
for i in range(12):
    if nf[i] == nota_buscar:
        print("La nota", nota_buscar, "se encuentra en el arreglo nf en la posicion:", i)
        encontrado = True
        break
 
if encontrado == False:
    print("La nota", nota_buscar, "NO se encuentra en el arreglo nf")