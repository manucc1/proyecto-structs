//Proyecto Yggdrasil - Estructuras de Datos
//Integrantes: Jesus Manucci, Julio Sequera, Samuel Marquez, Gabriel Alvarez
//librerias
#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <windows.h>
using namespace std;
//Declaracion de Estructuras
string arsenal_armas[5]={"Laser_estandar","Perforante","troyano","Disrupcion","Racimo"};
string arsenal_blast[5]={"Laser","EMP","Troyano","Disrupcion","Racimo"};
struct defensas{
    string Escudo;
    int resistencia=0;//cuanto daño absorbe antes de romperse (Defensa en Danno=Ataque-Defensa)
    int durabilidad=1;//golpes que aguanta antes de romperse (catalogo: valor2 Durabilidad)
    int costo_uso=0;//HP que le cuesta al operativo cada vez que este escudo absorbe (catalogo: valor3 Costo_uso)
    defensas *siguiente_defensa=nullptr;
};
struct armas{
    string arma;
    int id_arma;
    int tipo_arma=0;//0=generico (danno de clase); 1-5=Blast (ver combate)
    int danno_arma=0;//0=usa el danno de la clase; >0 = danno propio (armas del catalogo)
    int municion=-1;//-1=no aplica (arma de un solo uso); >0 = disparos restantes (catalogo: valor2 Municion)
    string categoria="";//categoria del catalogo (Area/Precision/Hackeo/Cuerpo_A_Cuerpo/etc), vacio si no es del catalogo
    armas*siguiente_arma=nullptr;
};
struct Operativo{
    int ID_Clave;
    int Bando;
    int HP_Base;
    int numero_de_escudos;
    int danno;
    int fortaleza=0;//defensa plana: se resta al danno recibido antes de pasar por el escudo (heroes/personajes)
    int rapidez=10;//determina quien ataca primero en un nodo; el Peso de las armas la reduce
    string clase;
    string tipo_escudo;
    defensas* puntero_cabeza_defensas=nullptr;
    armas* puntero_principio=nullptr;
    armas* puntero_final=nullptr;
    Operativo* siguiente_operativo=nullptr;
};
struct NodoBTree4{
    Operativo* ocupantes[3]={};
    NodoBTree4* hijos[4]={};
    int cantidad_ocupantes=0;
    NodoBTree4* puntero_padre=nullptr;
};
Operativo*Cabeza_lista_operativos=nullptr;
NodoBTree4* raiz_arbol=nullptr;

//datos cargados desde heroes (1).txt y personajes (1).txt
struct DatoUnidad{
    int id;
    string nombre;
    int fortaleza;//-1 si el campo venia como "-"
    int danno;//-1 si el campo venia como "-"
    int salud;
    int rapidez;
};
DatoUnidad* datos_heroes=nullptr;
int cantidad_datos_heroes=0;
DatoUnidad* datos_personajes=nullptr;
int cantidad_datos_personajes=0;

//datos cargados desde armas (1).txt y escudos (1).txt
struct DatoEquipo{
    int id;
    string nombre;
    string categoria;
    int valor1;
    int valor2;
    int valor3;
};
DatoEquipo* datos_armas=nullptr;
int cantidad_datos_armas=0;
DatoEquipo* datos_escudos=nullptr;
int cantidad_datos_escudos=0;
//Prototipos de Funciones
int resistencia_por_tipo(string tipo_escudo);
bool asignar_clase(Operativo*&Nuevo_operativo);
void crear_pila_escudos(Operativo*&Nuevo_operativo);
void crear_armamento(Operativo*&Nuevo_operativo);
void fabricar_operativo();
void insertar_operativos_a_lista(Operativo*& cabeza, Operativo* nuevo_operativo);
void insertar_en_arbol(Operativo* nuevo);
void imprimir_arbol(NodoBTree4* nodo, int nivel);
void buscar_en_arbol_con_ruta(int id);
void liberar_arbol(NodoBTree4* nodo);
NodoBTree4* buscar_hoja_mas_chica(NodoBTree4* nodo);
void arreglar_underflow(NodoBTree4* nodo);
void quitar_ocupante_de_hoja(NodoBTree4* hoja, int pos);
bool quitar_operativo_del_arbol(int id);
void destruir_operativo_completo(Operativo* victima);
void resolver_combate_en_nodo(NodoBTree4* nodo);
void combate_automatico(NodoBTree4* nodo);
void aplicar_danno_a_operativo(NodoBTree4* nodo, int indice, int danno);
void aplicar_danno_a_nodo(NodoBTree4* nodo, int danno);
void agregar_arma_blast_a_operativo(int id);
void agregar_arma_blast_especifico(int id, int tipo);
void invocar_heroe(int numero);
void crear_arma_personalizada();
void crear_arma_desde_catalogo();
void agregar_escudo_desde_catalogo();
bool crear_operativo_personalizado();
void crear_operativo_simulado(int id, int bando);
void contar_sobrevivientes_inorden(NodoBTree4* nodo, int &neon, int &omega);
void iniciar_simulacion();
string limpiar_linea(string linea);
int extraer_numero(string linea);
void cargar_archivo_unidades(string nombre_archivo, DatoUnidad*& arreglo, int& cantidad);
void mostrar_datos_unidad(DatoUnidad* arreglo, int cantidad);
void cargar_archivo_equipo(string nombre_archivo, DatoEquipo*& arreglo, int& cantidad);
void mostrar_datos_equipo(DatoEquipo* arreglo, int cantidad);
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
bool entrada_agotada();
//Desarrollo de funciones
bool ultima_entrada_agotada=false;//se actualiza en cada leer_entero, antes de limpiar cin

bool entrada_agotada(){//true si la ultima lectura fallo por EOF (stdin cerrado), no por dato invalido
    return ultima_entrada_agotada;
}

bool leer_entero(int &valor){//Lee un entero y limpia cin si falla, para evitar bucles infinitos con entradas invalidas
    if(!(cin>>valor)){
        ultima_entrada_agotada=cin.eof();
        cin.clear();
        cin.ignore(10000,'\n');
        return false;
    }
    ultima_entrada_agotada=false;
    return true;
}

string limpiar_linea(string linea){//quita el \r y \n que puedan quedar al final de una linea leida del archivo
    while(!linea.empty() && (linea.back()=='\r' || linea.back()=='\n')) linea.pop_back();
    return linea;
}

int extraer_numero(string linea){//quita el comentario despues de # y los espacios; "-" se vuelve -1
    size_t pos_numeral=linea.find('#');
    if(pos_numeral!=string::npos) linea=linea.substr(0,pos_numeral);

    string limpio="";
    for(size_t i=0;i<linea.size();i++){
        char c=linea[i];
        if(c!=' ' && c!='\t' && c!='\r' && c!='\n') limpio+=c;
    }
    if(limpio=="-" || limpio=="") return -1;
    return atoi(limpio.c_str());
}

void cargar_archivo_unidades(string nombre_archivo, DatoUnidad*& arreglo, int& cantidad){//lee heroes/personajes desde un .txt
    ifstream archivo(nombre_archivo.c_str());
    if(!archivo.is_open()){
        cout<<"No se pudo abrir "<<nombre_archivo<<endl;
        cantidad=0;
        return;
    }

    string linea;
    getline(archivo, linea);//primera linea: cantidad de registros
    cantidad=atoi(limpiar_linea(linea).c_str());

    getline(archivo, linea);//consume el primer "---"

    arreglo=new DatoUnidad[cantidad];

    for(int i=0;i<cantidad;i++){
        getline(archivo, linea); arreglo[i].id=atoi(limpiar_linea(linea).c_str());
        getline(archivo, linea); arreglo[i].nombre=limpiar_linea(linea);
        getline(archivo, linea); arreglo[i].fortaleza=extraer_numero(linea);
        getline(archivo, linea); arreglo[i].danno=extraer_numero(linea);
        getline(archivo, linea); arreglo[i].salud=extraer_numero(linea);
        getline(archivo, linea); arreglo[i].rapidez=extraer_numero(linea);
        getline(archivo, linea);//consume el "---" que sigue
    }

    archivo.close();
    cout<<nombre_archivo<<": "<<cantidad<<" registros cargados"<<endl;
}

void mostrar_datos_unidad(DatoUnidad* arreglo, int cantidad){//imprime nombre y stats de heroes/personajes cargados
    if(cantidad==0){ cout<<"(sin datos)"<<endl; return; }
    for(int i=0;i<cantidad;i++){
        cout<<"ID="<<arreglo[i].id<<" "<<arreglo[i].nombre<<" | Salud="<<arreglo[i].salud;
        if(arreglo[i].fortaleza!=-1) cout<<" | Fortaleza="<<arreglo[i].fortaleza;
        if(arreglo[i].danno!=-1) cout<<" | Danno="<<arreglo[i].danno;
        cout<<" | Rapidez="<<arreglo[i].rapidez<<endl;
    }
}

