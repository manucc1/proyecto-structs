// librerias
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ============================================================
// DECLARACION DE ESTRUCTURAS Y VARIABLES GLOBALES
// ============================================================

// arsenal de armas disponibles (indice = id_arma)
// 0:Laser_estandar  1:Perforante  2:Troyano  3:Disrupcion  4:Racimo
string arsenal_armas[5] = {"Laser_estandar", "Perforante", "Troyano", "Disrupcion", "Racimo"};

// nodo de la pila de escudos (LIFO - PilaDefensa)
struct defensas {
    string Escudo;
    defensas* siguiente_defensa = nullptr;
};

// nodo de la cola de armas (FIFO - ColaArsenal)
struct armas {
    string arma;
    int id_arma;
    armas* siguiente_arma = nullptr;
};

// estructura principal del operativo
struct Operativo {
    int ID_Clave;
    int Bando;          // 1 = Neon, 2 = OMEGA
    int HP_Base;
    int numero_de_escudos;
    int danno;
    string clase;
    string tipo_escudo;
    defensas* puntero_cabeza_defensas = nullptr;  // tope de la pila de escudos
    armas* puntero_principio = nullptr;            // frente de la cola de armas
    armas* puntero_final = nullptr;                // final de la cola de armas
    Operativo* siguiente_operativo = nullptr;
};

// cabeza de la lista enlazada global de operativos
Operativo* Cabeza_lista_operativos = nullptr;

// ============================================================
// PROTOTIPOS DE FUNCIONES
// ============================================================
void asignar_clase(Operativo*& Nuevo_operativo);
void crear_pila_escudos(Operativo*& Nuevo_operativo);
void crear_armamento(Operativo*& Nuevo_operativo);
void fabricar_operativo();
void insertar_operativos_a_lista(Operativo*& cabeza, Operativo* nuevo_operativo);
void mostrar_defensas_por_id(Operativo* Cabeza_lista_operativos, int id);
void mostrar_defensas(Operativo* aux_operativo);
void mostrar_armas_por_id(Operativo* aux_operativo, int id);
void mostrar_armas(Operativo* aux_operativo);
void mostrar_operativo_por_id(Operativo* Cabeza_lista_operativos, int id);
void imprimir_lista_de_operativos(Operativo* Cabeza_lista_operativos);
void eliminar_operativo_por_id(int id);
void modificar_operativo_por_id(int id);
void eliminar_escudo_superior(Operativo* actual);
void eliminar_primera_arma(Operativo* actual);
void modificar_arma_especifica(int id_op, int id_arma_vieja, int id_arma_nueva);
void agregar_escudo_a_operativo(int id);
void agregar_arma_a_operativo(int id);
void limpiarMemoria();
void mostrarMenu();

// ============================================================
// DESARROLLO DE FUNCIONES
// ============================================================

// Aqui comienza Samuel Marquez

void asignar_clase(Operativo*& Nuevo_operativo) { // permite asignar la clase de un nuevo operativo
    int clase;
    cout << "SELECCIONE LA CLASE DEL NUEVO OPERATIVO" << endl;
    cout << "1. Juggernaut (Tanque)" << endl;
    cout << "   -HP Base: 150" << endl;
    cout << "   -Arma Base: Danno 15" << endl;
    cout << "   -Inventario Inicial: 3 Escudos Fisicos" << endl;
    cout << "----------------------------------------------" << endl;
    cout << "2. Ejecutor (Asesino)" << endl;
    cout << "   -HP base: 100" << endl;
    cout << "   -Arma base: Danno 30" << endl;
    cout << "   -Inventario Inicial: 1 Escudo Anti-Plasma" << endl;
    cout << "----------------------------------------------" << endl;
    cout << "3. Espectro (Hacker)" << endl;
    cout << "   -HP base: 60" << endl;
    cout << "   -Arma base: Danno 10" << endl;
    cout << "   -Inventario Inicial: Sin escudos. Unica clase con Control Mental" << endl;
    cout << "Seleccione: ";
    cin >> clase;
    switch (clase) {
        case 1:
            Nuevo_operativo->clase = "Juggernaut";
            Nuevo_operativo->HP_Base = 150;
            Nuevo_operativo->danno = 15;
            Nuevo_operativo->numero_de_escudos = 3;
            Nuevo_operativo->tipo_escudo = "Fisico";
            crear_pila_escudos(Nuevo_operativo);
            crear_armamento(Nuevo_operativo);
            break;
        case 2:
            Nuevo_operativo->clase = "Ejecutor";
            Nuevo_operativo->HP_Base = 100;
            Nuevo_operativo->danno = 30;
            Nuevo_operativo->numero_de_escudos = 1;
            Nuevo_operativo->tipo_escudo = "Anti-Plasma";
            crear_pila_escudos(Nuevo_operativo);
            crear_armamento(Nuevo_operativo);
            break;
        case 3:
            Nuevo_operativo->clase = "Espectro";
            Nuevo_operativo->HP_Base = 60;
            Nuevo_operativo->danno = 10;
            Nuevo_operativo->numero_de_escudos = 0;
            Nuevo_operativo->tipo_escudo = "Ninguno";
            crear_armamento(Nuevo_operativo);
            break;
        default:
            cout << "Dato invalido" << endl;
    }
}

