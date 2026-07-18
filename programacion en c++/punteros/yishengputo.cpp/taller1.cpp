#include <iostream>
#include <string>
#include <ctime>

using namespace std;

/* EXAMEN DE PROGRAMACIÓN – SISTEMA DE COMANDO ESTELAR (ESTILO ESTRUCTURADO)

Instrucciones:
El taller es individual. Deberás implementar las funciones solicitadas en el examen.
Se pueden agregar funciones auxiliares si se considera necesario.
Elige 3 de los 5 ejercicios propuestos, tomando en cuenta el requisito obligatorio que aplica para todos los casos. 
Cada uno de los ejercicios vale 4 puntos, para un total de 20 puntos.

- No se permite el uso de estructuras de datos avanzadas como vectores, listas, mapas, etc. Solo se pueden usar punteros y estructuras.
- No se permite el uso de bibliotecas externas, solo las estándar de C++.
- No se permite el uso de programación orientada a objetos (clases, herencia, etc.). El enfoque debe ser estructurado.
- No debe usarse IA para resolver el examen. El uso de esto será considerado como plagio y se aplicarán las sanciones correspondientes.
- No debe entregarse código copiado de internet o de otros estudiantes. El plagio será sancionado severamente.

Nota: El código debe compilar y ejecutarse correctamente en un entorno compatible con C++.

Opciones de Ejercicios:
1 → Dar de baja (eliminar) una nave específica de una flota por su ID.
2 → Contar cuántos pilotos en todo el sistema tienen al menos una licencia de tipo "Combate".
3 → Insertar un nuevo piloto en una flota ordenado descendentemente por sus horas de vuelo.
4 → Transferir todas las naves operativas de una flota a otra.
5 → Realizar mantenimiento: Establecer al 100% la salud de todas las naves de categoría "Caza" en todas las flotas.

Requisito obligatorio para todos los casos:
Implementa una función destruirSistema(Flota* listaFlotas) que libere absolutamente todos los nodos de memoria dinámica (flotas, naves, pilotos, licencias, misiones).
*/

// Estructuras básicas del sistema
struct Fecha {
    int dia, mes, anio;
};

struct Nave {
    int id;
    string modelo, categoria;
    float salud; // Porcentaje de 0.0 a 100.0
    Nave* siguiente;
};

struct Licencia {
    string tipo; // Ej: "Combate", "Navegación", "Carga"
    int nivel;
    Licencia* siguiente;
};

struct Piloto {
    int id;
    string nombre, rango;
    int horasVuelo;
    Licencia* licencias;
    Piloto* siguiente;
};

struct Mision {
    int id;
    Fecha fecha;
    Piloto* piloto;
    Nave* navesAsignadas; // Naves clonadas para el historial de la misión
    string estado; // "Completada", "En curso", "Fallida"
    Mision* siguiente;
};

struct Flota {
    int id;
    string nombre, sector;
    Nave* naves;
    Piloto* pilotos;
    Mision* misiones;
    Flota* siguiente;
};

// Variables globales
Flota* flotas = nullptr;
int contadorIds = 1;

// Función para buscar flota por ID
Flota* buscarFlota(int id) {
    Flota* actual = flotas;
    while (actual && actual->id != id) {
        actual = actual->siguiente;
    }
    return actual;
}

// Agregar flota al sistema
void agregarFlota(string nombre, string sector) {
    Flota* nueva = new Flota{contadorIds++, nombre, sector, nullptr, nullptr, nullptr, flotas};
    flotas = nueva;
}

// Agregar nave a una flota
void agregarNaveAFlota(int idFlota, int idNave, string modelo, string categoria, float salud) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    Nave* nueva = new Nave{idNave, modelo, categoria, salud, flota->naves};
    flota->naves = nueva;
}

// Registrar piloto en una flota
void registrarPilotoEnFlota(int idFlota, int idPiloto, string nombre, string rango, int horasVuelo) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    Piloto* nuevo = new Piloto{idPiloto, nombre, rango, horasVuelo, nullptr, flota->pilotos};
    flota->pilotos = nuevo;
}

