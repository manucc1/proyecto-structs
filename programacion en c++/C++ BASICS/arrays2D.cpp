#include <iostream>


int main(){
using namespace std; 

string array[][3] = {{"Honda","Nissan","BMW"},
                     {"Toyota","JAC","Chevrolet"},
                     {"Audi","Ferrari","Pagani"},};


int filas = sizeof(array) / sizeof(array[0]); 
int columnas = sizeof(array[0]) / sizeof(array[0][0]); 

for(int i = 0; i < filas;i++) {
  for(int j = 0; j < columnas; j++ ){
      cout<<array[i][j]<<" "; 
  }
  cout<<endl; 
}



    
    
    
    return 0; 
}