void crear_pila_escudos(Operativo*& Nuevo_operativo) { // crea la pila de escudos del operativo
    for (int i = 0; i < Nuevo_operativo->numero_de_escudos; i++) {
        defensas* puntero_nuevo_escudo = new defensas();
        puntero_nuevo_escudo->Escudo = Nuevo_operativo->tipo_escudo;
        puntero_nuevo_escudo->siguiente_defensa = Nuevo_operativo->puntero_cabeza_defensas;
        Nuevo_operativo->puntero_cabeza_defensas = puntero_nuevo_escudo;
    }
}

void crear_armamento(Operativo*& Nuevo_operativo) { // crea la cola de armas del operativo
    int numero_de_blast = (rand() % 4) + 1;
    for (int i = 0; i < numero_de_blast; i++) {
        int indice_aleatorio = (rand() % 5);
        armas* nueva_arma = new armas();
        nueva_arma->arma = arsenal_armas[indice_aleatorio];
        nueva_arma->id_arma = indice_aleatorio;
        // el troyano es exclusivo de espectros
        if (Nuevo_operativo->clase != "Espectro" && nueva_arma->arma == arsenal_armas[2]) {
            nueva_arma->arma = arsenal_armas[0];
            nueva_arma->id_arma = 0;
        }
        if (Nuevo_operativo->puntero_principio == nullptr) {
            Nuevo_operativo->puntero_principio = nueva_arma;
            Nuevo_operativo->puntero_final = nueva_arma;
        } else {
            Nuevo_operativo->puntero_final->siguiente_arma = nueva_arma;
            Nuevo_operativo->puntero_final = nueva_arma;
        }
    }
}

void fabricar_operativo() { // crea un nuevo operativo y lo inserta en la lista
    Operativo* Nuevo_operativo = new Operativo();
    cout << "Introduzca el ID del operativo: ";
    cin >> Nuevo_operativo->ID_Clave;
    cout << "Seleccione el Bando del operativo:" << endl;
    cout << "1. Resistencia Neon" << endl;
    cout << "2. Corporacion OMEGA" << endl;
    cout << "Seleccione: ";
    cin >> Nuevo_operativo->Bando;
    if (Nuevo_operativo->Bando != 1 && Nuevo_operativo->Bando != 2) {
        Nuevo_operativo->Bando = 1;
        cout << "Bando invalido, asignado a Resistencia Neon por defecto." << endl;
    }
    asignar_clase(Nuevo_operativo);
    insertar_operativos_a_lista(Cabeza_lista_operativos, Nuevo_operativo);
    cout << "Operativo inyectado en Yggdrasil exitosamente." << endl;
}

// Empieza parte del trabajo de Julio Sequera

void insertar_operativos_a_lista(Operativo*& cabeza, Operativo* nuevo_operativo) {
    // insercion ordenada por ID_Clave de menor a mayor
    if (cabeza == nullptr || cabeza->ID_Clave > nuevo_operativo->ID_Clave) {
        nuevo_operativo->siguiente_operativo = cabeza;
        cabeza = nuevo_operativo;
    } else {
        Operativo* actual = cabeza;
        while (actual->siguiente_operativo != nullptr && actual->siguiente_operativo->ID_Clave < nuevo_operativo->ID_Clave) {
            actual = actual->siguiente_operativo;
        }
        nuevo_operativo->siguiente_operativo = actual->siguiente_operativo;
        actual->siguiente_operativo = nuevo_operativo;
    }
} // Finaliza parte del trabajo de Julio Sequera

