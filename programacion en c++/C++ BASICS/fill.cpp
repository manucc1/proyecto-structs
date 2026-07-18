#include <iostream> 
#include <string>
#include <algorithm>


int main(){
    using namespace std; 

    int sizearray = 99; 
    string comidas[sizearray]; 

fill(comidas , comidas + 33, "pizza" ); 
fill(comidas + 33 , comidas + 66 , "burguers" ); 
fill(comidas +  66 , comidas + 99, "tajadas" ); 


    for( string comida : comidas){
    cout<<comida<<endl; 
}








    return 0; 
}