void cargar_archivo_equipo(string nombre_archivo, DatoEquipo*& arreglo, int& cantidad){//lee armas/escudos desde un .txt
    ifstream archivo(nombre_archivo.c_str());
    if(!archivo.is_open()){
        cout<<"No se pudo abrir "<<nombre_archivo<<endl;
        cantidad=0;
        return;
    }

    string linea;
    getline(archivo, linea);//primera linea: cantidad de registros
    cantidad=atoi(limpiar_linea(linea).c_str());

    getline(archivo, linea);//consume el primer "---"

    arreglo=new DatoEquipo[cantidad];

    for(int i=0;i<cantidad;i++){
        getline(archivo, linea); arreglo[i].id=atoi(limpiar_linea(linea).c_str());
        getline(archivo, linea); arreglo[i].nombre=limpiar_linea(linea);
        getline(archivo, linea); arreglo[i].categoria=limpiar_linea(linea);
        getline(archivo, linea); arreglo[i].valor1=extraer_numero(linea);
        getline(archivo, linea); arreglo[i].valor2=extraer_numero(linea);
        getline(archivo, linea); arreglo[i].valor3=extraer_numero(linea);
        getline(archivo, linea);//consume el "---" que sigue
    }

    archivo.close();
    cout<<nombre_archivo<<": "<<cantidad<<" registros cargados"<<endl;
}

void mostrar_datos_equipo(DatoEquipo* arreglo, int cantidad){//imprime nombre, categoria y valores de armas/escudos cargados
    if(cantidad==0){ cout<<"(sin datos)"<<endl; return; }
    for(int i=0;i<cantidad;i++){
        cout<<"ID="<<arreglo[i].id<<" "<<arreglo[i].nombre<<" ("<<arreglo[i].categoria<<")";
        cout<<" | Valor1="<<arreglo[i].valor1<<" | Valor2="<<arreglo[i].valor2<<" | Valor3="<<arreglo[i].valor3<<endl;
    }
}

bool asignar_clase(Operativo*&Nuevo_operativo){//Permite Asignar la clase de un nuevo operativo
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
    if(!leer_entero(clase)){
        if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando creacion."<<endl; return false; }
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
    return true;
}
int resistencia_por_tipo(string tipo_escudo){//cuanto absorbe cada tipo de escudo antes de romperse
    //Fisicos=30 esta confirmado por el ejemplo de la guia (Tanque absorbe 30 de un golpe de 50).
    //Anti-Plasma y Espejo no tienen un valor dado en la guia; son una estimacion razonable.
    if(tipo_escudo=="Fisicos" || tipo_escudo=="Fisico") return 30;
    if(tipo_escudo=="Anti-Plasma") return 15;
    if(tipo_escudo=="Espejo") return 35;
    return 0;
}

void crear_pila_escudos(Operativo*&Nuevo_operativo){//Permite crear la pila de escudos de un operativo
    for(int i=0;i<Nuevo_operativo->numero_de_escudos;i++){
        defensas* puntero_nuevo_escudo=new defensas();
        puntero_nuevo_escudo->Escudo=Nuevo_operativo->tipo_escudo;
        puntero_nuevo_escudo->resistencia=resistencia_por_tipo(Nuevo_operativo->tipo_escudo);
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
if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando creacion."<<endl; delete Nuevo_operativo; return; }
cout<<"Dato invalido por favor ingrese 1 o 2"<<endl;
}
}while(!bando_valido);


    if(!asignar_clase(Nuevo_operativo)){
        delete Nuevo_operativo;
        return;
    }
    insertar_operativos_a_lista(Cabeza_lista_operativos, Nuevo_operativo);
    insertar_en_arbol(Nuevo_operativo);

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
    }
}

//Arbol B-4 (Entrega 2)
void insertar_en_arbol(Operativo* nuevo){
    //si el arbol esta vacio, el nuevo operativo se convierte en la raiz
    if(raiz_arbol==nullptr){
        NodoBTree4* nueva_raiz=new NodoBTree4();
        nueva_raiz->ocupantes[0]=nuevo;
        nueva_raiz->cantidad_ocupantes=1;
        raiz_arbol=nueva_raiz;
        return;
    }

    //bajar desde la raiz hasta la hoja donde corresponde insertar
    NodoBTree4* actual=raiz_arbol;
    while(actual->hijos[0]!=nullptr){
        int indice_hijo=0;
        while(indice_hijo<actual->cantidad_ocupantes && nuevo->ID_Clave > actual->ocupantes[indice_hijo]->ID_Clave){
            indice_hijo++;
        }
        actual=actual->hijos[indice_hijo];
    }

    //"clave" es lo que estamos insertando en este momento; "hijo_der" es su hijo
    //derecho. Casi siempre hijo_der es nulo (estamos en una hoja); cuando un nodo
    //se divide, la clave del medio sube con el nodo nuevo como hijo derecho
    Operativo* clave=nuevo;
    NodoBTree4* hijo_der=nullptr;

    while(actual!=nullptr){

        if(actual->cantidad_ocupantes < 3){
            //hay espacio: se inserta ordenado corriendo los mayores un lugar
            int pos=actual->cantidad_ocupantes;
            while(pos>0 && actual->ocupantes[pos-1]->ID_Clave > clave->ID_Clave){
                actual->ocupantes[pos]=actual->ocupantes[pos-1];
                actual->hijos[pos+1]=actual->hijos[pos];
                pos--;
            }
            actual->ocupantes[pos]=clave;
            actual->hijos[pos+1]=hijo_der;
            if(hijo_der!=nullptr) hijo_der->puntero_padre=actual;
            actual->cantidad_ocupantes++;
            return;
        }

        //el nodo esta lleno (3 ocupantes): toca dividirlo. primero se ordenan
        //a mano los 3 que ya habia mas el nuevo, segun donde caiga "clave"
        Operativo* val[4];
        NodoBTree4* hij[5];

        if(clave->ID_Clave < actual->ocupantes[0]->ID_Clave){
            val[0]=clave;              val[1]=actual->ocupantes[0]; val[2]=actual->ocupantes[1]; val[3]=actual->ocupantes[2];
            hij[0]=actual->hijos[0];   hij[1]=hijo_der;              hij[2]=actual->hijos[1];      hij[3]=actual->hijos[2]; hij[4]=actual->hijos[3];
        }
        else if(clave->ID_Clave < actual->ocupantes[1]->ID_Clave){
            val[0]=actual->ocupantes[0]; val[1]=clave;              val[2]=actual->ocupantes[1]; val[3]=actual->ocupantes[2];
            hij[0]=actual->hijos[0];      hij[1]=actual->hijos[1];  hij[2]=hijo_der;              hij[3]=actual->hijos[2]; hij[4]=actual->hijos[3];
        }
        else if(clave->ID_Clave < actual->ocupantes[2]->ID_Clave){
            val[0]=actual->ocupantes[0]; val[1]=actual->ocupantes[1]; val[2]=clave;              val[3]=actual->ocupantes[2];
            hij[0]=actual->hijos[0];      hij[1]=actual->hijos[1];      hij[2]=actual->hijos[2];  hij[3]=hijo_der;         hij[4]=actual->hijos[3];
        }
        else{
            val[0]=actual->ocupantes[0]; val[1]=actual->ocupantes[1]; val[2]=actual->ocupantes[2]; val[3]=clave;
            hij[0]=actual->hijos[0];      hij[1]=actual->hijos[1];      hij[2]=actual->hijos[2];      hij[3]=actual->hijos[3]; hij[4]=hijo_der;
        }

        //"actual" se queda con los 2 valores menores
        actual->ocupantes[0]=val[0];
        actual->ocupantes[1]=val[1];
        actual->ocupantes[2]=nullptr;
        actual->cantidad_ocupantes=2;
        actual->hijos[0]=hij[0];
        actual->hijos[1]=hij[1];
        actual->hijos[2]=hij[2];
        actual->hijos[3]=nullptr;

        //se crea un nodo nuevo con el valor mayor
        NodoBTree4* nodo_nuevo=new NodoBTree4();
        nodo_nuevo->ocupantes[0]=val[3];
        nodo_nuevo->cantidad_ocupantes=1;
        nodo_nuevo->hijos[0]=hij[3];
        nodo_nuevo->hijos[1]=hij[4];
        nodo_nuevo->puntero_padre=actual->puntero_padre;

        if(nodo_nuevo->hijos[0]!=nullptr) nodo_nuevo->hijos[0]->puntero_padre=nodo_nuevo;
        if(nodo_nuevo->hijos[1]!=nullptr) nodo_nuevo->hijos[1]->puntero_padre=nodo_nuevo;

        Operativo* val_medio=val[2]; //este es el que sube al padre

        if(actual->puntero_padre==nullptr){
            //"actual" era la raiz: hay que crear una raiz nueva
            NodoBTree4* raiz_nueva=new NodoBTree4();
            raiz_nueva->ocupantes[0]=val_medio;
            raiz_nueva->cantidad_ocupantes=1;
            raiz_nueva->hijos[0]=actual;
            raiz_nueva->hijos[1]=nodo_nuevo;
            actual->puntero_padre=raiz_nueva;
            nodo_nuevo->puntero_padre=raiz_nueva;
            raiz_arbol=raiz_nueva;
            return;
        }

        //no era la raiz: el valor del medio sigue subiendo, se intenta
        //insertar en el padre en la siguiente vuelta del bucle
        clave=val_medio;
        hijo_der=nodo_nuevo;
        actual=actual->puntero_padre;
    }
}