void mostrar_defensas_por_id(Operativo* Cabeza_lista_operativos, int id) { // imprime escudos de un operativo por id
    Operativo* aux_operativo = Cabeza_lista_operativos;
    if (aux_operativo == nullptr) {
        cout << "Lista vacia" << endl;
        return;
    }
    while (aux_operativo->ID_Clave != id) {
        aux_operativo = aux_operativo->siguiente_operativo;
        if (aux_operativo == nullptr) {
            cout << "ID no encontrado" << endl;
            return;
        }
    }
    defensas* aux_defensas = aux_operativo->puntero_cabeza_defensas;
    if (aux_defensas == nullptr) {
        cout << "Este operativo no tiene escudos." << endl;
        return;
    }
    cout << "[PILA DE ESCUDOS - ID " << id << "]" << endl;
    cout << "[CANTIDAD DE ESCUDOS = " << aux_operativo->numero_de_escudos << "]" << endl;
    cout << "[TIPO DE ESCUDO: " << aux_defensas->Escudo << "]" << endl;
}

void mostrar_defensas(Operativo* aux_operativo) { // imprime la pila de escudos de un operativo
    if (aux_operativo == nullptr) {
        cout << "Operativo nulo" << endl;
        return;
    }
    defensas* aux_defensas = aux_operativo->puntero_cabeza_defensas;
    if (aux_defensas == nullptr) {
        cout << "[SIN ESCUDOS]" << endl;
        return;
    }
    cout << "[CANTIDAD DE ESCUDOS = " << aux_operativo->numero_de_escudos << "] ";
    cout << "[TIPO: " << aux_defensas->Escudo << "]" << endl;
}

void mostrar_armas_por_id(Operativo* aux_operativo, int id) { // imprime la cola de armas por id
    if (aux_operativo == nullptr) {
        cout << "Lista vacia" << endl;
        return;
    }
    while (aux_operativo->ID_Clave != id) {
        aux_operativo = aux_operativo->siguiente_operativo;
        if (aux_operativo == nullptr) {
            cout << "ID no encontrado" << endl;
            return;
        }
    }
    armas* principio_cola = aux_operativo->puntero_principio;
    if (principio_cola == nullptr) {
        cout << "Este operativo no tiene armas." << endl;
        return;
    }
    cout << "[COLA DE ARSENAL - ID " << id << "]" << endl;
    while (principio_cola != nullptr) {
        cout << " -> " << principio_cola->arma << " (id_arma: " << principio_cola->id_arma << ")" << endl;
        principio_cola = principio_cola->siguiente_arma;
    }
}

void mostrar_armas(Operativo* aux_operativo) { // imprime la cola de armas
    if (aux_operativo == nullptr) {
        cout << "Operativo nulo" << endl;
        return;
    }
    armas* principio_cola = aux_operativo->puntero_principio;
    if (principio_cola == nullptr) {
        cout << "[SIN ARMAS]" << endl;
        return;
    }
    cout << "[ARSENAL DE ARMAS]" << endl;
    while (principio_cola != nullptr) {
        cout << " -> " << principio_cola->arma << " (id_arma: " << principio_cola->id_arma << ")" << endl;
        principio_cola = principio_cola->siguiente_arma;
    }
}

void mostrar_operativo_por_id(Operativo* Cabeza_lista_operativos, int id) { // imprime un operativo por su id
    Operativo* aux_cabeza = Cabeza_lista_operativos;
    if (aux_cabeza == nullptr) {
        cout << "Lista vacia" << endl;
        return;
    }
    while (aux_cabeza->ID_Clave != id) {
        aux_cabeza = aux_cabeza->siguiente_operativo;
        if (aux_cabeza == nullptr) {
            cout << "ID no encontrado" << endl;
            return;
        }
    }
    cout << "============================================" << endl;
    cout << "  OPERATIVO ID  = " << aux_cabeza->ID_Clave << endl;
    cout << "  BANDO         = " << (aux_cabeza->Bando == 1 ? "Resistencia Neon" : "Corporacion OMEGA") << endl;
    cout << "  CLASE         = " << aux_cabeza->clase << endl;
    cout << "  HP BASE       = " << aux_cabeza->HP_Base << endl;
    cout << "  DANNO BASE    = " << aux_cabeza->danno << endl;
    mostrar_defensas(aux_cabeza);
    mostrar_armas(aux_cabeza);
    cout << "============================================" << endl;
}

