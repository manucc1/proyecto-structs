#include <iostream>
//CON IF
/*int main ()  {  

    using namespace std; 

    double temperatura; 
    char op; 
    double C; 
    double F; 

    cout<<"############# @CALCULADORA DE TEMPERATURA@ #############"<<endl;
    cout<<"######################################################";
    
    
    cout<<endl;
    cout<<"Farenheit = 'F' "<<endl;
    cout<<"Celsius = 'C' "<<endl;
    cout<<endl;
    cout<<"Elige la temperatura a convertir!"<<endl;
    cin>>op; 

    if(op == 'f'|| op == 'F'){
        cout<<"Ingrese la temperatura en Celsius!!!"<<endl;
        cin>>C;

     temperatura = (C * 1.8) + 32;

     cout<<"La temperatura en Farenheit es: "<< temperatura<<"C"<<endl; 

    }
    else if (op == 'c'|| op == 'C'){
         cout<<"Ingrese la temperatura en Farenheit!!!"<<endl;
         cin>>F;

     temperatura = (F - 32) / 1.8;

     cout<<"La temperatura en Celsius es: "<< temperatura<<"C"<<endl; 
    }  
   else{
        cout<< "!!Error, vuelve a intentarlo!!"<<endl;
    }
     cout<<"######################################################";
return 0; 

 }
*/
//CON SWITCH

int main (){  
    using namespace std;


double temperatura; 
double c;
double f;
char op; 

cout<<"############# @CALCULADORA DE TEMPERATURA@ #############"<<endl;
    cout<<"######################################################";


    
    cout<<endl; 
    cout<<"Farenheit = 'F' "<<endl;
    cout<<"Celsius = 'C' "<<endl;
    cout<<endl;
    cout<<"Elige la temperatura a convertir!"<<endl;
    cin>>op; 


//if(op !='f' && op !='F'&& op !='c'&& op !='C' ){
  //cout<<"!ERROR!, introduce 'C' o 'F' ";
//}

    switch(op){
    case 'f':
    cout<<"Introduzca la temperatura en Celcius!!"<<endl;
    cin>>c; 

    temperatura = ( c * 1.8) + 32;
    cout<<"El resultado en Farenheit es "<<temperatura<<"C"<<endl;
    break;
    
    case 'F':
    cout<<"Introduzca la temperatura en Celcius!!"<<endl;
    cin>>c; 
    
    
    temperatura = ( c * 1.8) + 32;
    cout<<"El resultado en Farenheit es "<<temperatura<<"C"<<endl; 
    break;
    
    case 'c':
    cout<< "introduzca la temperatura en Farenheit"<<endl; 
    cin>>f;
    
    temperatura = (f - 32) / 1.8;
    cout<<"El resultado en Celsius es "<<temperatura<<"C"<<endl;
    break;
    
    case 'C':
    cout<< "introduzca la temperatura en Farenheit"<<endl; 
    cin>>f;
    
    temperatura = (f - 32) / 1.8;
    cout<<"El resultado en Celsius es "<<temperatura<<"C"<<endl;
    break; 
    default: {
        cout<<"ERROR, ingresa solo 'C' o 'F'"; 
    }
}

return 0; 
 }