void imprimir_arbol(NodoBTree4* nodo, int nivel){//imprime el arbol de forma jerarquica, un nodo por linea
    if(nodo==nullptr) return;

    //indentacion segun el nivel para reflejar la jerarquia
    for(int i=0;i<nivel*4;i++) cout<<" ";

    //un nodo = una linea, con todos sus ocupantes (ID y Bando) juntos
    cout<<"[";
    for(int i=0;i<nodo->cantidad_ocupantes;i++){
        cout<<"ID="<<nodo->ocupantes[i]->ID_Clave<<" BANDO="<<nodo->ocupantes[i]->Bando;
        if(i<nodo->cantidad_ocupantes-1) cout<<" | ";
    }
    cout<<"]"<<endl;

    //bajar recursivamente a cada hijo (un nodo con N ocupantes tiene hasta N+1 hijos)
    for(int i=0;i<=nodo->cantidad_ocupantes;i++){
        imprimir_arbol(nodo->hijos[i], nivel+1);
    }
}

void buscar_en_arbol_con_ruta(int id){//busca un id e imprime la ruta de nodos recorrida desde la raiz
    if(raiz_arbol==nullptr || (raiz_arbol->cantidad_ocupantes==0 && raiz_arbol->hijos[0]==nullptr)){ cout<<"ID no encontrado en el arbol"<<endl; return; }

    NodoBTree4* nodo=raiz_arbol;
    int nivel=0;
    while(nodo!=nullptr){
        //imprimir el nodo actual en la ruta
        if(nivel==0) cout<<"Raiz [";
        else cout<<" -> Hijo"<<nivel<<" [";
        for(int i=0;i<nodo->cantidad_ocupantes;i++){
            cout<<nodo->ocupantes[i]->ID_Clave;
            if(i<nodo->cantidad_ocupantes-1) cout<<"|";
        }
        cout<<"]";

        //buscar el id en este nodo
        for(int i=0;i<nodo->cantidad_ocupantes;i++){
            if(nodo->ocupantes[i]->ID_Clave==id){
                cout<<" -> Encontrado en este nodo"<<endl;
                return;
            }
        }

        //descender al hijo correcto
        int indice_hijo=0;
        while(indice_hijo<nodo->cantidad_ocupantes && id>nodo->ocupantes[indice_hijo]->ID_Clave) indice_hijo++;
        nodo=nodo->hijos[indice_hijo];
        nivel++;
    }

    cout<<endl<<"ID no encontrado en el arbol"<<endl;
}

void liberar_arbol(NodoBTree4* nodo){//libera los nodos del arbol (los Operativo se liberan aparte, en limpiarMemoria)
    if(nodo==nullptr) return;
    //un nodo con N ocupantes tiene a lo sumo N+1 hijos validos; recorrer hasta 4 arrastra
    //punteros de hijos obsoletos que quedan tras un underflow y libera el mismo subarbol dos veces
    for(int i=0;i<=nodo->cantidad_ocupantes;i++) liberar_arbol(nodo->hijos[i]);
    delete nodo;
}

NodoBTree4* buscar_hoja_mas_chica(NodoBTree4* nodo){//baja por el primer hijo hasta llegar a una hoja
    while(nodo->hijos[0]!=nullptr){
        nodo=nodo->hijos[0];
    }
    return nodo;
}

void arreglar_underflow(NodoBTree4* nodo){//nodo tiene 0 ocupantes: pide prestado a un hermano o se fusiona con uno
    //el arbol sube un nivel por vuelta, asi que en un arbol sano esto termina rapido;
    //el tope evita que quede colgado si algun puntero_padre queda mal armado
    int vueltas_seguridad=0;
    while(nodo->cantidad_ocupantes==0 && nodo->puntero_padre!=nullptr && vueltas_seguridad<1000){
        vueltas_seguridad++;
        NodoBTree4* padre=nodo->puntero_padre;

        //encontrar el indice de "nodo" entre los hijos del padre
        int idx=0;
        while(padre->hijos[idx]!=nodo) idx++;

        NodoBTree4* hermano_izq=(idx>0)? padre->hijos[idx-1] : nullptr;
        NodoBTree4* hermano_der=(idx<padre->cantidad_ocupantes)? padre->hijos[idx+1] : nullptr;

        //si el padre ya esta hueco (0 claves, "nodo" es su unico hijo), no tiene
        //ningun hermano de ningun lado: no hay con quien pedir prestado ni fusionarse.
        //se deja "nodo" vacio ahi mismo (misma logica seguida para la raiz hueca)
        if(hermano_izq==nullptr && hermano_der==nullptr) return;

        //1) pedir prestado al hermano izquierdo si le sobra (tiene mas de 1)
        if(hermano_izq!=nullptr && hermano_izq->cantidad_ocupantes>1){
            NodoBTree4* hijo_extra=nodo->hijos[0];
            nodo->hijos[1]=hijo_extra;
            nodo->ocupantes[0]=padre->ocupantes[idx-1];
            nodo->hijos[0]=hermano_izq->hijos[hermano_izq->cantidad_ocupantes];
            if(nodo->hijos[0]!=nullptr) nodo->hijos[0]->puntero_padre=nodo;
            nodo->cantidad_ocupantes=1;

            padre->ocupantes[idx-1]=hermano_izq->ocupantes[hermano_izq->cantidad_ocupantes-1];

            hermano_izq->ocupantes[hermano_izq->cantidad_ocupantes-1]=nullptr;
            hermano_izq->hijos[hermano_izq->cantidad_ocupantes]=nullptr;
            hermano_izq->cantidad_ocupantes--;
            return;
        }

        //2) pedir prestado al hermano derecho si le sobra
        if(hermano_der!=nullptr && hermano_der->cantidad_ocupantes>1){
            nodo->ocupantes[0]=padre->ocupantes[idx];
            nodo->hijos[1]=hermano_der->hijos[0];
            if(nodo->hijos[1]!=nullptr) nodo->hijos[1]->puntero_padre=nodo;
            nodo->cantidad_ocupantes=1;

            padre->ocupantes[idx]=hermano_der->ocupantes[0];

            for(int k=0;k<hermano_der->cantidad_ocupantes-1;k++) hermano_der->ocupantes[k]=hermano_der->ocupantes[k+1];
            for(int k=0;k<hermano_der->cantidad_ocupantes;k++) hermano_der->hijos[k]=hermano_der->hijos[k+1];
            hermano_der->ocupantes[hermano_der->cantidad_ocupantes-1]=nullptr;
            hermano_der->cantidad_ocupantes--;
            return;
        }

        //3) nadie tiene de sobra: fusionar con un hermano. "nodo" siempre sobrevive
        //   y absorbe al hermano; el que se borra es el hermano, nunca "nodo" ni "padre"
        //   (ambos pueden ser nodos que combate_automatico todavia tiene en su pila
        //   de llamadas; borrarlos dejaria un puntero colgante ahi arriba)
        int claves_padre=padre->cantidad_ocupantes;

        if(hermano_izq!=nullptr){
            NodoBTree4* hijo_extra=nodo->hijos[0];
            int n=hermano_izq->cantidad_ocupantes;

            for(int k=0;k<n;k++){
                nodo->ocupantes[k]=hermano_izq->ocupantes[k];
                nodo->hijos[k]=hermano_izq->hijos[k];
                if(nodo->hijos[k]!=nullptr) nodo->hijos[k]->puntero_padre=nodo;
            }
            nodo->ocupantes[n]=padre->ocupantes[idx-1];
            nodo->hijos[n]=hermano_izq->hijos[n];
            if(nodo->hijos[n]!=nullptr) nodo->hijos[n]->puntero_padre=nodo;
            nodo->hijos[n+1]=hijo_extra;
            if(nodo->hijos[n+1]!=nullptr) nodo->hijos[n+1]->puntero_padre=nodo;
            nodo->cantidad_ocupantes=n+1;

            delete hermano_izq;

            for(int k=idx-1;k<claves_padre-1;k++) padre->ocupantes[k]=padre->ocupantes[k+1];
            for(int k=idx-1;k<claves_padre;k++) padre->hijos[k]=padre->hijos[k+1];
        }
        else{
            int n=hermano_der->cantidad_ocupantes;

            nodo->ocupantes[0]=padre->ocupantes[idx];
            nodo->hijos[1]=hermano_der->hijos[0];
            if(nodo->hijos[1]!=nullptr) nodo->hijos[1]->puntero_padre=nodo;
            for(int k=0;k<n;k++){
                nodo->ocupantes[k+1]=hermano_der->ocupantes[k];
                nodo->hijos[k+2]=hermano_der->hijos[k+1];
                if(nodo->hijos[k+2]!=nullptr) nodo->hijos[k+2]->puntero_padre=nodo;
            }
            nodo->cantidad_ocupantes=n+1;

            delete hermano_der;

            for(int k=idx;k<claves_padre-1;k++) padre->ocupantes[k]=padre->ocupantes[k+1];
            for(int k=idx+1;k<claves_padre;k++) padre->hijos[k]=padre->hijos[k+1];
        }

        padre->cantidad_ocupantes--;
        padre->ocupantes[padre->cantidad_ocupantes]=nullptr;
        padre->hijos[padre->cantidad_ocupantes+1]=nullptr;

        //si el padre tambien quedo vacio, seguir arreglando un nivel mas arriba.
        //si el padre es la raiz, el while de arriba corta solo (la raiz no tiene padre):
        //se deja con 0 claves y 1 solo hijo en vez de borrarla, por la misma razon
        //de arriba (la raiz tambien puede estar en la pila de combate_automatico)
        nodo=padre;
    }
}