void imprimir_lista_de_operativos(Operativo* Cabeza_lista_operativos) { // imprime todos los operativos
    Operativo* aux_cabeza = Cabeza_lista_operativos;
    if (aux_cabeza == nullptr) {
        cout << "No hay operativos en Yggdrasil." << endl;
        return;
    }
    cout << "============================================" << endl;
    cout << "       OPERATIVOS EN YGGDRASIL              " << endl;
    cout << "============================================" << endl;
    while (aux_cabeza != nullptr) {
        cout << "  ID          = " << aux_cabeza->ID_Clave << endl;
        cout << "  BANDO       = " << (aux_cabeza->Bando == 1 ? "Resistencia Neon" : "Corporacion OMEGA") << endl;
        cout << "  CLASE       = " << aux_cabeza->clase << endl;
        cout << "  HP BASE     = " << aux_cabeza->HP_Base << endl;
        cout << "  DANNO BASE  = " << aux_cabeza->danno << endl;
        mostrar_defensas(aux_cabeza);
        mostrar_armas(aux_cabeza);
        cout << "--------------------------------------------" << endl;
        aux_cabeza = aux_cabeza->siguiente_operativo;
    }
} // Aqui termina Samuel Marquez

// Empieza el trabajo de Gabriel Alvarez

void eliminar_operativo_por_id(int id) {
    Operativo* actual = Cabeza_lista_operativos;
    Operativo* anterior = nullptr;

    // buscar operativo en la lista
    while (actual != nullptr && actual->ID_Clave != id) {
        anterior = actual;
        actual = actual->siguiente_operativo;
    }

    if (actual == nullptr) {
        cout << "ID no encontrado" << endl;
        return;
    }

    // vaciar pila de escudos del operativo
    while (actual->puntero_cabeza_defensas != nullptr) {
        eliminar_escudo_superior(actual);
    }

    // vaciar cola de armas del operativo
    while (actual->puntero_principio != nullptr) {
        eliminar_primera_arma(actual);
    }

    // desenlazar el operativo de la lista
    if (anterior == nullptr) {
        Cabeza_lista_operativos = actual->siguiente_operativo;
    } else {
        anterior->siguiente_operativo = actual->siguiente_operativo;
    }

    delete actual;
    cout << "Operativo " << id << " eliminado exitosamente." << endl;
}

void modificar_operativo_por_id(int id) {
    Operativo* aux = Cabeza_lista_operativos;
    while (aux != nullptr && aux->ID_Clave != id) {
        aux = aux->siguiente_operativo;
    }

    if (aux == nullptr) {
        cout << "ID no encontrado" << endl;
        return;
    }

    int opcion;
    cout << "============================================" << endl;
    cout << "  MODIFICAR OPERATIVO ID = " << id << endl;
    cout << "============================================" << endl;
    cout << "Que desea modificar?" << endl;
    cout << "1. HP Base (actual: " << aux->HP_Base << ")" << endl;
    cout << "2. Bando (actual: " << (aux->Bando == 1 ? "Resistencia Neon" : "Corporacion OMEGA") << ")" << endl;
    cout << "3. [PUSH] Agregar escudo a la Pila" << endl;
    cout << "4. [POP] Destruir el escudo superior" << endl;
    cout << "5. [ENQUEUE] Agregar arma a la Cola" << endl;
    cout << "6. [DEQUEUE] Disparar la primera arma" << endl;
    cout << "7. Modificar un arma especifica (Trampa de memoria)" << endl;
    cout << "Seleccione: ";
    cin >> opcion;

    switch (opcion) {
        case 1: {
            int nueva_hp;
            cout << "Nueva HP base: ";
            cin >> nueva_hp;
            aux->HP_Base = nueva_hp;
            cout << "HP actualizada." << endl;
            break;
        }
        case 2: {
            int nuevo_bando;
            cout << "Nuevo bando (1=Neon / 2=OMEGA): ";
            cin >> nuevo_bando;
            if (nuevo_bando == 1 || nuevo_bando == 2) {
                aux->Bando = nuevo_bando;
                cout << "Bando actualizado." << endl;
            } else {
                cout << "Bando invalido." << endl;
            }
            break;
        }
        case 3:
            agregar_escudo_a_operativo(id);
            break;
        case 4:
            if (aux->puntero_cabeza_defensas != nullptr) {
                eliminar_escudo_superior(aux);
                cout << "Escudo superior destruido exitosamente (Pop)." << endl;
            } else {
                cout << "El operativo ya no tiene escudos." << endl;
            }
            break;
        case 5:
            agregar_arma_a_operativo(id);
            break;
        case 6:
            if (aux->puntero_principio != nullptr) {
                cout << "Disparando: " << aux->puntero_principio->arma << "..." << endl;
                eliminar_primera_arma(aux);
                cout << "Arma retirada de la cola exitosamente (Dequeue)." << endl;
            } else {
                cout << "El operativo no tiene armas para disparar." << endl;
            }
            break;
        case 7: {
            int id_arma_vieja, id_arma_nueva;
            cout << "Armas: 0=Laser 1=Perforante 2=Troyano(solo Espectro) 3=Disrupcion 4=Racimo" << endl;
            cout << "ID del arma a reemplazar: ";
            cin >> id_arma_vieja;
            cout << "ID del arma nueva: ";
            cin >> id_arma_nueva;
            modificar_arma_especifica(id, id_arma_vieja, id_arma_nueva);
            break;
        }
        default:
            cout << "Opcion invalida." << endl;
    }
}

