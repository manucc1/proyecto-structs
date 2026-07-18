#include <iostream>
using namespace std; 

struct nodo{
int dato;
nodo *siguiente; 
}; 

void imprimirPares(nodo *cabeza); 


int main(){

nodo *n1 = new nodo(); 
nodo *n2 = new nodo(); 
nodo *n3 = new nodo(); 
nodo *n4 = new nodo(); 

n1->dato = 100; 
n2->dato = 200; 
n3->dato = 300; 
n4->dato = 400; 

n1->siguiente = n2; 
n2->siguiente = n3; 
n3->siguiente = n4; 
n4->siguiente = nullptr; 


imprimirPares(n1); 


    return  0; 
}


void imprimirPares(nodo *cabeza){ 
 nodo *aux = cabeza; 
 int contador = 1; 

cout<<"numeros pares de la lista:"; 
 

while(aux != nullptr){

if(contador%2==0){

cout<<aux->dato<<" "; 

}
aux = aux->siguiente; 
contador = contador + 1; 




}


}