void quitar_ocupante_de_hoja(NodoBTree4* hoja, int pos){//saca un ocupante de una hoja y corre los demas
    for(int k=pos;k<hoja->cantidad_ocupantes-1;k++){
        hoja->ocupantes[k]=hoja->ocupantes[k+1];
    }
    hoja->cantidad_ocupantes--;
    hoja->ocupantes[hoja->cantidad_ocupantes]=nullptr;

    if(hoja->cantidad_ocupantes==0 && hoja->puntero_padre!=nullptr){
        //underflow: pedir prestado a un hermano o fusionarse con uno
        arreglar_underflow(hoja);
    }
    //si "hoja" no tiene padre (es toda la raiz) se deja vacia ahi mismo, sin
    //borrarla: combate_automatico puede tener ese mismo puntero mas arriba
    //en la pila de llamadas, y borrarlo lo dejaria colgando.
}

bool quitar_operativo_del_arbol(int id){
    NodoBTree4* nodo=raiz_arbol;

    while(nodo!=nullptr){
        //buscar el id en este nodo
        int pos=-1;
        for(int i=0;i<nodo->cantidad_ocupantes;i++){
            if(nodo->ocupantes[i]->ID_Clave==id){
                pos=i;
                break;
            }
        }

        if(pos!=-1){
            if(nodo->hijos[0]==nullptr){
                //es una hoja: se saca directo
                quitar_ocupante_de_hoja(nodo, pos);
                return true;
            }

            //no es una hoja: si sacamos la clave asi nomas, el nodo se queda
            //con menos claves pero con los mismos hijos, y eso rompe el arbol.
            //en vez de eso la reemplazamos por su "sucesor": la clave mas chica
            //de todas las que son mayores que la que estamos borrando. esa clave
            //siempre vive en una hoja, asi que sacarla de ahi es el caso facil.
            NodoBTree4* hoja=buscar_hoja_mas_chica(nodo->hijos[pos+1]);
            nodo->ocupantes[pos]=hoja->ocupantes[0];
            quitar_ocupante_de_hoja(hoja, 0);
            return true;
        }

        //no estaba aqui: bajar por el hijo que corresponda
        int indice_hijo=0;
        while(indice_hijo<nodo->cantidad_ocupantes && id > nodo->ocupantes[indice_hijo]->ID_Clave){
            indice_hijo++;
        }
        nodo=nodo->hijos[indice_hijo];
    }

    return false;
}

void destruir_operativo_completo(Operativo* victima){//vacia inventario, saca de la lista y del arbol, libera memoria
    while(victima->puntero_cabeza_defensas!=nullptr) eliminar_escudo_superior(victima);
    while(victima->puntero_principio!=nullptr) eliminar_primera_arma(victima);

    //quitar de la lista enlazada
    Operativo* anterior=nullptr;
    Operativo* actual_lista=Cabeza_lista_operativos;
    while(actual_lista!=nullptr && actual_lista->ID_Clave!=victima->ID_Clave){
        anterior=actual_lista;
        actual_lista=actual_lista->siguiente_operativo;
    }
    if(actual_lista!=nullptr){
        if(anterior==nullptr) Cabeza_lista_operativos=actual_lista->siguiente_operativo;
        else anterior->siguiente_operativo=actual_lista->siguiente_operativo;
    }

    quitar_operativo_del_arbol(victima->ID_Clave);
    delete victima;
}

void aplicar_danno_a_operativo(NodoBTree4* nodo, int indice, int danno){//Danno=Ataque-Fortaleza-Defensa; el escudo aguanta segun su Durabilidad
    Operativo* victima=nodo->ocupantes[indice];

    int danno_neto=danno-victima->fortaleza;//Fortaleza (heroes/personajes) resta danno antes del escudo
    if(danno_neto<1) danno_neto=1;//minimo 1 de danno: ningun operativo es invulnerable

    if(victima->puntero_cabeza_defensas!=nullptr){
        defensas* escudo=victima->puntero_cabeza_defensas;
        int resistencia=escudo->resistencia;
        int restante=danno_neto-resistencia;
        if(restante<1) restante=1;//el escudo tampoco puede dejar el golpe en 0

        escudo->durabilidad--;
        if(escudo->costo_uso>0) victima->HP_Base-=escudo->costo_uso;//costo de activacion, se paga siempre que absorbe

        cout<<" -> escudo (resistencia "<<resistencia<<")";
        if(escudo->durabilidad<=0){
            eliminar_escudo_superior(victima);
            cout<<" se rompe";
        }
        else{
            cout<<" resiste ("<<escudo->durabilidad<<" golpes restantes)";
        }

        victima->HP_Base-=restante;
        cout<<", "<<restante<<" pasan al HP (HP restante: "<<victima->HP_Base<<")"<<endl;
    }
    else{
        victima->HP_Base-=danno_neto;
        cout<<" -> impacta HP (HP restante: "<<victima->HP_Base<<")"<<endl;
    }
    if(victima->HP_Base<=0){
        cout<<"  ID="<<victima->ID_Clave<<" eliminado"<<endl;
        destruir_operativo_completo(victima);
    }
}

void aplicar_danno_a_nodo(NodoBTree4* nodo, int danno){//Racimo: mismo calculo (Fortaleza + Durabilidad/Costo_uso del escudo) para todos los ocupantes del nodo
    if(nodo==nullptr) return;
    int i=0;
    while(i<nodo->cantidad_ocupantes){
        Operativo* victima=nodo->ocupantes[i];

        int danno_neto=danno-victima->fortaleza;
        if(danno_neto<1) danno_neto=1;//minimo 1 de danno: ningun operativo es invulnerable

        if(victima->puntero_cabeza_defensas!=nullptr){
            defensas* escudo=victima->puntero_cabeza_defensas;
            int resistencia=escudo->resistencia;
            int restante=danno_neto-resistencia;
            if(restante<1) restante=1;//el escudo tampoco puede dejar el golpe en 0
            escudo->durabilidad--;
            if(escudo->costo_uso>0) victima->HP_Base-=escudo->costo_uso;
            if(escudo->durabilidad<=0) eliminar_escudo_superior(victima);
            victima->HP_Base-=restante;
        }
        else{
            victima->HP_Base-=danno_neto;
        }

        if(victima->HP_Base<=0){
            cout<<"  ID="<<victima->ID_Clave<<" eliminado por Racimo"<<endl;
            destruir_operativo_completo(victima);
        }
        else i++;
    }
}