void eliminar_escudo_superior(Operativo* actual) { // elimina el escudo del tope de la pila
    if (actual == nullptr || actual->puntero_cabeza_defensas == nullptr) return;
    defensas* a_borrar = actual->puntero_cabeza_defensas;
    actual->puntero_cabeza_defensas = actual->puntero_cabeza_defensas->siguiente_defensa;
    actual->numero_de_escudos--;
    delete a_borrar;
}

void eliminar_primera_arma(Operativo* actual) { // elimina el arma del frente de la cola
    if (actual == nullptr || actual->puntero_principio == nullptr) return;
    armas* a_borrar = actual->puntero_principio;
    actual->puntero_principio = actual->puntero_principio->siguiente_arma;
    if (actual->puntero_principio == nullptr) {
        actual->puntero_final = nullptr;
    }
    delete a_borrar;
}

void modificar_arma_especifica(int id_op, int id_arma_vieja, int id_arma_nueva) {
    Operativo* aux = Cabeza_lista_operativos;
    while (aux != nullptr && aux->ID_Clave != id_op) aux = aux->siguiente_operativo;

    if (aux == nullptr) {
        cout << "Operativo no encontrado." << endl;
        return;
    }

    // validar troyano para no-espectros
    if (id_arma_nueva == 2 && aux->clase != "Espectro") {
        cout << "ERROR: El Troyano es exclusivo de Espectros." << endl;
        return;
    }

    armas* temp = aux->puntero_principio;
    while (temp != nullptr) {
        if (temp->id_arma == id_arma_vieja) {
            temp->id_arma = id_arma_nueva;
            temp->arma = arsenal_armas[id_arma_nueva];
            cout << "Arma actualizada exitosamente." << endl;
            return;
        }
        temp = temp->siguiente_arma;
    }
    cout << "Arma no encontrada en el arsenal." << endl;
} // Termina el trabajo de Gabriel Alvarez

// Empieza el trabajo de Julio Sequera

void agregar_escudo_a_operativo(int id) {
    Operativo* aux = Cabeza_lista_operativos;

    while (aux != nullptr && aux->ID_Clave != id) {
        aux = aux->siguiente_operativo;
    }

    if (aux == nullptr) {
        cout << "ID no encontrado" << endl;
        return;
    }

    if (aux->clase == "Espectro") {
        cout << "ERROR: Los Espectros no pueden equipar escudos." << endl;
        return;
    }

    // crear y apilar nuevo escudo
    defensas* nuevo_escudo = new defensas();
    nuevo_escudo->Escudo = aux->tipo_escudo;
    nuevo_escudo->siguiente_defensa = aux->puntero_cabeza_defensas;
    aux->puntero_cabeza_defensas = nuevo_escudo;
    aux->numero_de_escudos++;
    cout << "Escudo agregado al operativo " << id << "." << endl;
}

