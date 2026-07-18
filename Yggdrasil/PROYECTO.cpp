//librerias
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdlib> 
using namespace std;
//Declaracion de Estructuras
//Aqui comienza Samuel Marquez
string arsenal_armas[5]={"Laser_estandar","Perforante","troyano","Disrupcion","Racimo"};
struct defensas{
    string Escudo;
    defensas *siguiente_defensa=nullptr;
};
struct armas{
    string arma;
    int id_arma;
    armas*siguiente_arma=nullptr;
};
struct Operativo{
    int ID_Clave;
    int Bando;
    int HP_Base;
    int numero_de_escudos;
    int danno;
    string clase;
    string tipo_escudo;
    defensas* puntero_cabeza_defensas=nullptr;
    armas* puntero_principio=nullptr;
    armas* puntero_final=nullptr;
    Operativo* siguiente_operativo=nullptr;
};
Operativo*Cabeza_lista_operativos=nullptr;
//Prototipos de Funciones
void asignar_clase(Operativo*&Nuevo_operativo);
void crear_pila_escudos(Operativo*&Nuevo_operativo);
void crear_armamento(Operativo*&Nuevo_operativo);
void fabricar_operativo();
void insertar_operativos_a_lista(Operativo*& cabeza, Operativo* nuevo_operativo);
void mostrar_defensas_por_id(Operativo*Cabeza_lista_operativos,int id);
void mostrar_defensas(Operativo*aux_operativo);
void mostrar_armas_por_id(Operativo*aux_operativo,int id);
void mostrar_armas(Operativo*aux_operativo);
void mostrar_operativo_por_id(Operativo*Cabeza_lista_operativos, int id);
void imprimir_lista_de_operativos(Operativo*Cabeza_lista_operativos);
void eliminar_operativo_por_id(int id);
void modificar_operativo_por_id(int id);
void eliminar_escudo_superior(Operativo* actual);
void eliminar_primera_arma(Operativo* actual);
void modificar_arma_especifica(int id_op, int id_arma_vieja, int id_arma_nueva);
void agregar_escudo_a_operativo(int id);
void agregar_arma_a_operativo(int id);
void limpiarMemoria();
void mostrarMenu();
void autodestruir_operativo(int id);
bool leer_entero(int &valor);
//Desarrollo de funciones
bool leer_entero(int &valor){//Lee un entero y limpia cin si falla, para evitar bucles infinitos con entradas invalidas
    if(!(cin>>valor)){
        cin.clear();
        cin.ignore(10000,'\n');
        return false;
    }
    return true;
}
void asignar_clase(Operativo*&Nuevo_operativo){//Permite Asignar la clase de un nuevo operativo
    int clase;
    bool clase_valida = false;                                         
    
    
    do{                                                                            
    cout<<"1.Juggernaut (Tanque)"<<endl;
    cout<<"-HP Base: 150"<<endl;
    cout<<"-Arma Base: Danno 15"<<endl;
    cout<<"-Inventario Inicial: 3 Escudos Fisicos "<<endl;
    cout<<"----------------------------------------------"<<endl;
    cout<<"2.Ejecutor (Asesino)"<<endl;
    cout<<"-HP base: 100"<<endl;
    cout<<"-Arma base: Danno 30"<<endl;
    cout<<"Inventario Inicial: 1 Escudo Anti-Plasma"<<endl;
    cout<<"----------------------------------------------"<<endl;
    cout<<"3.Espectro (Hacker)"<<endl;
    cout<<"-HP base:60"<<endl;
    cout<<"-Arma base: Danno 10"<<endl;
    cout<<"Inventario Inicial: Nace sin escudos. Unica clase capaz de encolar el ataque de Control Mental"<<endl;
    if(!(cin>>clase)){
   cin.clear(); 
   cin.ignore(10000 , '\n');
   clase = 0; 
    }
    switch (clase){
        case 1:
            Nuevo_operativo->clase="Juggernaut";
            Nuevo_operativo->HP_Base=150;
            Nuevo_operativo->danno=15;
            Nuevo_operativo->numero_de_escudos=3;
            Nuevo_operativo->tipo_escudo="Fisicos";
            crear_pila_escudos(Nuevo_operativo);
            crear_armamento(Nuevo_operativo);
            clase_valida = true; 
            break;
        case 2:
            Nuevo_operativo->clase="Ejecutor";
            Nuevo_operativo->HP_Base=100;
            Nuevo_operativo->danno=30;
            Nuevo_operativo->numero_de_escudos=1;
            Nuevo_operativo->tipo_escudo="Anti-Plasma";
            crear_pila_escudos(Nuevo_operativo);
            crear_armamento(Nuevo_operativo);
            clase_valida = true; 
            break;
        case 3:
            Nuevo_operativo->clase="Espectro";
            Nuevo_operativo->HP_Base=60;
            Nuevo_operativo->numero_de_escudos=0;                        
            Nuevo_operativo->tipo_escudo="Ninguno"; 
            Nuevo_operativo->danno=10;
            crear_armamento(Nuevo_operativo);
            clase_valida = true; 
            break;
       default:
       cout<<"dato invalido .Por Favor ingrese 1 , 2 o 3"<<endl;
    }
}while(!clase_valida);
}
void crear_pila_escudos(Operativo*&Nuevo_operativo){//Permite crear la pila de escudos de un operativo
    for(int i=0;i<Nuevo_operativo->numero_de_escudos;i++){
        defensas* puntero_nuevo_escudo=new defensas();
        puntero_nuevo_escudo->Escudo=Nuevo_operativo->tipo_escudo;
        puntero_nuevo_escudo->siguiente_defensa=Nuevo_operativo->puntero_cabeza_defensas;
        Nuevo_operativo->puntero_cabeza_defensas=puntero_nuevo_escudo;
    }
}
void crear_armamento(Operativo*&Nuevo_operativo){//Permite crear la cola de armas de un operativo
    int numero_de_blast=(rand()%4)+1;
    for(int i=0;i<numero_de_blast;i++){
        int indice_aleatorio=(rand()%5);
        armas* nueva_arma=new armas();
        nueva_arma->arma=arsenal_armas[indice_aleatorio];
        nueva_arma->id_arma=indice_aleatorio;
        if(Nuevo_operativo->clase!="Espectro" && nueva_arma->arma==arsenal_armas[2]){
            nueva_arma->arma=arsenal_armas[0];
            nueva_arma->id_arma=0;
        }
        if(Nuevo_operativo->puntero_principio==nullptr){
            Nuevo_operativo->puntero_principio = nueva_arma;
            Nuevo_operativo->puntero_final = nueva_arma;
        }
        else{
            Nuevo_operativo->puntero_final->siguiente_arma = nueva_arma;
            Nuevo_operativo->puntero_final = nueva_arma;
        }
    }
}
void fabricar_operativo(){//Permite crear el operativo
    Operativo* Nuevo_operativo=new Operativo();
    cout<<"Introduzca el ID del operativo"<<endl;
    if(!leer_entero(Nuevo_operativo->ID_Clave)){
        cout<<"Error. ID invalido"<<endl;
        delete Nuevo_operativo;
        return;
    }

    Operativo *temp = Cabeza_lista_operativos;
    while(temp!= nullptr){
        if(temp->ID_Clave == Nuevo_operativo->ID_Clave){
        cout<<"Error. ya existe un operativo con el id"<<Nuevo_operativo->ID_Clave<<endl; 
        delete Nuevo_operativo;                                                                                 
        return; 
}
temp = temp->siguiente_operativo;
}

bool bando_valido = false;
do{
cout<<"Selecciona el Bando (1.Resistencia Neon / 2. corporacion OMEGA)"<<endl;
if(leer_entero(Nuevo_operativo->Bando) && (Nuevo_operativo->Bando == 1 || Nuevo_operativo->Bando == 2)){
bando_valido = true;
}
else{
cout<<"Dato invalido por favor ingrese 1 o 2"<<endl;
}
}while(!bando_valido);
                                                              
   
    asignar_clase(Nuevo_operativo);
    insertar_operativos_a_lista(Cabeza_lista_operativos, Nuevo_operativo);

    cout<<"\n Operativo "<<Nuevo_operativo->ID_Clave<<" Guardado con exito\n"<<endl; 
};
//Empieza parte del trabajo de Julio Sequera
void insertar_operativos_a_lista(Operativo*& cabeza, Operativo* nuevo_operativo){
    if(cabeza==nullptr||cabeza->ID_Clave>nuevo_operativo->ID_Clave){
        nuevo_operativo->siguiente_operativo=cabeza;
        cabeza=nuevo_operativo;
    }
    else {
        Operativo* actual = cabeza;
        while (actual->siguiente_operativo != nullptr && actual->siguiente_operativo->ID_Clave < nuevo_operativo->ID_Clave) {
            actual = actual->siguiente_operativo;
        }   
        nuevo_operativo->siguiente_operativo = actual->siguiente_operativo;
        actual->siguiente_operativo = nuevo_operativo;
    }//Finaliza parte del trabajo de Julio Sequera
}


