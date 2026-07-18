#include <iostream>

namespace primero {   
   int x = 2; 
}

namespace segundo {   
   int x = 6; 
}



int main() {   

    using std::cout;

    cout<< "x es igual a "<< segundo::x; 
      
    return 0; 
 }