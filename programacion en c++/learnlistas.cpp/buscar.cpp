 #include <iostream>
using namespace std; 

struct nodo{
int dato;                                    
nodo *siguiente; 
}; 

void buscarelemento(nodo *,int); 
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

cout<<"Inserta un numero a buscar en la lista"<<endl; 
cin>>n4; 
buscarelemento(lista,n4); 



    return 0; 
}


void buscarelemento(nodo *lista,int n){
nodo *actual = lista; 
bool band = false; 

while((actual!=nullptr) && (actual->dato <= n)){
if (actual->dato == n ){
    band = true;
}
actual = actual->siguiente; 
}

if(band == false ){
    cout<<" el numero "<<n<<" no fue encontrado en la lista"<<endl; 
}
if(band == true){
    cout<<"el numero "<<n<<" fue encontrado en la lista"<<endl; 
}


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
