#include <iostream>
#include <ctime>



using namespace std; 

char eleccion; 
string vector[] ={"carro","casa","mouse","lapop","lapiz"}; 
void JugarPartida(); 
int nA = 6; 


int main(){



while(true){  
   
    cout<<" ::::Bienvenido al juego del ahorcado!:::: "<<endl;  
    cout<< "Elige una opcion"<<endl; 
    cout<< "1.JUGAR"<<endl; 
    cout<<"2.SALIR"<<endl; 
    cout<<"Eleccion:"; 
    cin>>eleccion; 

    switch(eleccion){
       case '1':
       JugarPartida(); 
       return 0; 
        break;
       case '2':
        return 0; 
         break; 
    }
}

return 0; 
}
 


void JugarPartida(){
    srand((int)time(NULL)); 
    nA = rand()%5; 

    string palabra = vector[nA]; 
    int letras_palabras = palabra.length(); 

    cout<<"Su palabra tiene "<<letras_palabras<<" letras "; 

//creando guiones

string guiones = ""; 
for(int i = letras_palabras; i > 0; i--){

    guiones += "_ ";

}

cout<<guiones<<endl; 

//el usuario ingresa una letra
char letra; 
cout<<"Ingresa una letra"<<endl; 
cin>>letra; 


bool encontrada = false; 

for(int i = letras_palabras - 1; i >= 0; i--){
   if(palabra[i] == letra){
      encontrada = true; 
   }
}


if(encontrada){
    cout<<"La letra es correcta"<<endl; 
}else{
    cout<<"La letra es incorrecta"<<endl; 
}

}






 