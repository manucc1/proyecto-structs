#include <iostream>
#include <vector>
using namespace std; 


void ordenarVector(vector<int>& vec); 


int main(){

vector<int> myVector{44,66,88,11,99}; 
int sizeV = myVector.size(); 

cout<<"desordered Vector: "<<endl; 
for(int i = 0; i < sizeV; i++  ){
    cout<<myVector[i]<<" "; 
}
cout<<endl; 
 
ordenarVector(myVector); 

cout<<"ordered Vector: "<<endl; 
for(int i= 0; i < sizeV; i++  ){
    cout<<myVector[i]<<" "; 
}

    return 0; 
}


void ordenarVector(vector<int>& vec){
    int sizeV = vec.size(); 
    for(int i = 0; i < sizeV - 1 ; i++ ){
        for(int j = 0; j < sizeV - i - 1; j++){
            if(vec[j]> vec[j+1]){
                swap(vec[j], vec[j+1]);
            }
        }
    }


}