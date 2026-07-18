#include <iostream>
using namespace std; 

struct nodo{
int dato; 
nodo *siguiente; 

}; 

void imprimirMitad(nodo *cabeza); 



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

imprimirMitad(n1); 



    return 0; 
}


void imprimirMitad(nodo *cabeza){

  if(cabeza == nullptr){
    return; 
  }

nodo *rapido = cabeza; 
nodo *lento = cabeza; 

while(rapido != nullptr && rapido->siguiente != nullptr){

if(rapido->siguiente->siguiente = nullptr){
    break; 
}

rapido = rapido->siguiente->siguiente;
lento = lento->siguiente; 

}
cout<<"el numero que esta en la mitad de la lista es:"<<lento->dato; 




}