// Otorgar licencia a un piloto
void otorgarLicenciaAPiloto(int idFlota, int idPiloto, string tipo, int nivel) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    
    Piloto* actual = flota->pilotos;
    while (actual && actual->id != idPiloto) {
        actual = actual->siguiente;
    }
    
    if (!actual) return;
    Licencia* nueva = new Licencia{tipo, nivel, actual->licencias};
    actual->licencias = nueva;
}

// Buscar nave en flota
Nave* buscarNaveEnFlota(int idFlota, int idNave) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return nullptr;
    Nave* actual = flota->naves;
    while (actual && actual->id != idNave) {
        actual = actual->siguiente;
    }
    return actual;
}

// Registrar misión
void registrarMision(int idFlota, int idPiloto, int* idsNaves, int numNaves, string estado) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    
    Piloto* piloto = flota->pilotos;
    while (piloto && piloto->id != idPiloto) piloto = piloto->siguiente;
    if (!piloto) return;

    Nave* navesDesplegadas = nullptr;
    Nave* ultimo = nullptr;

    for (int i = 0; i < numNaves; i++) {
        Nave* naveOriginal = buscarNaveEnFlota(idFlota, idsNaves[i]);
        if (!naveOriginal || naveOriginal->salud < 20.0f) return; // No sale si la salud es crítica

        Nave* copia = new Nave{*naveOriginal};
        copia->siguiente = nullptr;

        if (!navesDesplegadas) {
            navesDesplegadas = ultimo = copia;
        } else {
            ultimo->siguiente = copia;
            ultimo = copia;
        }
        
        // Simular desgaste por la misión
        naveOriginal->salud -= 15.0f; 
    }

    time_t now = time(0);
    tm* ltm = localtime(&now);
    Fecha fecha = {ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year};

    Mision* nueva = new Mision{contadorIds++, fecha, piloto, navesDesplegadas, estado, flota->misiones};
    flota->misiones = nueva;
}

// Mostrar flotas
void mostrarFlotas() {
    for (Flota* f = flotas; f; f = f->siguiente)
        cout << "ID: " << f->id << " | Nombre: " << f->nombre << " | Sector: " << f->sector << endl;
}

// Mostrar naves
void mostrarNavesDeFlota(int idFlota) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    for (Nave* n = flota->naves; n; n = n->siguiente)
        cout << "ID: " << n->id << " | Modelo: " << n->modelo << " | Cat: " << n->categoria << " | Salud: " << n->salud << "%" << endl;
}

// Mostrar pilotos
void mostrarPilotosDeFlota(int idFlota) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    for (Piloto* p = flota->pilotos; p; p = p->siguiente)
        cout << "ID: " << p->id << " | " << p->nombre << " | Rango: " << p->rango << " | Horas: " << p->horasVuelo << endl;
}

// Mostrar misiones
void mostrarMisionesDeFlota(int idFlota) {
    Flota* flota = buscarFlota(idFlota);
    if (!flota) return;
    for (Mision* m = flota->misiones; m; m = m->siguiente)
        cout << "Misión ID: " << m->id << " | Fecha: " << m->fecha.dia << "/" << m->fecha.mes << "/" << m->fecha.anio 
             << " | Piloto: " << m->piloto->nombre << " | Estado: " << m->estado << endl;
}

// ====================================================================
// DECLARACIÓN DE LAS FUNCIONES A IMPLEMENTAR POR EL ESTUDIANTE
// ====================================================================
void darDeBajaNave(Flota* flotas, int idFlota, int idNave); // Opción 1
int contarPilotosConLicenciaCombate(Flota* flotas); // Opción 2
// void insertarPilotoOrdenado(int idFlota, Piloto* nuevoPiloto); // Opción 3 (firma sugerida)
void transferirNaves(Flota* origen, Flota* destino); // Opción 4
void repararCazas(Flota* flotas); // Opción 5
void destruirSistema(Flota* listaFlotas); // Obligatorio

