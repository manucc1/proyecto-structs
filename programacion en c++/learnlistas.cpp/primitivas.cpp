#include <iostream>
using namespace std; 

struct nodo{
    int dato; 
    nodo *siguiente; 
}; 

void insertarlista(nodo *&,int); 
void eliminarlista(nodo *&,int); 
void imprimir(nodo *); 
void buscar(nodo *,int); 




int main(){

nodo *lista = nullptr; 

int n1,n2,n3,n4;

cout<<"digite un numero"<<endl; 
cin>>n1;

cout<<"digite un numero"<<endl; 
cin>>n2;

cout<<"digite un numero"<<endl; 
cin>>n3;

insertarlista(lista,n1); 






    return 0; 
}


void insertarlista(nodo *&lista,int n){
 nodo *nuevo_nodo = new nodo(); 
 nuevo_nodo->dato = n; 

 nodo *aux1 = lista; 
 nodo *aux2; 

 while((aux1!=nullptr) && (aux1->dato < n)){
    aux2 = aux1; 
    aux1 = aux1->siguiente; 
 }
if(lista == aux1){
lista == nuevo_nodo; 
}
else{
    aux2->siguiente = nuevo_nodo; 
}
nuevo_nodo->siguiente = aux1; 





}
void eliminarlista(nodo *&lista,int n){

}
void imprimir(nodo *lista){
}
void buscar(nodo *lista,int n){
nodo *actual = lista;
bool band = false; 

while((actual!=nullptr) && (actual->dato <= n)){
  if(actual->dato == n){
      band = true; 
  }
  actual = actual->siguiente; 
}

if(band == true){
    cout<<"tu elemento "<<n<<" se ha encontrado en la lista"; 
}
else{
    cout<<"tu elemento no se ha encontrado en la lista"; 
}

 




}