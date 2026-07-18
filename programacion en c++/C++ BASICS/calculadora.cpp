#include <iostream>

int main () {  

using std::cout; 
using std::cin; 
using std::endl;


 double num1; 
 double num2;
 char op; 
 double resultado;



cout<<"############ CALCULADORA ############"<<endl;

cout<<"Selecciona la operacion (* / + -)"<<endl;
cin>>op; 

while( op != '+' && op!= '-' && op!= '/' && op!= '*'){
cout<<"Operacion no disponible!, intenta de nuevo"<<endl;
cout<<"Selecciona la operacion (* / + -)"<<endl;
cin>>op; 
}
cout<<"Ingresa el numero 1"<<std::endl; 
cin>>num1;

cout<<"Ingresa el numero 2"<<std::endl; 
cin>>num2;



switch(op){
    case '+':
     resultado = num1 + num2;
     cout<<"el resultado es "<<resultado; 
     break;
     case '-':
     resultado = num1-num2;
     cout<<"el resultado es "<<resultado; 
     break;
     case '*':
     resultado = num1 * num2;
     cout<<"el resultado es "<<resultado; 
     break;
     case '/':
     resultado = num1 / num2; 
     cout<<"El resultado es "<<resultado; 
     break; 
    default:
    cout<<"Esta operacion no esta disponible"; 

 

}



    return 0; 
 }