int main() {
    // 🌌 Se agregan dos flotas al sistema
    agregarFlota("Vanguardia del Grimorio", "Sector Alpha");
    agregarFlota("Exploradores del Ente", "Sector Omega");

    // 🚀 Se asignan naves a las flotas
    agregarNaveAFlota(1, 101, "X-Wing Mk II", "Caza", 85.5);
    agregarNaveAFlota(1, 102, "Interceptor T-4", "Caza", 100.0);
    agregarNaveAFlota(2, 201, "Coloso Carguero", "Carguero", 90.0);
    agregarNaveAFlota(2, 202, "Sonda Nova", "Exploración", 100.0);

    // 👨‍🚀 Se registran pilotos en las flotas
    registrarPilotoEnFlota(1, 1001, "Comandante Shepard", "Élite", 1500);
    registrarPilotoEnFlota(1, 1002, "Teniente Ripley", "Oficial", 800);
    registrarPilotoEnFlota(2, 2001, "Capitán Reynolds", "Veterano", 2100);

    // 📜 Se otorgan licencias a los pilotos
    otorgarLicenciaAPiloto(1, 1001, "Combate", 5);
    otorgarLicenciaAPiloto(1, 1001, "Navegación", 4);
    otorgarLicenciaAPiloto(2, 2001, "Carga", 5);

    // 📋 Mostrar información base
    cout << "\n--- FLOTAS ACTIVAS ---\n";
    mostrarFlotas();

    cout << "\n--- NAVES EN VANGUARDIA ---\n";
    mostrarNavesDeFlota(1);

    cout << "\n--- PILOTOS EN VANGUARDIA ---\n";
    mostrarPilotosDeFlota(1);

    // ⚔️ Se registra una misión en Vanguardia 
    // Shepard despliega 2 Cazas
    int navesDesplegadas[] = {101, 102};
    registrarMision(1, 1001, navesDesplegadas, 2, "Completada");

    cout << "\n--- MISIONES EN VANGUARDIA ---\n";
    mostrarMisionesDeFlota(1);
    
    // NOTA: Para probar el código del examen, los estudiantes deberán 
    // descomentar y utilizar las llamadas a sus funciones aquí.

     
    
    int combatientes = contarPilotosConLicenciaCombate(flotas);
    cout << "\nPilotos aptos para combate: " << combatientes << endl;

    darDeBajaNave(flotas, 1, 102);
    cout << "\nNave 102 dada de baja de la Vanguardia.\n";

    repararCazas(flotas);
    cout << "\nCazas reparados al 100% de salud.\n";

    transferirNaves(buscarFlota(2), buscarFlota(1));
    cout << "\nNaves del Ente transferidas a la Vanguardia.\n";

    destruirSistema(flotas);
    cout << "\nSistema destruido y memoria liberada.\n";
    

    return 0;
}

void darDeBajaNave(Flota* flotas, int idFlota, int idNave){
 Flota *f = flotas;
 while(f!=nullptr && f->id !=idFlota){
    f = f->siguiente; 
 }

if( f ==nullptr){
    cout<<"no se ha encontrado flota"<<endl; 
    return; 
}

Nave *actual = f->naves; 
Nave *anterior = nullptr; 

while(actual!=nullptr){
if(actual->id == idNave){
 if(anterior == nullptr){
   f->naves = actual->siguiente; 
}
else{
   anterior->siguiente = actual->siguiente; 
}
delete actual; 
return; 
}
anterior = actual; 
actual = actual->siguiente; 
}
cout<<"Error, la nave de id"<<idNave<<"no ha sido encontrada"; 
}
void repararCazas(Flota* flotas){
Flota *f = flotas; 

while( f!=nullptr){
Nave *n = f->naves; 

while((n!=nullptr)){
if(n->categoria == "Caza"){
    n->salud = 100.0; 
}
n = n->siguiente; 
}
f = f->siguiente; 
}
}
void destruirSistema(Flota* listaFlotas){
Flota* f = listaFlotas;
 while( f !=nullptr){
    Piloto *p = f->pilotos; 
    while(p!=nullptr){
     Licencia *l = p->licencias; 
       while (l!=nullptr){
            Licencia* auxL = l; 
            l = l->siguiente; 
            delete auxL; 
        }
        Piloto *auxP = p; 
        p = p->siguiente; 
       delete auxP; 
    } 
Nave *n = f->naves; 
while(n!=nullptr){
    Nave *auxN = n; 
    n = n->siguiente; 
    delete auxN; 
}
Mision *m = f->misiones; 
while(m!= nullptr){
Nave * nc = m->navesAsignadas; 
while(nc!=nullptr){
    Nave *auxNC = nc; 
    nc = nc->siguiente; 
    delete auxNC; 
}
Flota* tempF = f; 
f = f->siguiente; 
delete tempF; 
}

}
 
}


  