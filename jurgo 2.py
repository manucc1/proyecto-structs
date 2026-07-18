import turtle
import time
import random

retraso = 0.1
puntos = 0
segmentos = []

ventana = turtle.Screen()
ventana.title("Juego de Serpiente")
ventana.bgcolor("white")
ventana.setup(width=600, height=600)
ventana.tracer(0)


cabeza = turtle.Turtle("square")
cabeza.color("green")
cabeza.penup()
cabeza.direccion = "stop"

comida = turtle.Turtle("circle")
comida.color("red")
comida.penup()
comida.goto(0, 100)

marcador = turtle.Turtle()
marcador.speed(0)
marcador.color("black")
marcador.penup()
marcador.hideturtle()
marcador.goto(0, 260)
marcador.write("Puntos: 0", align="center", font=("Courier", 24, "normal"))

def arriba():
    if cabeza.direccion != "down":
        cabeza.direccion = "up"

def abajo():
    if cabeza.direccion != "up":
        cabeza.direccion = "down"

def izquierda():
    if cabeza.direccion != "right":
        cabeza.direccion = "left"

def derecha():
    if cabeza.direccion != "left":
        cabeza.direccion = "right"

def mover():
    if cabeza.direccion == "up":
        cabeza.sety(cabeza.ycor() + 20)
    if cabeza.direccion == "down":
        cabeza.sety(cabeza.ycor() - 20)
    if cabeza.direccion == "left":
        cabeza.setx(cabeza.xcor() - 20)
    if cabeza.direccion == "right":
        cabeza.setx(cabeza.xcor() + 20)

ventana.listen()
ventana.onkeypress(arriba, "Up")
ventana.onkeypress(abajo, "Down")
ventana.onkeypress(izquierda, "Left")
ventana.onkeypress(derecha, "Right")

try:
    while True:
        ventana.update()

        if abs(cabeza.xcor()) > 280 or abs(cabeza.ycor()) > 280:
            marcador.goto(0, 0)
            marcador.write("GAME OVER", align="center", font=("Courier", 35, "bold"))
            ventana.update()
            time.sleep(2)
            break

        if cabeza.distance(comida) < 20:
            comida.goto(random.randint(-280, 280), random.randint(-280, 280))
            
            nuevo_segmento = turtle.Turtle("square")
            nuevo_segmento.color("grey")
            nuevo_segmento.penup()
            segmentos.append(nuevo_segmento)
            
            puntos += 1
            marcador.clear()
            marcador.goto(0, 260)
            marcador.write(f"Puntos: {puntos}", align="center", font=("Courier", 24, "normal"))

        for i in range(len(segmentos) - 1, 0, -1):
            x = segmentos[i-1].xcor()
            y = segmentos[i-1].ycor()
            segmentos[i].goto(x, y)

        if len(segmentos) > 0:
            segmentos[0].goto(cabeza.xcor(), cabeza.ycor())

        mover()

        perder = False
        for s in segmentos:
            if s.distance(cabeza) < 20:
                marcador.goto(0, 0)
                marcador.write("GAME OVER", align="center", font=("Courier", 35, "bold"))
                ventana.update()
                time.sleep(2)
                perder = True
                break
        
        if perder:
            break

        time.sleep(retraso)

except turtle.Terminator:
    print("El juego se cerró.")
except Exception as e:
    print(f"Ocurrió un error inesperado: {e}")
finally:
    try:
        ventana.bye()
    except:
        pass