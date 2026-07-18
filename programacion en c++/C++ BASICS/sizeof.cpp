#include <iostream>
using namespace std; 
//SIZEOF

int main(){

string estudiantes[] = {"estudiante_1", "estudiante_2", "estudiante_3","estudiante_4"}; 

//to find out the size of variable


cout<< sizeof(estudiantes)<<endl; 

//to find out the number of the students 

cout<< sizeof(estudiantes)/ sizeof(string)<<endl; 


//iterate w/ arrays


string amigos[] = {"Andres", "Gabriel","Carmelo"}; 

int lenght = sizeof(amigos) / sizeof(string); 

for(int i = 0; i < lenght; i++){
    cout<<amigos[i]<<endl; 


}





return 0;

}
   





