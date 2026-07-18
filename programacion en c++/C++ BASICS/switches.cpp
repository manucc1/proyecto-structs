#include <iostream>
 int main(){  
    using std::cout; 
   
    int x; 
    std::cout<<" Ingrese un numero del 1 al 7"<<std::endl;
    std::cin>>x;

    switch(x){
        case 1:
        cout<<"Hoy es Lunes!";
        break;
        case 2:
        cout<<"Hoy es Martes!";
        break;
        case 3:
        cout<<"Hoy es Miercoles!";
        break;
        case 4:
        cout<<"Hoy es Jueves!";
        break;
        case 5:
        cout<<"Hoy es Viernes!";
        break;
        case 6:
        cout<<"Hoy es Sabado!";
        break;
        case 7:
        cout<<"Hoy es Domingo!!";
        break;



     }

return 0; 
 }