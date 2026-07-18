#include <iostream>
using namespace std; 


struct nodo{     //definir mi estructura nodo 
  int cedula; 
  nodo *siguiente;

}; 

void agregarNodo(nodo *&,int); //declarar trototipo 


int main(){
  nodo *pila = nullptr; //crear mi lista que (en principio apunta a null)

  int n1,n2; 
  cout<<"Digite un numero: "; 
  cin>>n1; 
  
  
  agregarNodo(pila,n1); 
 

    cout<<"Digite un numero nuevo: "; 
    cin>>n2; 
   
  agregarNodo(pila,n2); 




  return 0; 
}
//definir funcion agregarNodo
void agregarNodo(nodo *&pila,int n){
  nodo *nuevo_nodo = new nodo(); //crear el espacio en memoria para almacenar un nodo 
  nuevo_nodo->cedula = n;// entrar al nodo y darle valor a cedula
  nuevo_nodo->siguiente = pila; // cargar el puntero con la direccion del siguiente nodo 
  pila = nuevo_nodo; //asignar el nuevo nodo a pila


  cout<<"Su numero "<<n<<" se ha guardado correctamente"<<endl; 



}