#include <Iostream>
using  namespace std; 


struct nodo{
int dato; 
nodo *siguiente; 
};

void imprimirUltimoRecursivo(nodo *cabeza); 

int main(){

nodo *n1 = new nodo(); 
nodo *n2 = new nodo(); 
nodo *n3 = new nodo(); 
nodo *n4 = new nodo(); 


n1->dato = 10; 
n2->dato = 20; 
n3->dato = 30; 
n4->dato = 50; 



n1->siguiente = n2; 
n2->siguiente = n3; 
n3->siguiente = n4; 
n4->siguiente = nullptr; 

imprimirUltimoRecursivo(n1); 


    return  0; 
}

void imprimirUltimoRecursivo(nodo *cabeza){
 
if(cabeza ==nullptr){
    return; 
}

if(cabeza->siguiente == nullptr){
cout<<cabeza->dato; 

}else{
    imprimirUltimoRecursivo(cabeza->siguiente); 

}


}