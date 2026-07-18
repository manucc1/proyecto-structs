#include <iostream>
#include <algorithm>

int main(){
    using namespace std; 

double a;
double b; 
double c; 
double d; 
double e; 
double f; 
double g; 
double h; 
double i; 
double j;
double resultado; 
double resultadoM; 

cout<<"Ingresa el primer numero"<<endl; 
cin>>a; 
cout<<"Ingresa el segundo numero"<<endl; 
cin>>b; 
cout<<"Ingresa el tercer numero"<<endl; 
cin>>c; 
cout<<"Ingresa el cuarto numero"<<endl; 
cin>>d; 
cout<<"Ingresa el quinto numero"<<endl; 
cin>>e;
cout<<"Ingresa el sexto numero"<<endl; 
cin>>f; 
cout<<"Ingresa el septimo numero"<<endl; 
cin>>g; 
cout<<"Ingresa el octavo numero"<<endl; 
cin>>h; 
cout<<"Ingresa el noveno numero"<<endl; 
cin>>i; 
cout<<"Ingresa el decimo numero"<<endl; 
cin>>j; 

resultado = (a+b+c+d+e+f+g+h+i+j);
resultadoM = max({a,b,c,d,e,f,g,h,i,j}); 

cout<<"El resultado es "<<resultado<<endl; 
cout<<"El mayor numero es "<<resultadoM<<endl; 


















    return 0;
}