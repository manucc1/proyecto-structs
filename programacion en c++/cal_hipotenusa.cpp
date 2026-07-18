#include <iostream>
#include <cmath>

int main()  {  

    using std::cout; 
    using std::cin; 

    double a;
    double b; 
    double c; 

    cout<<"Ingresa el valor de A:"<<std::endl; 
    cin>>a;
    
     cout<<"Ingresa el valor de B:"<<std::endl; 
    cin>>b;  

   c=std::sqrt(std::pow(a,2)+ std::pow(b,2));
   cout<<"El valor de C es: "<<c; 



   return 0; 
 }