#include <iostream>


int main()  {

using std::cout; 
using std::cin; 
using std::endl; 

int x; 

 cout<<"Ingrese su edad"<<endl; 
 cin>>x; 

 if(x>= 100){
    cout<<"Eres re viejardo"; 
 }
 
 if(100>x>=18){
    cout<<"Bienvenido al programa!";
 }
 else if(x<=0){
    cout<<"No has nacido"; 
 }
 
 else { 
    cout<<"No tienes suficiente edad"; 
  }

    return 0;
 }