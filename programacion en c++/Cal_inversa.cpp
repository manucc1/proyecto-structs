#include <iostream>
#include <string> 

using namespace std; 

int main (){

string palabra; 
int letras_palabra; 
string palabra_inversa = ""; 

cout<<"Ingrese una palabra"<<endl; 
cin>>palabra; 

letras_palabra = palabra.length(); 

for(int i = letras_palabra - 1; i>= 0; i--){
palabra_inversa += palabra[i];
}

     
cout<<palabra_inversa; 


    return 0; 
}