void resolver_combate_en_nodo(NodoBTree4* nodo){//combate entre bandos presentes en un mismo nodo
    bool hay_bando1=false, hay_bando2=false;
    for(int i=0;i<nodo->cantidad_ocupantes;i++){
        if(nodo->ocupantes[i]->Bando==1) hay_bando1=true;
        if(nodo->ocupantes[i]->Bando==2) hay_bando2=true;
    }
    if(!(hay_bando1 && hay_bando2)) return;//no hay enemigos en este nodo

    while(true){
        //elegir quien ataca esta ronda: el operativo con mayor Rapidez que tenga arma y algun enemigo en el nodo
        int indice_atacante=-1;
        for(int k=0;k<nodo->cantidad_ocupantes;k++){
            Operativo* candidato=nodo->ocupantes[k];
            if(candidato->puntero_principio==nullptr) continue;//sin armas, no ataca

            bool tiene_enemigo=false;
            for(int j=0;j<nodo->cantidad_ocupantes;j++){
                if(nodo->ocupantes[j]->Bando!=candidato->Bando){ tiene_enemigo=true; break; }
            }
            if(!tiene_enemigo) continue;

            if(indice_atacante==-1 || candidato->rapidez>nodo->ocupantes[indice_atacante]->rapidez) indice_atacante=k;
        }
        if(indice_atacante==-1) break;//nadie puede atacar ya en este nodo

        Operativo* atacante=nodo->ocupantes[indice_atacante];

        //buscar enemigo con mayor ID en el mismo nodo
        int indice_enemigo=-1;
        for(int j=0;j<nodo->cantidad_ocupantes;j++){
            if(nodo->ocupantes[j]->Bando!=atacante->Bando){
                if(indice_enemigo==-1 || nodo->ocupantes[j]->ID_Clave>nodo->ocupantes[indice_enemigo]->ID_Clave){
                    indice_enemigo=j;
                }
            }
        }

        int tipo=atacante->puntero_principio->tipo_arma;//0=generico, 1-5=Blast
        int danno_propio_arma=atacante->puntero_principio->danno_arma;//>0 si el arma viene del catalogo
        string categoria_arma=atacante->puntero_principio->categoria;//"" si no es del catalogo
        int danno_generico=(danno_propio_arma>0)? danno_propio_arma : atacante->danno;

        //Municion: las armas del catalogo con Municion>0 disparan varias veces antes de desencolarse
        if(atacante->puntero_principio->municion>0){
            atacante->puntero_principio->municion--;
            if(atacante->puntero_principio->municion<=0) eliminar_primera_arma(atacante);
        }
        else{
            eliminar_primera_arma(atacante);//arma de un solo uso: se consume en este disparo
        }

        Operativo* enemigo=nodo->ocupantes[indice_enemigo];
        int id_atacante=atacante->ID_Clave, id_enemigo=enemigo->ID_Clave;
        string bando_atacante=(atacante->Bando==1?"NEON":"OMEGA");
        string bando_enemigo=(enemigo->Bando==1?"NEON":"OMEGA");

        switch(tipo){
            case 1://Laser: 25 de danno
                cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") dispara Laser a ID="<<id_enemigo<<"("<<bando_enemigo<<")";
                aplicar_danno_a_operativo(nodo, indice_enemigo, 25);
                break;
            case 2://EMP: 50 de danno
                cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") dispara EMP a ID="<<id_enemigo<<"("<<bando_enemigo<<")";
                aplicar_danno_a_operativo(nodo, indice_enemigo, 50);
                break;
            case 3://Troyano: cambia el bando del enemigo, sin danno
                enemigo->Bando=(enemigo->Bando==1)?2:1;
                cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") usa Troyano en ID="<<id_enemigo<<"("<<bando_enemigo<<") -> cambia de bando"<<endl;
                break;
            case 4://Disrupcion: saca al enemigo del nodo y lo reinserta desde la raiz
                cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") usa Disrupcion en ID="<<id_enemigo<<"("<<bando_enemigo<<") -> lo reinserta desde la raiz"<<endl;
                quitar_operativo_del_arbol(id_enemigo);
                insertar_en_arbol(enemigo);
                break;
            case 5://Racimo: 20 de danno al nodo actual y a sus hijos directos
                cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") lanza Racimo sobre el nodo"<<endl;
                aplicar_danno_a_nodo(nodo, 20);
                for(int k=0;k<4;k++) aplicar_danno_a_nodo(nodo->hijos[k], 20);
                break;
            default://arma generica (catalogo o creada fuera de la simulacion): efecto segun su Categoria
                if(categoria_arma=="Área"){//danno dividido entre todos los enemigos del nodo
                    int ids_enemigos[3]; int cantidad_enemigos=0;
                    for(int j=0;j<nodo->cantidad_ocupantes;j++){
                        if(nodo->ocupantes[j]->Bando!=atacante->Bando){ ids_enemigos[cantidad_enemigos]=nodo->ocupantes[j]->ID_Clave; cantidad_enemigos++; }
                    }
                    int danno_por_enemigo=danno_generico/cantidad_enemigos;
                    if(danno_por_enemigo<1) danno_por_enemigo=1;
                    cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") lanza ataque de Area sobre "<<cantidad_enemigos<<" enemigo(s), "<<danno_por_enemigo<<" danno c/u"<<endl;
                    for(int k=0;k<cantidad_enemigos;k++){
                        //re-buscar el indice del enemigo: el nodo pudo reordenarse tras una muerte anterior en este mismo ataque
                        int idx_actual=-1;
                        for(int j=0;j<nodo->cantidad_ocupantes;j++){
                            if(nodo->ocupantes[j]->ID_Clave==ids_enemigos[k]){ idx_actual=j; break; }
                        }
                        if(idx_actual!=-1){
                            cout<<"  vs ID="<<ids_enemigos[k];
                            aplicar_danno_a_operativo(nodo, idx_actual, danno_por_enemigo);
                        }
                    }
                }
                else if(categoria_arma=="Precisión"){//ignora el primer escudo: danno directo al HP
                    int danno_neto=danno_generico-enemigo->fortaleza;
                    if(danno_neto<1) danno_neto=1;//minimo 1 de danno: ningun operativo es invulnerable
                    enemigo->HP_Base-=danno_neto;
                    cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") dispara con Precision a ID="<<id_enemigo<<"("<<bando_enemigo<<"), ignora el escudo -> HP restante: "<<enemigo->HP_Base<<endl;
                    if(enemigo->HP_Base<=0){
                        cout<<"  ID="<<id_enemigo<<" eliminado"<<endl;
                        destruir_operativo_completo(enemigo);
                    }
                }
                else if(categoria_arma=="Hackeo"){//10% de probabilidad de cambiar el bando del enemigo
                    cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") intenta Hackeo en ID="<<id_enemigo<<"("<<bando_enemigo<<")";
                    if(rand()%100<10){
                        enemigo->Bando=(enemigo->Bando==1)?2:1;
                        cout<<" -> exito, cambia de bando"<<endl;
                    }
                    else{
                        cout<<" -> fallo, sin efecto"<<endl;
                    }
                }
                else if(categoria_arma=="Cuerpo_A_Cuerpo"){//danno doble (los combates de este nodo ya son cuerpo a cuerpo)
                    cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") ataca Cuerpo a Cuerpo a ID="<<id_enemigo<<"("<<bando_enemigo<<") con danno "<<danno_generico*2;
                    aplicar_danno_a_operativo(nodo, indice_enemigo, danno_generico*2);
                }
                else{
                    cout<<"Combate: ID="<<id_atacante<<"("<<bando_atacante<<") ataca a ID="<<id_enemigo<<"("<<bando_enemigo<<") con danno "<<danno_generico;
                    aplicar_danno_a_operativo(nodo, indice_enemigo, danno_generico);
                }
                break;
        }
    }
}

void combate_automatico(NodoBTree4* nodo){//recorre el arbol resolviendo combates nodo por nodo
    if(nodo==nullptr) return;
    resolver_combate_en_nodo(nodo);
    for(int i=0;i<4;i++) combate_automatico(nodo->hijos[i]);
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

quitar_operativo_del_arbol(id);
delete actual;

Operativo *aliado = Cabeza_lista_operativos;
int aliados_afectados = 0; 

while(aliado!= nullptr){
 if(aliado->Bando == bando_aliado){
aliado->HP_Base = (int)(aliado->HP_Base * 1.2);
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
        cout<<"- "<<aux_defensas->Escudo<<" (Resistencia="<<aux_defensas->resistencia<<" Durabilidad="<<aux_defensas->durabilidad<<" Costo_uso="<<aux_defensas->costo_uso<<")"<<endl;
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
    cout<<"- "<<aux_defensas->Escudo<<" (Resistencia="<<aux_defensas->resistencia<<" Durabilidad="<<aux_defensas->durabilidad<<" Costo_uso="<<aux_defensas->costo_uso<<")"<<endl;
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
        cout<<principio_cola->arma;
        if(principio_cola->categoria!="") cout<<" (Categoria="<<principio_cola->categoria<<")";
        if(principio_cola->municion>0) cout<<" [Municion="<<principio_cola->municion<<"]";
        cout<<endl;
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
        cout<<principio_cola->arma;
        if(principio_cola->categoria!="") cout<<" (Categoria="<<principio_cola->categoria<<")";
        if(principio_cola->municion>0) cout<<" [Municion="<<principio_cola->municion<<"]";
        cout<<endl;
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
    cout<<"ID="<<aux_cabeza->ID_Clave<<endl; cout<<"CLASE="<<aux_cabeza->clase<<endl; cout<<"BANDO="<<aux_cabeza->Bando<<endl; cout<<"HP BASE="<<aux_cabeza->HP_Base<<endl; cout<<"DANNO="<<aux_cabeza->danno<<endl; cout<<"FORTALEZA="<<aux_cabeza->fortaleza<<endl; cout<<"RAPIDEZ="<<aux_cabeza->rapidez<<endl;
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
        cout<<"ID="<<aux_cabeza->ID_Clave<<endl;  cout<<"CLASE="<<aux_cabeza->clase<<endl; cout<<"BANDO="<<aux_cabeza->Bando<<endl; cout<<"HP BASE="<<aux_cabeza->HP_Base<<endl; cout<<"DANNO="<<aux_cabeza->danno<<endl; cout<<"FORTALEZA="<<aux_cabeza->fortaleza<<endl; cout<<"RAPIDEZ="<<aux_cabeza->rapidez<<endl;
        mostrar_defensas(aux_cabeza);
        mostrar_armas(aux_cabeza);
        aux_cabeza=aux_cabeza->siguiente_operativo;
    } 

} 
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

    //Eliminar el operativo (lista y arbol)
    quitar_operativo_del_arbol(id);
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
    nuevo_escudo->resistencia = resistencia_por_tipo(aux->tipo_escudo);
    //Agregar escudo
    nuevo_escudo->siguiente_defensa=aux->puntero_cabeza_defensas;
    aux->puntero_cabeza_defensas=nuevo_escudo;
    //Actualizar cantidad de Escudos
    aux->numero_de_escudos++;
    cout<<"Escudo agregado"<<endl;
}

