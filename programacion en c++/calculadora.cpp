#include <iostream>
#include <cmath> 


int main () {

    double x; 
    double y;
    double z; 

std::cout<<"Ingresa un numero porfavor"<<std::endl; 
std::cin>>x; 

std::cout<<"Ingresa el numero a elevar porfavor"<<std::endl;
std::cin>>y; 

 z=std::pow(x,y);
 std::cout<<"El resultado es "<<z;  


return 0; 
 }