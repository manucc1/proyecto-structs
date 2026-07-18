#include <iostream>

void mostrarsaldo(double saldo); 
double deposito(); 
double retirar(double saldo); 



int main(){
using namespace std; 

double saldo = 100; 
int opc; 


do{
    cout<<"***************************"<<endl; 
    cout<<"BANK ACCOUNT"<<endl; 
    cout<<"***************************"<<endl; 
    cout<<"Choose an option"<<endl; 
    cout<<"1. Show Balance"<<endl; 
    cout<<"2. Deposit Money"<<endl; 
    cout<<"3. Withdraw Money"<<endl; 
    cout<<"4. Exit"<<endl; 
    cin>>opc; 
  
switch (opc){
    case 1:
    mostrarsaldo(saldo); 
    break;
    case 2:
    saldo = saldo + deposito(); 
    cout<<"BALANCE $"<<saldo<<endl; 
    break; 
    case 3:
    saldo = saldo - retirar(saldo); 
    cout<<"BALANCE $"<<saldo<<endl; 
    break; 
default:
    break;
}


}while (opc != 4);{
    cout<<"!!Thanks for trusting us!!"; 
}


   
 return 0; 
}

void mostrarsaldo(double saldo){
   std:: cout<<"BALANCE $"<<saldo<<std::endl; 
}
double deposito(){
    double deposit; 
    std::cout<<"Enter the amount to deposit: "; 
    std::cin>>deposit; 

    if(deposit < 0 ){
        std::cout<<"No valide Action";
    }else 
    return deposit; 

}
double retirar(double saldo){
   double withdraw; 
    std::cout<<"Enter amount to withdraw: "; 
    std::cin>>withdraw; 

    if(withdraw > saldo){
        std::cout<<"!!Insufficient funds!!"<<std::endl;
        return 0; 
    }else if(withdraw < 0){
        std::cout<<"!!Amount is not valid!!"; 
        return 0; 
    }else{
        std::cout<<"!!Sucessfull withdraw!!"<<std::endl;
        return withdraw; 
    }
}