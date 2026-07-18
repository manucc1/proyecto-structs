#include <iostream>
#include <ctime>

int main (){

 srand(time(NULL)); 

using namespace std; 

 int numF = (rand() % 100 ) + 1; 
 int intentos = 1; 
 int numero; 

 cout<<"----------Guess the number----------"<<endl;


 do{

    cout<<"Enter the number you are thinking of:  "<<endl; 
 cin>>numero; 
 intentos ++; 

      if(numero > numF){
        cout<<" !!!below!!! "<<endl; 
      }
      else{
        cout<<" !!!up!!! "<<endl; 
      }
    

}while (numero != numF );

cout<<"Congratulations the number is: "<<numero<<endl; 
cout<<"it took you "<<intentos<<" attempts for guesst it";  
    
return 0; 
}