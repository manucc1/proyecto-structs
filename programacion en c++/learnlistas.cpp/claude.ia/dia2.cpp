#include <iostream>
using namespace std; 
#include <cstdlib>

struct nodo{
    int dato; 
    nodo *siguiente; 
};


void PUSH(nodo *&, int); 
void POP(nodo *&, int &); 
void TOP(nodo *); 
void PRINT(nodo *); 
void InsertarN(nodo *&, int , int);

int main(){

nodo *pila = nullptr; 
int posicion; 
int opcion; 
int dato; 

do{
    system("cls"); 
cout<<"MENU\n";
cout<<"1.Insertar nodos a la pila\n"; 
cout<<"2.Desapilar nodos de la pila\n"; 
cout<<"3.Mostrar tope\n"; 
cout<<"4.Recorrer pila\n"; 
cout<<"5.Agregar nodo despues de valor conocido\n"; 
cout<<"6.Salir\n"; 
cin>>opcion; 

switch(opcion){
case 1:
cout<<"digite un numero\n"; 
cin>>dato; 
PUSH(pila,dato); 
system("pause");
break;

case 2:
while(pila!=nullptr){
POP(pila,dato);
cout<<dato<<" . "; 
}
system("pause"); 
break; 

case 3:
TOP(pila);
system("pause"); 
break; 


case 4:
PRINT(pila); 
system("pause"); 
break; 

case 5:
cout<<"Digite el valor conocido\n"; 
cin>>posicion; 
cout<<"Digite el numero a ingresar en la pila\n";
cin>>dato; 
InsertarN(pila,posicion,dato);
system("pause"); 
break; 






}

}while(opcion!=6); 


    return 0; 
}

void PUSH(nodo *&pila, int n){
nodo *nuevo_nodo = new nodo(); 
nuevo_nodo->dato = n; 
nuevo_nodo->siguiente = pila; 
pila = nuevo_nodo; 

cout<<"Nodo agregado correctamente\n"; 
}
void POP(nodo *&pila, int &n){
nodo *aux1 = pila; 
n = aux1->dato; 
pila = aux1->siguiente;  
delete aux1; 

}
void TOP(nodo *pila){
if(pila!=nullptr){
cout<<"el tope de la lista es: "<<pila->dato<<endl; 
}
else{
cout<<"la lista esta vacia\n"; 
}

}
void InsertarN(nodo *&pila, int conocido , int n){
nodo *aux1 = pila; 
while(aux1!=nullptr && aux1->dato!=conocido){
    aux1 = aux1->siguiente; 
}

if(aux1 == nullptr){
    cout<<"Pila vacia\n"; 
    return; 
}

nodo *nuevo_nodo = new nodo(); 
nuevo_nodo->dato = n; 

nuevo_nodo->siguiente = aux1->siguiente; 
aux1->siguiente = nuevo_nodo; 

}
void PRINT(nodo *pila){
nodo *actual = pila; 
while(actual!=nullptr){
    cout<<actual->dato<<" -> "; 
    actual = actual->siguiente; 
}
cout<<"Null\n"; 



}