 #include <iostream> 
using namespace std; 


int Factorial(int n); 



 int main(){

int n; 
int result; 


cout<<"Enter the factorial you want to calculate"<<endl; 
cin>>n; 


result = Factorial(n); 

cout<<"the result of your factorial is: "<<result<<endl; 





    return 0; 
 }

 int Factorial(int n){
if(n==0){
    n = 1; 
    return n; 
}
else {
    n = n * Factorial(n-1); 
    return n; 
}

 }