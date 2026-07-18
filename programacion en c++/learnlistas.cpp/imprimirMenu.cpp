#include <iostream>
using namespace std; 
#include <cstdlib>

struct nodo{
int dato; 
nodo *siguiente; 
}; 

void agregarPrimero (nodo *&, int); 
void agregarUltimo (nodo *&, int); 
void imprimirlista(nodo *); 
void menu(); 

nodo *lista = nullptr; 


int main(){
 
menu(); 


return 0; 
}

void agregarPrimero (nodo *&lista, int n){
nodo *nuevo_nodo = new nodo(); 
nuevo_nodo->dato = n; 

nodo *aux1 = lista; 
lista = nuevo_nodo; 
nuevo_nodo->siguiente = aux1; 

cout<<"el elemento "<<n<<" fue agregado con exito"<<endl; 

}
void agregarUltimo (nodo *&lista, int n){
nodo *nuevo_nodo = new nodo(); 
nuevo_nodo->dato = n; 
nuevo_nodo->siguiente = nullptr; 

nodo *aux1 = lista; 

if(lista == nullptr){
lista = nuevo_nodo;
}
else{
while(aux1->siguiente != nullptr){
aux1 = aux1->siguiente; 
}
aux1->siguiente = nuevo_nodo; 
}
cout<<"el elemento "<<n<<" fue agregado con exito"<<endl; 

}
void imprimirlista(nodo *lista){
nodo *actual = lista; 

while(actual!=nullptr){
cout<<actual->dato<<" -> "; 
actual = actual->siguiente; 
}
cout<<"NULL"<<endl; 


}
void menu(){
int opcion; 
int n1; 

   do{
    cout<<"###### Menu ######"<<endl;
    cout<<"1. Agregar elementos a la lista de primero"<<endl;
    cout<<"2. Agregar elementos a la lista de ultimo"<<endl; 
    cout<<"3. Mostrar los elementos de la lista"<<endl; 
    cout<<"4. Salir "<<endl; 
    cout<<"Seleccione la opcion a elegir"<<endl; 
    cin>>opcion; 


    switch(opcion){
case 1:
    cout<<"digite un numero"<<endl; 
    cin>>n1; 
    agregarPrimero(lista, n1); 
    system("pause"); 
    break; 
    
case 2:
    cout<<"digite un numero"<<endl; 
    cin>>n1; 
    agregarUltimo(lista,n1);
    system("pause"); 
    break; 

case 3:
    imprimirlista(lista); 
    system("pause"); 
    break; 

default:
    cout<<"opcion no valida"<<endl; 
    break; 

}
system("cls");

}while(opcion != 4);
}