void agregar_arma_a_operativo(int id) {
    Operativo* aux = Cabeza_lista_operativos;

    while (aux != nullptr && aux->ID_Clave != id) {
        aux = aux->siguiente_operativo;
    }

    if (aux == nullptr) {
        cout << "ID no encontrado" << endl;
        return;
    }

    int id_arma_nueva = rand() % 5;

    // el troyano es exclusivo de espectros
    if (id_arma_nueva == 2 && aux->clase != "Espectro") {
        id_arma_nueva = 0;
    }

    // encolar nueva arma al final
    armas* nueva_arma = new armas();
    nueva_arma->id_arma = id_arma_nueva;
    nueva_arma->arma = arsenal_armas[id_arma_nueva];
    nueva_arma->siguiente_arma = nullptr;

    if (aux->puntero_principio == nullptr) {
        aux->puntero_principio = nueva_arma;
        aux->puntero_final = nueva_arma;
    } else {
        aux->puntero_final->siguiente_arma = nueva_arma;
        aux->puntero_final = nueva_arma;
    }
    cout << "Arma '" << nueva_arma->arma << "' encolada al operativo " << id << "." << endl;
}

void limpiarMemoria() { // libera toda la memoria dinamica al salir
    Operativo* actual = Cabeza_lista_operativos;
    int cantidad = 0;
    while (actual != nullptr) {
        Operativo* temp = actual;
        actual = actual->siguiente_operativo;
        while (temp->puntero_cabeza_defensas != nullptr) {
            eliminar_escudo_superior(temp);
        }
        while (temp->puntero_principio != nullptr) {
            eliminar_primera_arma(temp);
        }
        delete temp;
        cantidad++;
    }
    Cabeza_lista_operativos = nullptr;
    cout << "Limpieza completada. " << cantidad << " operativos eliminados." << endl;
} // Termina el trabajo de Julio Sequera

// ============================================================
// MENU Y MAIN
// ============================================================

void mostrarMenu() {
    cout << "\n============================================" << endl;
    cout << "   OPERACION YGGDRASIL - CENTRO DE MANDO   " << endl;
    cout << "============================================" << endl;
    cout << "1. Inyectar nuevo operativo" << endl;
    cout << "2. Ver todos los operativos" << endl;
    cout << "3. Buscar operativo por ID" << endl;
    cout << "4. Modificar operativo (Incluye PUSH/POP/ENQUEUE/DEQUEUE)" << endl;
    cout << "5. Eliminar operativo" << endl;
    cout << "6. Ver escudos de un operativo" << endl;
    cout << "7. Ver arsenal de un operativo" << endl;
    cout << "8. Salir (y Limpiar Memoria)" << endl;
    cout << "============================================" << endl;
    cout << "Seleccione una opcion: ";
}

int main() {
    srand(time(NULL));

    int opcion;
    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case 1:
                fabricar_operativo();
                break;

            case 2:
                imprimir_lista_de_operativos(Cabeza_lista_operativos);
                break;

            case 3: {
                int id;
                cout << "Ingrese el ID del operativo: ";
                cin >> id;
                mostrar_operativo_por_id(Cabeza_lista_operativos, id);
                break;
            }

            case 4: {
                int id;
                cout << "Ingrese el ID del operativo a modificar: ";
                cin >> id;
                modificar_operativo_por_id(id);
                break;
            }

            case 5: {
                int id;
                cout << "Ingrese el ID del operativo a eliminar: ";
                cin >> id;
                eliminar_operativo_por_id(id);
                break;
            }

            case 6: {
                int id;
                cout << "Ingrese el ID del operativo: ";
                cin >> id;
                mostrar_defensas_por_id(Cabeza_lista_operativos, id);
                break;
            }

            case 7: {
                int id;
                cout << "Ingrese el ID del operativo: ";
                cin >> id;
                mostrar_armas_por_id(Cabeza_lista_operativos, id);
                break;
            }

            case 8:
                limpiarMemoria();
                cout << "Saliendo de Yggdrasil..." << endl;
                break;

            default:
                cout << "Opcion invalida." << endl;
        }

    } while (opcion != 8);

    return 0;
}