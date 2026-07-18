#include <iostream> 


int main (){
using namespace std; 

//square with symbols 
int columnas; 
int filas; 
char caracter; 

cout<<"Numero de columnas: ";
cin>>columnas; 

cout<<"Numero de Filas: ";
cin>>filas; 

cout<<"Ingrese simbolo: ";
cin>>caracter; 



for (int i = 1 ; i <= filas; i++ ){
    for (int j = 1; j <= columnas ; j++){
        cout<< caracter<<" ";
    }
cout<<endl; 
}

 



    return 0; 
} 