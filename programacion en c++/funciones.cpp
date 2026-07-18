/* 
#include <iostream>
using namespace std; 

void Felizcumpleanos(string nombre);


int main(){


string name; 
name = "Jesus"; 

Felizcumpleanos("mama"); 

    return 0; 
}

void Felizcumpleanos(string x){
    std::cout<<"Feliz cumpleanos "<<x;
}

*/

// SUMA DE NOMBRES CON FUNCIONES

#include <iostream>
using namespace std; 

string NombreCompleto(string x, string y); 

int main(){

string name = "Jesus"; 
string surname = "Manucci"; 


string NomC = NombreCompleto(name , surname);
cout<<NomC; 







    return 0; 
}

string NombreCompleto(string uno, string dos){
    return uno + " " + dos; 
   
}