void autodestruir_operativo(int id){
Operativo *actual = Cabeza_lista_operativos; 
Operativo *anterior = nullptr; 

while(actual!=nullptr && actual->ID_Clave !=id){
    anterior = actual; 
    actual = actual->siguiente_operativo; 
}

if(actual == nullptr){
    cout<<"id no encontrado"<<endl; 
    return; 
}

int bando_aliado = actual->Bando; 

cout<<"\nAUTODESTRUCCION ACTIVADA"<<endl; 
cout<<"Operativo"<<id<<"se destruye por su bando"<<endl; 

while(actual->puntero_cabeza_defensas != nullptr)
 eliminar_escudo_superior(actual); 
while(actual->puntero_principio != nullptr)
 eliminar_primera_arma(actual);

if(anterior == nullptr){
Cabeza_lista_operativos = actual->siguiente_operativo;
}
else{
anterior->siguiente_operativo = actual->siguiente_operativo;
}

delete actual; 

Operativo *aliado = Cabeza_lista_operativos;
int aliados_afectados = 0; 

while(aliado!= nullptr){
 if(aliado->Bando == bando_aliado){
aliado->HP_Base = aliado->HP_Base * 1.2; 
aliados_afectados++; 
 }
aliado = aliado->siguiente_operativo; 
}

cout<<aliados_afectados<<" \noperativos del bando "<<bando_aliado<<" recibieron 20% de HP "<<endl; 

}