void agregar_escudo_desde_catalogo(){//escudo tomado de escudos (1).txt: usa su nombre y su Absorcion real
    if(cantidad_datos_escudos==0){ cout<<"No hay escudos cargados del catalogo"<<endl; return; }

    int id;
    cout<<"ID del operativo: ";
    if(!leer_entero(id)){ cout<<"ID invalido"<<endl; return; }

    Operativo* aux=Cabeza_lista_operativos;
    while(aux!=nullptr && aux->ID_Clave!=id) aux=aux->siguiente_operativo;
    if(aux==nullptr){ cout<<"id no encontrado"<<endl; return; }
    if(aux->clase=="Espectro"){ cout<<"Error los espectros no pueden equipar escudos"<<endl; return; }

    mostrar_datos_equipo(datos_escudos, cantidad_datos_escudos);

    int id_catalogo;
    bool encontrado=false;
    int indice=-1;
    do{
        cout<<"ID del escudo del catalogo: ";
        if(!leer_entero(id_catalogo)){
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return; }
            cout<<"Dato invalido"<<endl;
            continue;
        }
        for(int i=0;i<cantidad_datos_escudos;i++){
            if(datos_escudos[i].id==id_catalogo){ indice=i; encontrado=true; break; }
        }
        if(!encontrado) cout<<"Ese ID no esta en el catalogo"<<endl;
    }while(!encontrado);

    defensas* nuevo_escudo=new defensas();
    nuevo_escudo->Escudo=datos_escudos[indice].nombre;
    nuevo_escudo->resistencia=datos_escudos[indice].valor1;//valor1 del catalogo = Absorcion
    nuevo_escudo->durabilidad=(datos_escudos[indice].valor2>0)? datos_escudos[indice].valor2 : 1;//valor2 = Durabilidad ("-" = 1 golpe)
    nuevo_escudo->costo_uso=(datos_escudos[indice].valor3>0)? datos_escudos[indice].valor3 : 0;//valor3 = Costo_uso ("-" = sin costo)
    nuevo_escudo->siguiente_defensa=aux->puntero_cabeza_defensas;
    aux->puntero_cabeza_defensas=nuevo_escudo;
    aux->numero_de_escudos++;

    cout<<"Escudo del catalogo \""<<nuevo_escudo->Escudo<<"\" (Resistencia "<<nuevo_escudo->resistencia<<", Durabilidad "<<nuevo_escudo->durabilidad<<", Costo_uso "<<nuevo_escudo->costo_uso<<") agregado al operativo "<<id<<endl;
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

void agregar_arma_blast_especifico(int id, int tipo){//crea un arma Blast de un tipo exacto (1-5) y la encola
    Operativo*aux=Cabeza_lista_operativos;
    while(aux!=nullptr && aux->ID_Clave!=id) aux=aux->siguiente_operativo;
    if(aux==nullptr) return;

    armas* nueva_arma=new armas();
    nueva_arma->tipo_arma=tipo;
    nueva_arma->id_arma=tipo;
    nueva_arma->arma=arsenal_blast[tipo-1];
    nueva_arma->siguiente_arma=nullptr;

    if(aux->puntero_principio==nullptr){
        aux->puntero_principio=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    else{
        aux->puntero_final->siguiente_arma=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    cout<<"Blast equipado: "<<nueva_arma->arma<<endl;
}

void agregar_arma_blast_a_operativo(int id){//crea un arma Blast aleatoria para tropa comun (sin Troyano ni Disrupcion, exclusivos de heroes)
    int tipos_genericos[3]={1,2,5};//Laser, EMP, Racimo
    agregar_arma_blast_especifico(id, tipos_genericos[rand()%3]);
}

void invocar_heroe(int numero){//crea uno de los 4 heroes unicos con su equipo fijo
    int id;
    switch(numero){
        case 1: id=10; break;
        case 2: id=20; break;
        case 3: id=990; break;
        case 4: id=880; break;
        default: cout<<"Heroe invalido"<<endl; return;
    }

    //evitar invocar dos veces al mismo heroe
    Operativo* verifica=Cabeza_lista_operativos;
    while(verifica!=nullptr){
        if(verifica->ID_Clave==id){ cout<<"Ese heroe ya fue invocado"<<endl; return; }
        verifica=verifica->siguiente_operativo;
    }

    Operativo* nuevo=new Operativo();
    nuevo->ID_Clave=id;

    if(numero==1){//Borin: Tanque, Bando 1, 3 escudos Fisicos, 2 Racimo
        nuevo->clase="Juggernaut"; nuevo->Bando=1; nuevo->HP_Base=150; nuevo->danno=15;
        nuevo->tipo_escudo="Fisicos"; nuevo->numero_de_escudos=3;
        insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
        insertar_en_arbol(nuevo);
        crear_pila_escudos(nuevo);
        agregar_arma_blast_especifico(id,5);
        agregar_arma_blast_especifico(id,5);
    }
    else if(numero==2){//Carter: Hacker, Bando 1, sin escudos, 3 Troyano
        nuevo->clase="Espectro"; nuevo->Bando=1; nuevo->HP_Base=60; nuevo->danno=10;
        nuevo->tipo_escudo="Ninguno"; nuevo->numero_de_escudos=0;
        insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
        insertar_en_arbol(nuevo);
        agregar_arma_blast_especifico(id,3);
        agregar_arma_blast_especifico(id,3);
        agregar_arma_blast_especifico(id,3);
    }
    else if(numero==3){//Gnashrak: Asesino, Bando 2, 1 escudo Anti-Plasma, 2 EMP + 1 Disrupcion
        nuevo->clase="Ejecutor"; nuevo->Bando=2; nuevo->HP_Base=100; nuevo->danno=30;
        nuevo->tipo_escudo="Anti-Plasma"; nuevo->numero_de_escudos=1;
        insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
        insertar_en_arbol(nuevo);
        crear_pila_escudos(nuevo);
        agregar_arma_blast_especifico(id,2);
        agregar_arma_blast_especifico(id,2);
        agregar_arma_blast_especifico(id,4);
    }
    else{//El Alfa: Tanque, Bando 2, 1 Escudo Espejo, 3 Racimo
        nuevo->clase="Juggernaut"; nuevo->Bando=2; nuevo->HP_Base=150; nuevo->danno=15;
        nuevo->tipo_escudo="Espejo"; nuevo->numero_de_escudos=1;
        insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
        insertar_en_arbol(nuevo);
        crear_pila_escudos(nuevo);
        agregar_arma_blast_especifico(id,5);
        agregar_arma_blast_especifico(id,5);
        agregar_arma_blast_especifico(id,5);
    }

    //stats reales de heroes (1).txt cuando esta disponible: Salud=HP, Fortaleza=defensa, Rapidez=orden de ataque
    if(numero-1<cantidad_datos_heroes){
        DatoUnidad* datos=&datos_heroes[numero-1];
        nuevo->HP_Base=datos->salud;
        nuevo->fortaleza=(datos->fortaleza!=-1)? datos->fortaleza : 0;
        nuevo->rapidez=(datos->rapidez!=-1)? datos->rapidez : nuevo->rapidez;
        cout<<"Heroe invocado: ID="<<id<<" ("<<nuevo->clase<<") - "<<datos->nombre<<" [HP="<<nuevo->HP_Base<<" Fortaleza="<<nuevo->fortaleza<<" Rapidez="<<nuevo->rapidez<<"]"<<endl;
    }
    else{
        cout<<"Heroe invocado: ID="<<id<<" ("<<nuevo->clase<<")"<<endl;
    }
}

void crear_arma_personalizada(){//arma manual: nombre, tipo (1-5) e id del operativo que la recibe
    int id;
    cout<<"ID del operativo: ";
    if(!leer_entero(id)){ cout<<"ID invalido"<<endl; return; }

    Operativo* aux=Cabeza_lista_operativos;
    while(aux!=nullptr && aux->ID_Clave!=id) aux=aux->siguiente_operativo;
    if(aux==nullptr){ cout<<"id no encontrado"<<endl; return; }

    string nombre;
    cout<<"Nombre del arma (sin espacios): ";
    cin>>nombre;

    int tipo;
    bool tipo_valido=false;
    do{
        cout<<"Tipo (1=Laser 2=EMP 3=Troyano 4=Disrupcion 5=Racimo): ";
        if(leer_entero(tipo) && tipo>=1 && tipo<=5) tipo_valido=true;
        else{
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return; }
            cout<<"Dato invalido, ingrese un numero entre 1 y 5"<<endl;
        }
    }while(!tipo_valido);

    armas* nueva_arma=new armas();
    nueva_arma->arma=nombre;
    nueva_arma->tipo_arma=tipo;
    nueva_arma->id_arma=tipo;
    nueva_arma->siguiente_arma=nullptr;

    if(aux->puntero_principio==nullptr){
        aux->puntero_principio=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    else{
        aux->puntero_final->siguiente_arma=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    cout<<"Arma \""<<nombre<<"\" agregada al operativo "<<id<<endl;
}

void crear_arma_desde_catalogo(){//arma tomada de armas (1).txt: usa su nombre y su Danno real
    if(cantidad_datos_armas==0){ cout<<"No hay armas cargadas del catalogo"<<endl; return; }

    int id;
    cout<<"ID del operativo: ";
    if(!leer_entero(id)){ cout<<"ID invalido"<<endl; return; }

    Operativo* aux=Cabeza_lista_operativos;
    while(aux!=nullptr && aux->ID_Clave!=id) aux=aux->siguiente_operativo;
    if(aux==nullptr){ cout<<"id no encontrado"<<endl; return; }

    mostrar_datos_equipo(datos_armas, cantidad_datos_armas);

    int id_catalogo;
    bool encontrado=false;
    int indice=-1;
    do{
        cout<<"ID del arma del catalogo: ";
        if(!leer_entero(id_catalogo)){
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return; }
            cout<<"Dato invalido"<<endl;
            continue;
        }
        for(int i=0;i<cantidad_datos_armas;i++){
            if(datos_armas[i].id==id_catalogo){ indice=i; encontrado=true; break; }
        }
        if(!encontrado) cout<<"Ese ID no esta en el catalogo"<<endl;
    }while(!encontrado);

    armas* nueva_arma=new armas();
    nueva_arma->arma=datos_armas[indice].nombre;
    nueva_arma->tipo_arma=0;//generico: usa danno_arma en vez del danno de la clase
    nueva_arma->id_arma=0;
    nueva_arma->danno_arma=datos_armas[indice].valor1;//valor1 del catalogo = Danno
    nueva_arma->categoria=datos_armas[indice].categoria;
    nueva_arma->municion=(datos_armas[indice].valor2>0)? datos_armas[indice].valor2 : -1;//valor2 = Municion ("-" = un solo uso)
    nueva_arma->siguiente_arma=nullptr;

    if(aux->puntero_principio==nullptr){
        aux->puntero_principio=nueva_arma;
        aux->puntero_final=nueva_arma;
    }
    else{
        aux->puntero_final->siguiente_arma=nueva_arma;
        aux->puntero_final=nueva_arma;
    }

    int peso=datos_armas[indice].valor3;//valor3 = Peso: reduce la Rapidez del operativo en ese porcentaje
    if(peso>0){
        aux->rapidez -= (aux->rapidez*peso)/100;
        if(aux->rapidez<1) aux->rapidez=1;
    }

    cout<<"Arma del catalogo \""<<nueva_arma->arma<<"\" (Danno "<<nueva_arma->danno_arma<<", Categoria "<<nueva_arma->categoria;
    if(nueva_arma->municion>0) cout<<", Municion "<<nueva_arma->municion;
    cout<<") agregada al operativo "<<id<<". Rapidez actual: "<<aux->rapidez<<endl;
}

bool crear_operativo_personalizado(){//operativo manual: el usuario define todos sus datos; devuelve true si se creo
    int id;
    cout<<"ID del operativo: ";
    if(!leer_entero(id)){ cout<<"ID invalido"<<endl; return false; }

    Operativo* verifica=Cabeza_lista_operativos;
    while(verifica!=nullptr){
        if(verifica->ID_Clave==id){ cout<<"Ya existe un operativo con ese ID"<<endl; return false; }
        verifica=verifica->siguiente_operativo;
    }

    int bando;
    bool bando_valido=false;
    do{
        cout<<"Bando (1=NEON 2=OMEGA): ";
        if(leer_entero(bando) && (bando==1 || bando==2)) bando_valido=true;
        else{
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return false; }
            cout<<"Dato invalido, ingrese 1 o 2"<<endl;
        }
    }while(!bando_valido);

    int hp;
    cout<<"HP: ";
    if(!leer_entero(hp)){ cout<<"HP invalido"<<endl; return false; }

    int danno;
    cout<<"Danno: ";
    if(!leer_entero(danno)){ cout<<"Danno invalido"<<endl; return false; }

    int clase_opcion;
    bool clase_valida=false;
    do{
        cout<<"Clase (1=Hacker 2=Asesino 3=Tanque): ";
        if(leer_entero(clase_opcion) && clase_opcion>=1 && clase_opcion<=3) clase_valida=true;
        else{
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return false; }
            cout<<"Dato invalido, ingrese 1, 2 o 3"<<endl;
        }
    }while(!clase_valida);

    string clase_texto;
    if(clase_opcion==1) clase_texto="Espectro";
    else if(clase_opcion==2) clase_texto="Ejecutor";
    else clase_texto="Juggernaut";

    int escudos;
    bool escudos_validos=false;
    do{
        cout<<"Cantidad de escudos (0 a 5): ";
        if(leer_entero(escudos) && escudos>=0 && escudos<=5) escudos_validos=true;
        else{
            if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return false; }
            cout<<"Dato invalido, ingrese un numero entre 0 y 5"<<endl;
        }
    }while(!escudos_validos);

    string tipo_escudo_texto="Ninguno";
    if(escudos>0){
        int tipo_opcion;
        bool tipo_valido=false;
        do{
            cout<<"Tipo de escudo (1=Fisico 2=Anti-Plasma 3=Espejo): ";
            if(leer_entero(tipo_opcion) && tipo_opcion>=1 && tipo_opcion<=3) tipo_valido=true;
            else{
                if(entrada_agotada()){ cout<<"Entrada agotada. Cancelando."<<endl; return false; }
                cout<<"Dato invalido, ingrese 1, 2 o 3"<<endl;
            }
        }while(!tipo_valido);

        if(tipo_opcion==1) tipo_escudo_texto="Fisico";
        else if(tipo_opcion==2) tipo_escudo_texto="Anti-Plasma";
        else tipo_escudo_texto="Espejo";
    }

    Operativo* nuevo=new Operativo();
    nuevo->ID_Clave=id;
    nuevo->Bando=bando;
    nuevo->HP_Base=hp;
    nuevo->danno=danno;
    nuevo->clase=clase_texto;
    nuevo->tipo_escudo=tipo_escudo_texto;
    nuevo->numero_de_escudos=escudos;

    insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
    insertar_en_arbol(nuevo);
    crear_pila_escudos(nuevo);

    cout<<"Operativo personalizado "<<id<<" creado con exito"<<endl;
    return true;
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

        //el arbol solo apuntaba a los mismos Operativo, ya liberados arriba;
        //ahora se liberan los nodos del arbol y se deja la raiz vacia
        liberar_arbol(raiz_arbol);
        raiz_arbol=nullptr;

        cout<<"Limpieza completada. "<<cantidad<<" operativos eliminados"<<endl;
}//termina el trabajo de Julio Sequera

