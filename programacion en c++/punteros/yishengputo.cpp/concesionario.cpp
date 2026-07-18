#include <iostream>
#include <string>
#include <limits>
using namespace std; 


struct carro{
string modelo; 
string marca; 
int fecha; 
carro *siguiente; 

}; 

class ListaAutos {
private: 
carro *cabeza; 
int cantidad; 
 
public: 
 ListaAutos() : cabeza(nullptr), cantidad(0) {}

~ListaAutos() {
        carro *actual = cabeza;
        while (actual != nullptr) {
            carro* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
    }

void agregarcarro () {
carro *nuevo_carro = new carro(); 


cout<<endl<<"ingrese los datos del auto"<<endl;
cout<<"modelo";
getline(cin,nuevo_carro->modelo); 

cout<<"marca"; 
getline(cin,nuevo_carro->marca);

cout<<"fecha"; 
while(!(cin>>nuevo_carro->fecha)){
cout<<"entrada invalida, ingrese un numero"; 
cin.clear(); 
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
cin.ignore(); 

nuevo_carro->siguiente = cabeza; 
cabeza = nuevo_carro; 
cantidad++; 

cout<<"carro agregado exitosamente\n";
}

void mostrarAutos() {
if(cantidad == 0){
    cout<<"\nNo hay autos en la lista\n"<<endl; 
    return; 
}

cout<<"lista de autos ("<<cantidad<<"):\n"; 
carro *actual = cabeza; 
int i = 1; 

while(actual!=nullptr){
    cout<<"\nAuto #"<<i++<<":\n"; 
    cout<<"modelo:"<<actual->modelo<<"\n";
    cout<<"marca:" <<actual->marca<<"\n"; 
    cout<<"Fecha:" <<actual->fecha<<"\n"; 

    actual = actual->siguiente; 

}
}
void actualizarAuto() {
if (cantidad == 0){
cout<<"/nno hay autos para actualizar\n"; 
return; 
}

mostrarAutos();
cout<<"ingrese el numero del auto a actualizar.\n"; 
int pos; 
cin>>pos; 
cin.ignore();

if(pos < 1 || pos > cantidad){
    cout<<"posicion invalida.\n"; 
    return;
}

carro *actual = cabeza; 
for(int i = 1; i < pos ; i++){
actual = actual->siguiente;
}

cout<<"\ningrese los nuevos datos del carro\n"; 
cout<<"marca\n"; 
getline(cin,actual->marca); 

cout<<"modelo\n";
getline(cin,actual->modelo);

cout<<"ano\n";
while (!(cin >> actual->fecha)){
cout<<"ingresa numeros validos:\n";  
cin.clear(); 
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
cin.ignore();

cout<<"auto actualizado exitosamente\n"; 
}

void eliminarAuto(){
if(cantidad == 0){
cout<<"la lista de autos esta vacia"; 
return;
}

mostrarAutos(); 
cout<<"ingrese el numero del auto a eliminar\n";
int pos; 
cin>>pos; 

if(pos < 1 || pos > cantidad){
cout<<"opcion no valida, vuelva a intentarlo\n"; 
return; 
}

carro *aux_borrar = cabeza; 
carro *anterior = nullptr; 

if(pos == 1){
cabeza = aux_borrar->siguiente; 
delete aux_borrar; 
}
else{
    for(int i = 1; i < pos ; i++){
        anterior = aux_borrar; 
        aux_borrar = aux_borrar->siguiente; 
    }
anterior->siguiente = aux_borrar->siguiente; 
delete aux_borrar; 
}

cantidad--; 
cout<<"carro eliminado exitosamente\n"; 
}

int getcantidad() const {
   return cantidad; 
}
};

void mostrarMenu( ){
cout<<"\nMENU DE OPCIONES\n"; 
cout<<"1. Agregar auto\n"; 
cout<<"2. Mostrar auto\n"; 
cout<<"3. Actualizar auto\n"; 
cout<<"4. Eliminar auto\n"; 
cout<<"5. Salir \n"; 
cout<<"Seleccione una opcion"; 
 
}



int main(){

ListaAutos lista; 
int opcion; 

do{

    mostrarMenu(); 
    cin>>opcion; 
    cin.ignore(); 

    switch(opcion){
case 1:
lista.agregarcarro();
break;
case 2:
lista.mostrarAutos(); 
break; 
case 3:
lista.actualizarAuto(); 
break; 
case 4:
lista.eliminarAuto(); 
break; 
case 5:
cout<<"programa cerrado exitosamente\n"; 
break; 
default:
cout<<"opcion no valida\n"; 
}
}while(opcion!=5); 


return 0; 

}


















 
