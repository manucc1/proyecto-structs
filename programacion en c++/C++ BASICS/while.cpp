#include <iostream>

int main(){ 
 using namespace std; 

   string nombre; 
   cout<<"Ingresa tu nombre"<<endl; 
   getline(cin, nombre); 
 
   while(nombre.empty()){
    cout<<"Eso no es un nombre, Ingresa tu nombre"<<endl; 
    getline(cin ,nombre);
}
cout<<"Hola "<<nombre; 

 return 0; 
}