//Simulacion automatica de turnos (Entrega 2)
void crear_operativo_simulado(int id, int bando){//crea un operativo sin teclado, para la simulacion
    Operativo* nuevo=new Operativo();
    nuevo->ID_Clave=id;
    nuevo->Bando=bando;

    //personajes (1).txt: los de tipo "aliado" (traen Fortaleza) representan a NEON, los "enemigo" (traen Danno) a OMEGA
    //tamano dinamico: el catalogo podria traer mas o menos de 5 personajes
    int* candidatos=new int[cantidad_datos_personajes>0? cantidad_datos_personajes : 1];
    int cantidad_candidatos=0;
    for(int i=0;i<cantidad_datos_personajes;i++){
        bool es_aliado=(datos_personajes[i].fortaleza!=-1);
        if((bando==1 && es_aliado) || (bando==2 && !es_aliado)){ candidatos[cantidad_candidatos]=i; cantidad_candidatos++; }
    }

    if(cantidad_candidatos>0){
        DatoUnidad* datos=&datos_personajes[candidatos[rand()%cantidad_candidatos]];
        nuevo->HP_Base=datos->salud;
        nuevo->fortaleza=(datos->fortaleza!=-1)? datos->fortaleza : 0;
        nuevo->danno=(datos->danno!=-1)? datos->danno : 10;
        nuevo->rapidez=(datos->rapidez!=-1)? datos->rapidez : nuevo->rapidez;
        nuevo->clase=(bando==1)? "Juggernaut" : "Ejecutor";//flavor: no habilita Troyano, exclusivo de heroes
        nuevo->tipo_escudo=(bando==1)? "Fisicos" : "Ninguno";
    }
    else{//catalogo no disponible: se cae al comportamiento original por rango de ID
        if(id<500){
            nuevo->clase="Espectro"; nuevo->HP_Base=60; nuevo->danno=10; nuevo->tipo_escudo="Ninguno";
        }
        else if(id<=800){
            nuevo->clase="Ejecutor"; nuevo->HP_Base=100; nuevo->danno=30; nuevo->tipo_escudo="Anti-Plasma";
        }
        else{
            nuevo->clase="Juggernaut"; nuevo->HP_Base=150; nuevo->danno=15; nuevo->tipo_escudo="Fisicos";
        }
    }
    delete[] candidatos;

    insertar_operativos_a_lista(Cabeza_lista_operativos, nuevo);
    insertar_en_arbol(nuevo);

    //nace con 1 escudo, sin importar la clase
    nuevo->numero_de_escudos=1;
    crear_pila_escudos(nuevo);

    //nace con 2 armas tipo Blast en su cola
    agregar_arma_blast_a_operativo(id);
    agregar_arma_blast_a_operativo(id);
}

void contar_sobrevivientes_inorden(NodoBTree4* nodo, int &neon, int &omega){//recorrido inorden, cuenta por bando
    if(nodo==nullptr) return;
    for(int i=0;i<nodo->cantidad_ocupantes;i++){
        contar_sobrevivientes_inorden(nodo->hijos[i], neon, omega);
        if(nodo->ocupantes[i]->Bando==1) neon++; else omega++;
    }
    contar_sobrevivientes_inorden(nodo->hijos[nodo->cantidad_ocupantes], neon, omega);
}

