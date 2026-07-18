#include <iostream>

using namespace std; 



double Getprice(double precios[], int size); 


int main (){

double precios[] = {25.00,25.01,25.02,25.03}; 
int size = sizeof(precios) / sizeof(double); 


double total = Getprice(precios,size); 
cout<< "The total price is: $"<<total; 

 return 0; 

}

double Getprice(double precios[], int size){
double total = 0; 

for ( int i = 0; i < size; i++){
    total = total + precios[i]; 

}
  return total; 
}