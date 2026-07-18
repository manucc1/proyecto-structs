#include <iostream>


int main()  {  

   std::string nombre; 

   std::cout<<"Cual es tu nombre?"; 
   std::getline(std::cin, nombre); 

   int edad; 

   std::cout<<"Escribe tu edad? "; 
   std::cin >> edad; 



   std::cout<<" Hola "<<nombre<<std::endl;  
   std::cout<<" Tienes "<<edad<< " anos ";




    return 0;
  }