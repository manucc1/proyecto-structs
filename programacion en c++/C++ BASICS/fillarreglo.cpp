#include <Iostream>


int main(){
using namespace std; 


string comidas[6];
int tam = sizeof(comidas)/ sizeof(string); 
string temp; 

for(int i = 0; i < tam; i++){
cout<<"Enter your favorites meals  or 's' for exit #"<<i + 1<<":"<<endl; 
getline(cin, temp); 

if(temp == "s"){
break; 

}else {
    comidas[i] = temp; 
}

}

cout<<"your favorites meals are:"<<endl; 

for(string comida : comidas){
   cout<<comida<<endl;  

   if(comida == ""){
    break; 
   }
}


    return 0; 
}