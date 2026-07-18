 #include <iostream>
using namespace std; 

struct nodo{
int dato;                                   
nodo *siguiente; 
}; 

void insertarlista(nodo *&,int);                 

void imprimirlista (nodo *); 


int main(){

int n1;
int n2;
int n3;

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
void imprimirlista (nodo *lista){
nodo *actual = lista; 

while(actual!= nullptr){
    cout<<actual->dato<<" -> "; 
    actual = actual->siguiente; 
}
cout<<"NULL"; 


}