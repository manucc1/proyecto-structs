 #include <iostream>
using namespace std; 

struct nodo{
int dato;                                    
nodo *siguiente; 
}; 

void eliminarlista(nodo *&, int);
void insertarlista(nodo *&,int);     
void imprimirlista(nodo *);            


int main(){

int n1;
int n2;
int n3;
int n4; 
 

nodo *lista = nullptr; 


cout<<"digite un numero"<<endl; 
cin>>n1; 
insertarlista( *&lista,n1);

cout<<"digite un numero"<<endl; 
cin>>n2; 
insertarlista( *&lista,n2);

cout<<"digite un numero"<<endl; 
cin>>n3; 
insertarlista( *&lista,n3);

imprimirlista(lista); 

cout<<"digite un numero para eliminar"<<endl; 
cin>>n4; 
eliminarlista(lista,n4); 
 
imprimirlista(lista); 


    return 0; 
}

 
void insertarlista(nodo *&lista,int n){
nodo *nuevo_nodo = new nodo();                        
nuevo_nodo->dato = n;                                

nodo *aux1 = lista;                                
nodo *aux2;                                       


//paso 4:insertar elemento a la lista
while ((aux1 != nullptr) && (aux1->dato < n)){
aux2 = aux1;                                               
aux1 = aux1->siguiente;                                  
}

if(lista == aux1){
    lista = nuevo_nodo; 
}
else{
    aux2->siguiente = nuevo_nodo; 
}

nuevo_nodo->siguiente = aux1; 

cout<<"El numero "<<n<<" se agrego correctamente a la lista!!!"<<endl;
}
void imprimirlista(nodo *lista){
    nodo *actual = lista; 
    
while(actual!= nullptr){
    cout<<actual->dato<<" -> "; 
    actual = actual->siguiente; 
}
cout<<"NULL"<<endl;

}
void eliminarlista(nodo *&lista, int n){

if(lista!=nullptr){
nodo *aux_borrar = lista; 
nodo *anterior = nullptr; 

while((aux_borrar!=nullptr) && (aux_borrar->dato != n )){
anterior = aux_borrar; 
aux_borrar = aux_borrar->siguiente; 
}

if (aux_borrar == nullptr){
    cout<<"no se ha encontrado el elemento a eliminar"<<endl; 
}
else if(anterior == nullptr){
lista = aux_borrar->siguiente; 
delete aux_borrar; 
cout<<"el elemento se ha eliminado correctamente"<<endl; 
}
else{
anterior->siguiente = aux_borrar->siguiente; 
delete aux_borrar; 
cout<<"el elemento se ha eliminado correctamente"<<endl; 
}
}



}