void iniciar_simulacion(){//alterna turnos entre bando 1 (Neon) y bando 2 (Omega)
    int turno_bando=1;
    int total_inyectados=0;
    int turnos_raiz_un_bando=0;
    int contador_turnos=0;
    bool fin_por_limite=false;//si termino por los 60 turnos, hay que comparar sobrevivientes

    while(true){
        contador_turnos++;
        int cantidad_nuevos=rand()%3+1;
        int ids_del_turno[3];

        cout<<"\n--- Turno "<<contador_turnos<<" [Bando "<<(turno_bando==1?"NEON":"OMEGA")<<"] ---"<<endl;

        for(int i=0;i<cantidad_nuevos;i++){
            //generar un ID que no exista todavia
            int id_nuevo;
            bool repetido;
            do{
                id_nuevo=rand()%999+1;
                repetido=false;
                Operativo* verifica=Cabeza_lista_operativos;
                while(verifica!=nullptr){
                    if(verifica->ID_Clave==id_nuevo){ repetido=true; break; }
                    verifica=verifica->siguiente_operativo;
                }
            }while(repetido);

            crear_operativo_simulado(id_nuevo, turno_bando);
            ids_del_turno[i]=id_nuevo;
            total_inyectados++;
        }

        cout<<"Inyecta "<<cantidad_nuevos<<" operativo(s) con ID: ";
        for(int i=0;i<cantidad_nuevos;i++){
            cout<<ids_del_turno[i];
            if(i<cantidad_nuevos-1) cout<<", ";
        }
        cout<<" (Total inyectados: "<<total_inyectados<<")"<<endl;

        //opcion de insertar un operativo personalizado este mismo turno
        int quiere_personalizado;
        cout<<"¿Insertar un operativo personalizado este turno? (1=Si 2=No): ";
        if(!leer_entero(quiere_personalizado)){
            if(entrada_agotada()){
                cout<<"Entrada agotada. Terminando la simulacion."<<endl;
                break;
            }
            quiere_personalizado=2;//dato invalido: se asume que no
        }
        if(quiere_personalizado==1){
            if(crear_operativo_personalizado()) total_inyectados++;
        }

        combate_automatico(raiz_arbol);

        //fin: un bando ya no tiene operativos (solo aplica si ambos ya tuvieron turno)
        if(contador_turnos>=2){
            bool hay_neon=false, hay_omega=false;
            Operativo* rec=Cabeza_lista_operativos;
            while(rec!=nullptr){
                if(rec->Bando==1) hay_neon=true;
                if(rec->Bando==2) hay_omega=true;
                rec=rec->siguiente_operativo;
            }
            if(!hay_neon && !hay_omega){
                cout<<"\nFIN: ambos bandos fueron aniquilados. No hay ganador."<<endl;
                break;
            }
            if(!hay_neon || !hay_omega){
                cout<<"\nAniquilacion total por "<<(hay_neon?"NEON":"OMEGA")<<endl;
                break;
            }
        }

        //fin: la raiz tiene un solo bando 3 turnos seguidos
        //si la raiz quedo hueca (0 ocupantes) tras una fusion, no se puede leer ocupantes[0]: se resetea el contador
        if(raiz_arbol->cantidad_ocupantes==0){
            turnos_raiz_un_bando=0;
        }
        else{
            int bando_raiz=raiz_arbol->ocupantes[0]->Bando;
            bool raiz_un_bando=true;
            for(int i=0;i<raiz_arbol->cantidad_ocupantes;i++){
                if(raiz_arbol->ocupantes[i]->Bando!=bando_raiz){ raiz_un_bando=false; break; }
            }
            turnos_raiz_un_bando = raiz_un_bando? turnos_raiz_un_bando+1 : 0;
            if(turnos_raiz_un_bando>=3){
                cout<<"\n¡"<<(bando_raiz==1?"NEON":"OMEGA")<<" ha hackeado Yggdrasil desde la Raiz!"<<endl;
                break;
            }
        }

        //fin: limite de 60 operativos inyectados en total
        if(total_inyectados>=60){
            cout<<"\nFIN: limite de 60 operativos inyectados alcanzado."<<endl;
            fin_por_limite=true;
            break;
        }

        turno_bando = (turno_bando==1)?2:1;
    }

    //estado final: arbol completo y sobrevivientes por bando
    cout<<"\n=== ESTADO FINAL DEL ARBOL ==="<<endl;
    if(raiz_arbol==nullptr || (raiz_arbol->cantidad_ocupantes==0 && raiz_arbol->hijos[0]==nullptr)) cout<<"Arbol vacio"<<endl;
    else imprimir_arbol(raiz_arbol,0);

    int sobrevivientes_neon=0, sobrevivientes_omega=0;
    contar_sobrevivientes_inorden(raiz_arbol, sobrevivientes_neon, sobrevivientes_omega);
    cout<<"Sobrevivientes NEON: "<<sobrevivientes_neon<<endl;
    cout<<"Sobrevivientes OMEGA: "<<sobrevivientes_omega<<endl;

    if(fin_por_limite){
        if(sobrevivientes_neon>sobrevivientes_omega) cout<<"Gana NEON"<<endl;
        else if(sobrevivientes_omega>sobrevivientes_neon) cout<<"Gana OMEGA"<<endl;
        else{
            //empate: gana quien posea la unidad de mayor ID en la raiz
            cout<<"Empate en cantidad. Desempate por mayor ID en la raiz: ";
            if(raiz_arbol==nullptr || raiz_arbol->cantidad_ocupantes==0){
                cout<<"no hay raiz, empate total"<<endl;
            }
            else{
                Operativo* mayor=raiz_arbol->ocupantes[0];
                for(int i=1;i<raiz_arbol->cantidad_ocupantes;i++){
                    if(raiz_arbol->ocupantes[i]->ID_Clave>mayor->ID_Clave) mayor=raiz_arbol->ocupantes[i];
                }
                cout<<"Gana "<<(mayor->Bando==1?"NEON":"OMEGA")<<" (ID="<<mayor->ID_Clave<<")"<<endl;
            }
        }
    }
}
 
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
cout<<"8. Autodestruir Operativo"<<endl;
cout<<"9. Ver Arbol B-4 (jerarquico)"<<endl;
cout<<"10. Buscar en Arbol (con ruta)"<<endl;
cout<<"11. Iniciar Simulacion"<<endl;
cout<<"12. Invocar Heroe"<<endl;
cout<<"13. Ver Personajes Disponibles"<<endl;
cout<<"14. Ver Armas Disponibles"<<endl;
cout<<"15. Ver Escudos Disponibles"<<endl;
cout<<"16. Crear Arma Personalizada"<<endl;
cout<<"17. Crear Operativo Personalizado"<<endl;
cout<<"18. Crear Arma desde Catalogo"<<endl;
cout<<"19. Equipar Escudo desde Catalogo"<<endl;
cout<<"20. Limpiar Memoria y Salir"<<endl;
cout<<"\n#################################\n";
cout<<"Selecciona una opcion: ";

}


int main(){
    SetConsoleOutputCP(CP_UTF8);//consola en UTF-8, para que tildes/enies del catalogo se vean bien
    SetConsoleCP(CP_UTF8);
    srand(time(NULL));
    int opcion, id_buscado;

    //los 4 .txt deben estar en la misma carpeta desde donde se ejecuta el programa
    cargar_archivo_unidades("heroes (1).txt", datos_heroes, cantidad_datos_heroes);
    cargar_archivo_unidades("personajes (1).txt", datos_personajes, cantidad_datos_personajes);
    cargar_archivo_equipo("armas (1).txt", datos_armas, cantidad_datos_armas);
    cargar_archivo_equipo("escudos (1).txt", datos_escudos, cantidad_datos_escudos);
    system("pause");

    do{

    system("cls");
    mostrarMenu();
    if(!leer_entero(opcion)){
        if(entrada_agotada()){
            cout<<"Entrada agotada. Cerrando el programa."<<endl;
            limpiarMemoria();
            break;
        }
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
        cout<<"Ingrese el ID del operativo a destruir: "<<endl;
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        autodestruir_operativo(id_buscado);
        break;

        case 9:
        if(raiz_arbol==nullptr || (raiz_arbol->cantidad_ocupantes==0 && raiz_arbol->hijos[0]==nullptr)) cout<<"Arbol vacio"<<endl;
        else imprimir_arbol(raiz_arbol,0);
        break;

        case 10:
        cout<<"Ingrese el id a buscar: ";
        if(!leer_entero(id_buscado)){ cout<<"ID invalido"<<endl; break; }
        buscar_en_arbol_con_ruta(id_buscado);
        break;

        case 11:
        iniciar_simulacion();
        break;

        case 12: {
        cout<<"1.Borin (Tanque)  2.Carter (Hacker)  3.Gnashrak (Asesino)  4.El Alfa (Tanque)"<<endl;
        cout<<"Elige heroe: ";
        int numero_heroe;
        if(!leer_entero(numero_heroe)){ cout<<"Opcion invalida"<<endl; break; }
        invocar_heroe(numero_heroe);
        break;
        }

        case 13:
        cout<<"[HEROES]"<<endl;
        mostrar_datos_unidad(datos_heroes, cantidad_datos_heroes);
        cout<<"[PERSONAJES]"<<endl;
        mostrar_datos_unidad(datos_personajes, cantidad_datos_personajes);
        break;

        case 14:
        mostrar_datos_equipo(datos_armas, cantidad_datos_armas);
        break;

        case 15:
        mostrar_datos_equipo(datos_escudos, cantidad_datos_escudos);
        break;

        case 16:
        crear_arma_personalizada();
        break;

        case 17:
        crear_operativo_personalizado();
        break;

        case 18:
        crear_arma_desde_catalogo();
        break;

        case 19:
        agregar_escudo_desde_catalogo();
        break;

        case 20:
        limpiarMemoria();
        cout<<"Saliendo de YGGDRASIL "<<endl;
        break;

        default: cout<<"Opcion invalida\n";



    }
    if(opcion!=20){
        cout<<"\n";
        system("pause");
    }

    }while(opcion!=20);

    delete[] datos_heroes;
    delete[] datos_personajes;
    delete[] datos_armas;
    delete[] datos_escudos;

    return 0;
} 