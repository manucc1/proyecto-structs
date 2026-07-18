#include <iostream>
#include <algorithm>
//arrays and fill 

int main(){

using namespace std; 

 int sizearray = 100; 
 int array[sizearray]; 

 for(int i = 0; i < sizearray; i++){
    array[i]= i + 1;
    cout<<array[i]<<endl; 
}


int bigger = 99;
int comidas[bigger];

fill(comidas, bigger * 1/3, "krusty_krabs"); 






 return 0; 
}