void mostrar_defensas_por_id(Operativo*Cabeza_lista_operativos,int id){//Permite imprimir las defensas de un operativo al ingresar el id del mismo
    Operativo* aux_operativo=Cabeza_lista_operativos;
    if(aux_operativo==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    while(aux_operativo->ID_Clave!=id){
        aux_operativo=aux_operativo->siguiente_operativo;
        if(aux_operativo==nullptr){
            cout<<"id no encontrado"<<endl;
            return;
        }
    }
    defensas* aux_defensas=aux_operativo->puntero_cabeza_defensas;
    if(aux_defensas==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    cout<<"[CANTIDAD DE ESCUDOS="<<aux_operativo->numero_de_escudos<<"] "<<"[TIPO="<<aux_operativo->tipo_escudo<<"]"<<endl;
    while(aux_defensas!=nullptr){
        cout<<"- "<<aux_defensas->Escudo<<endl;
        aux_defensas = aux_defensas->siguiente_defensa;
    }
}

void mostrar_defensas(Operativo*aux_operativo){//permite imprimir la pila de  defensas
    if(aux_operativo==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    defensas* aux_defensas=aux_operativo->puntero_cabeza_defensas;
    if(aux_defensas==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    cout<<"[CANTIDAD DE ESCUDOS="<<aux_operativo->numero_de_escudos<<"] "<<"[TIPO: "<<aux_operativo->tipo_escudo<<"]"<<endl;
    while(aux_defensas!=nullptr){
    cout<<"- "<<aux_defensas->Escudo<<endl;                                              
    aux_defensas = aux_defensas->siguiente_defensa;                               
    }
}
void mostrar_armas_por_id(Operativo*aux_operativo,int id){//permite imprimir la cola de armas de un operativo al ingresar el id del mismo
    if(aux_operativo==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    while(aux_operativo->ID_Clave!=id){
        aux_operativo=aux_operativo->siguiente_operativo;
        if(aux_operativo==nullptr){
            cout<<"vacio"<<endl;
            return;
        }
    }
    armas*principio_cola=aux_operativo->puntero_principio;
    if(principio_cola==nullptr){
        cout<<"Este operativo no tiene armas"<<endl;
        return;
    }
    cout<<"[ARSENAL DE ARMAS]"<<endl;
    while(principio_cola!=nullptr){
        cout<<principio_cola->arma<<endl;
        principio_cola=principio_cola->siguiente_arma;
    }

}
void mostrar_armas(Operativo*aux_operativo){//permite imprimir la cola de armas
    if(aux_operativo==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    armas*principio_cola=aux_operativo->puntero_principio;
    if(principio_cola==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    cout<<"[ARSENAL DE ARMAS]"<<endl;
    while(principio_cola!=nullptr){
        cout<<principio_cola->arma<<endl;
        principio_cola=principio_cola->siguiente_arma;
    }
}

void mostrar_operativo_por_id(Operativo*Cabeza_lista_operativos, int id){//permite imprimir un operativo mediante su id
    Operativo* aux_cabeza=Cabeza_lista_operativos;
    if(aux_cabeza==nullptr){
        cout<<"Lista vacia"<<endl;
        return;
    }
    while(aux_cabeza->ID_Clave!=id){
        aux_cabeza=aux_cabeza->siguiente_operativo;
        if(aux_cabeza==nullptr){
            cout<<"id no encontrado"<<endl;
            return;
        }
    }
    cout<<"OPERATIVO"<<endl;
    cout<<"ID="<<aux_cabeza->ID_Clave<<endl; cout<<"CLASE="<<aux_cabeza->clase<<endl; cout<<"BANDO="<<aux_cabeza->Bando<<endl; cout<<"HP BASE="<<aux_cabeza->HP_Base<<endl; cout<<"DANNO="<<aux_cabeza->danno<<endl;
    mostrar_defensas(aux_cabeza);
    mostrar_armas(aux_cabeza);
}
void imprimir_lista_de_operativos(Operativo*Cabeza_lista_operativos){//permite imprimir toda la lista de operativos
    Operativo* aux_cabeza=Cabeza_lista_operativos;
    if(aux_cabeza==nullptr){
        cout<<"vacio"<<endl;
        return;
    }
    cout<<"[OPERATIVOS]"<<endl;
    while(aux_cabeza!=nullptr){
        cout<<"ID="<<aux_cabeza->ID_Clave<<endl;  cout<<"CLASE="<<aux_cabeza->clase<<endl; cout<<"BANDO="<<aux_cabeza->Bando<<endl; cout<<"HP BASE="<<aux_cabeza->HP_Base<<endl; cout<<"DANNO="<<aux_cabeza->danno<<endl;
        mostrar_defensas(aux_cabeza);
        mostrar_armas(aux_cabeza);
        aux_cabeza=aux_cabeza->siguiente_operativo;
    }//Aqui termina Samuel Marquez

}//Empieza el trabajo de Gabriel Alvarez
void eliminar_operativo_por_id(int id) {
    Operativo* actual = Cabeza_lista_operativos;
    Operativo* anterior = nullptr;

    //Buscar operativo en la lista
    while (actual != nullptr && actual->ID_Clave != id) {
        anterior = actual;
        actual = actual->siguiente_operativo;
    }

    if (actual == nullptr) {
        cout << "id no encontrado" << endl;
        return;
    }

    //Vaciar los escudos del operativo
    while (actual->puntero_cabeza_defensas != nullptr) {
        eliminar_escudo_superior(actual);
    }

    // Vaciar arma del operativo
    while (actual->puntero_principio != nullptr) {
        eliminar_primera_arma(actual);
    }

    // Desenlazar el operativo
    if (anterior == nullptr) {
        Cabeza_lista_operativos = actual->siguiente_operativo;
    } else {
        anterior->siguiente_operativo = actual->siguiente_operativo;
    }

    //Eliminar el operativo
    delete actual;
    cout << "Operativo " << id << " y todo su inventario eliminado." << endl;
}

void modificar_operativo_por_id(int id) {
    Operativo* aux = Cabeza_lista_operativos;
    while (aux != nullptr && aux->ID_Clave != id) {
        aux = aux->siguiente_operativo;
    }

    if (aux == nullptr) {
        cout << "id no encontrado" << endl;
        return;
    }
 
    int opcion; 
    cout<<"\n##############################"<<endl; 
    cout<<"\n  Modificar Operativo id = "<<id<< " ###"<<endl; 
    cout<<"\n##############################"<<endl; 
    cout<<"Que deseas modificar??? "<<endl; 

    cout<<"1. HP Base (actual: "<<aux->HP_Base<<")"<<endl; 
    cout<<"2. Bando (actual: "<< (aux->Bando ==1? "Resistencia NEON" : "Corporacion OMEGA")<<")"<<endl; 
    cout<<"3.[PUSH] Agregar escudo a la pila"<<endl; 
    cout<<"4.[POP] Eliminar el escudo superior"<<endl; 
    cout<<"5.[ENQUEUE] Agregar Arma a la cola"<<endl; 
    cout<<"6.[DEQUEUE] Disparar la primera arma"<<endl; 
    cout<<"7. Modificar un arma especifica"<<endl; 
    
    cout<<"Seleccione"<<endl;
    if(!leer_entero(opcion)){
        cout<<"Opcion invalida\n";
        return;
    }

    switch(opcion){
case 1: {
    int nueva_hp;
    cout<<"Nueva HP: ";
    if(leer_entero(nueva_hp)) aux->HP_Base = nueva_hp;
    else cout<<"HP invalida\n";
    break;
}

case 2: {
    int nuevo_bando;
    cout<<"Nuevo Bando(1=NEON/2=OMEGA): ";
    if(leer_entero(nuevo_bando) && (nuevo_bando==1 || nuevo_bando==2)){
        aux->Bando = nuevo_bando;
        cout<<"Bando actualizado\n";
    }
    else cout<<"Bando invalido\n";
    break;
}

case 3: agregar_escudo_a_operativo(id); break; 

case 4: 
if(aux->puntero_cabeza_defensas!=nullptr){
eliminar_escudo_superior(aux); 
cout<<"Escudo superior eliminado [POP].\n"; }
else cout<<"No tiene escudos\n"; 
break;   

case 5:
agregar_arma_a_operativo(id); 
break; 

case 6:
if(aux->puntero_principio!=nullptr){
eliminar_primera_arma(aux);
cout<<"Arma retirada [DEQUEUE].\n"; }
else cout<<"No tiene armas";
break; 

case 7: {
int id_vieja, id_nueva;
cout<<"\nArmas: 0=Laser 1=Perforante 2=Troyano 3=Disrupcion 4=Racimo\n";
cout<<"id del arma a reemplazar";
if(!leer_entero(id_vieja)){ cout<<"Error id invalido"<<endl; break; }
cout<<"id del arma nueva";
if(!leer_entero(id_nueva)){ cout<<"Error id invalido"<<endl; break; }

if(id_nueva>= 0 && id_nueva <= 4){
modificar_arma_especifica(id,id_vieja,id_nueva); 
} else{
    cout<<"Error id de arma invalido"<<endl; 
}
break; 
}
default: cout<<"Opcion invalida\n";
    }
}

//eliminar y modificar armas y escudos 
void eliminar_escudo_superior(Operativo* actual) {
    //corrobora que el Operativo existe o no, y de existir si tiene escudo
    if (actual == nullptr || actual->puntero_cabeza_defensas == nullptr) return;
    //Si existe y tiene escudo, procede a borrar los escudos
    defensas* a_borrar = actual->puntero_cabeza_defensas;
    actual->puntero_cabeza_defensas = actual->puntero_cabeza_defensas->siguiente_defensa;

actual->numero_de_escudos--;                                                       

    delete a_borrar;
}

void eliminar_primera_arma(Operativo* actual) {
     //corrobora que el Operativo existe o no, y de existir si tiene un arma
    if (actual == nullptr || actual->puntero_principio == nullptr) return;
    //Si existe y tiene arma, procede a borrar el arma
    armas* a_borrar = actual->puntero_principio;
    actual->puntero_principio = actual->puntero_principio->siguiente_arma;
    if (actual->puntero_principio == nullptr) {
        actual->puntero_final = nullptr;
    }
    
    delete a_borrar;
}

void modificar_arma_especifica(int id_op, int id_arma_vieja, int id_arma_nueva) {
    Operativo* aux = Cabeza_lista_operativos;
    while(aux != nullptr && aux->ID_Clave != id_op) aux = aux->siguiente_operativo;

    if(aux != nullptr) {
        //validar troyano para no-espectros
        if(id_arma_nueva ==2 && aux->clase != "Espectro"){
            cout << "ERROR: El troyano es exclusivo de Espectros" << endl;
            return;
        }
        armas* temp = aux->puntero_principio;
        while(temp != nullptr) {
            if(temp->id_arma == id_arma_vieja) {
                temp->id_arma = id_arma_nueva;
                temp->arma = arsenal_armas[id_arma_nueva];
                cout << "Arma Actualizada" << endl;
                return;
            }
            temp = temp->siguiente_arma;
        }
        cout << "arma no encontrada en el arsenal" << endl;
    }//Termina el trabajo de Gabriel Alvarez
}

//Empieza el trabajo de Julio Sequera
void agregar_escudo_a_operativo(int id){
    Operativo*aux = Cabeza_lista_operativos;

    //Buscar Operativo
    while(aux!=nullptr && aux->ID_Clave!=id){
        aux=aux->siguiente_operativo;
    }

    if(aux==nullptr){
        cout<<"id no encontrado"<<endl;
        return;
    }
    if(aux->clase == "Espectro"){
       cout<<"Error los espectros no pueden equipar escudos"<<endl;
       return;
    }
    //Crear Escudo
    defensas*nuevo_escudo= new defensas();
    nuevo_escudo->Escudo = aux->tipo_escudo;
    //Agregar escudo
    nuevo_escudo->siguiente_defensa=aux->puntero_cabeza_defensas;
    aux->puntero_cabeza_defensas=nuevo_escudo;
    //Actualizar cantidad de Escudos
    aux->numero_de_escudos++;
    cout<<"Escudo agregado"<<endl;
}

void agregar_arma_a_operativo(int id){
    Operativo*aux= Cabeza_lista_operativos;

    //Buscar Operativo
    while(aux!=nullptr && aux->ID_Clave != id){
        aux=aux->siguiente_operativo;

    }
    if(aux==nullptr) return;

    int id_arma_nueva = rand()%5;

    if(id_arma_nueva==2 && aux->clase !="Espectro"){
        id_arma_nueva=0;
    }
    armas* nueva_arma=new armas();
    nueva_arma->id_arma=id_arma_nueva;
    nueva_arma->arma=arsenal_armas[id_arma_nueva];
    nueva_arma-> siguiente_arma= nullptr;
    //agregar arma
    if(aux->puntero_principio==nullptr){
        aux->puntero_principio=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    else{
        aux->puntero_final->siguiente_arma =nueva_arma;
        aux->puntero_final=nueva_arma;
        }
        cout<<"Arma equipada"<<endl;
}

void limpiarMemoria(){
    Operativo*actual = Cabeza_lista_operativos;
    int cantidad=0;
    while(actual!=nullptr){
        Operativo* temp=actual;
        actual=actual->siguiente_operativo;

        //Eliminar pila de Escudos
        while(temp->puntero_cabeza_defensas!=nullptr){
            eliminar_escudo_superior(temp);
        }
        //Eliminar Cola de Armas
        while(temp->puntero_principio!=nullptr){
            eliminar_primera_arma(temp);
            }
            delete temp;
            cantidad++;
        }
        Cabeza_lista_operativos=nullptr;
        cout<<"Limpieza completada. "<<cantidad<<" operativos eliminados"<<endl;
}//termina el trabajo de Julio Sequera
//empieza el trabajo de Jesus Manucci
void mostrarMenu(){
cout<<"\n#################################\n"; 
cout<<" -------OPERACION YGGDRASIL------- ";
cout<<"\n#################################\n"; 
cout<<"1. Inyectar nuevo Operativo"<<endl; 
cout<<"2. Ver todos los Operativos"<<endl;
cout<<"3. Buscar Operativo por id"<<endl;                                       
cout<<"4. Modificar Operativo"<<endl; 
cout<<"5. Eliminar Operativo"<<endl;
cout<<"6. Ver escudos de un operativo"<<endl; 
cout<<"7.Ver arsenal de un operativo"<<endl; 
cout<<"8. Limpiar Memoria y Salir"<<endl;
cout<<"9. Autodestruir Operativo"<<endl; 
cout<<"\n#################################\n"; 
cout<<"Selecciona una opcion: ";

}


int main(){
        srand(time(NULL));    
    int opcion, id_buscado; 

    do{

    system("cls");
    mostrarMenu();
    if(!leer_entero(opcion)){
        cout<<"Opcion invalida\n";
        system("pause");
        continue;
    }

    switch(opcion){
        case 1: fabricar_operativo(); break;
        case 2: imprimir_lista_de_operativos(Cabeza_lista_operativos); break;
        case 3:
        cout<<"Ingresa el id del operativo:  ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        mostrar_operativo_por_id(Cabeza_lista_operativos, id_buscado);
        break;

        case 4:
        cout<<"Ingresa el id del operativo a Modificar:  ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        modificar_operativo_por_id(id_buscado);
        break;

        case 5:
        cout<<"Ingrese el id del operativo a Eliminar:  ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        eliminar_operativo_por_id(id_buscado);
        break;

        case 6:
        cout<<"Ingrese el id del operativo: ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        mostrar_defensas_por_id(Cabeza_lista_operativos,id_buscado);
        break;

        case 7:
        cout<<"Ingrese el id del operativo: ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        mostrar_armas_por_id(Cabeza_lista_operativos,id_buscado);
        break;
        
        case 8:
        limpiarMemoria(); 
        cout<<"Saliendo de YGGDRASIL "<<endl; 
        break; 
        
           case 9:
        cout<<"Ingrese el ID del operativo a destruir: "<<endl;
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        autodestruir_operativo(id_buscado);
        break;
        default: cout<<"Opcion invalida\n"; 

     

    }
    if(opcion!=8){
        cout<<"\n";
        system("pause"); 
    }

    }while(opcion!=8); 

    return 0; 
}//termina el trabajo de Jesus Manucci