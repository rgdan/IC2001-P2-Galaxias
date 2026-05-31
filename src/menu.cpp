#include "menu.hpp"

#include "graph.hpp"
#include "systemio.hpp"

#include <iostream>
#include <cctype>
#include <limits>

using namespace std;

static Grafo grafo;

// mucho codigo del proyecto de clash

/*

░█▀█░█░█░█░█░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█▀█░█░█░▄▀▄░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀░▀░▀▀▀░▀░▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀

*/

//utilidades (limpiar buffer, pausar, leer opcion)
//limpiamos para que no se vea feo por el /n que sobra
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//funcion para leer una linea de texto con un prompt
string leerLinea(const string& prompt) {
    cout << prompt;
    string valor;
    getline(cin >> ws, valor);
    return valor;
}

//funcion para leer un double con un prompt, retorna true si se pudo leer correctamente
bool leerDouble(const string& prompt, double& valor) {
    cout << prompt;
    if (cin >> valor) {
        limpiarBuffer();
        return true;
    }
    cin.clear();
    limpiarBuffer();
    return false;
}

//funcion para leer un booleano con un prompt, retorna true si se pudo leer correctamente
bool leerBool(const string& prompt, bool& valor) {
    string texto = leerLinea(prompt);
    if (texto == "true") {
        valor = true;
        return true;
    }
    if (texto == "false") {
        valor = false;
        return true;
    }
    return false;
}

//esto es para que el usuario pueda leer el resultado antes de que se borre la pantalla
void pausar() {
    cout << "\nDoble enter para continuar...";
    limpiarBuffer();
    cin.get();
}

//aqui leo la opcion y me fijo si es una opcion validaS
int leerOpcion(int min, int max) {
    int op;
    while (true) {
        cout << ">> ";
        if (cin >> op && op >= min && op <= max) {
            limpiarBuffer();
            return op;
        }
        cin.clear();
        limpiarBuffer();
        cout << "Opcion invalida: ";
    }
}

/*

░█▄█░█▀▀░█▀█░█░█░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█░█░█▀▀░█░█░█░█░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀░▀░▀▀▀░▀░▀░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀

*/

void menuConsultas() {
    int op;
    do {
        cout << "" << endl;
        cout << "=== Consultas ===" << endl;
        cout << "[ CONSULTAS SERAN IMPRESAS EN CONSOLA ]" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Mostrar todas las rutas posibles desde una galaxia" << endl;
        cout << "2. Indicar la ruta de menor costo entre dos galaxias" << endl;
        cout << "3. Mostrar el arbol de conexiones resultante del algoritmo de Kruskal" << endl;
        cout << "4. Consultar el historial de viajes por nave" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 4);

        if (op == 1) {
            // TODO: implementar reporte de rutas desde una galaxia
        } else if (op == 2) {
            // TODO: implementar ruta de menor costo entre dos galaxias
        } else if (op == 3) {
            // TODO: implementar arbol de Kruskal
        } else if (op == 4) {
            // TODO: implementar historial de viajes por nave
        }

        if (op != 0) pausar();
    } while (op != 0);
}

void menuReportes() {
    int op;
    do {
        cout << "" << endl;
        cout << "=== Reportes ===" << endl;
        cout << "[ SE GENERARA UN ARCHIVO .TXT CON LOS RESULTADOS ]" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Rutas mas cortas generadas" << endl;
        cout << "2. Arbol de expansiones (ruta galactica optimizada)" << endl;
        cout << "3. Cantidad de rutas calculadas" << endl;
        cout << "4. Galaxias con mayor conectividad" << endl;
        cout << "5. Comparacion entre rutas originales y optimizadas" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 5);

        if (op == 1) {
            // TODO: implementar rutas mas cortas generadas
        } else if (op == 2) {
            // TODO: implementar arbol de expansiones optimizado
        } else if (op == 3) {
            // TODO: implementar cantidad de rutas calculadas
        } else if (op == 4) {
            // TODO: implementar galaxias con mayor conectividad
        } else if (op == 5) {
            // TODO: implementar comparacion de rutas
        }

        if (op != 0) pausar();
    } while (op != 0);
}

void menuNodos() {
    int opNodo;
    do {
        cout << "" << endl;
        cout << "=== Nodos ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Agregar nodo" << endl;
        cout << "2. Imprimir nodos" << endl;
        cout << "3. Eliminar nodo" << endl;
        cout << "4. Modificar nodo" << endl;
        cout << "0. Volver" << endl;
        opNodo = leerOpcion(0, 4);

        if (opNodo == 1) {
            cout << "Si se agrega informacion antes de de cargar el grafo desde la API, no se podra descargar info desde el API." << endl;
            string id = leerLinea("ID: ");
            string codigo = leerLinea("Codigo: ");
            string nombre = leerLinea("Nombre: ");
            string tipo = leerLinea("Tipo: ");
            double x = 0.0;
            double y = 0.0;
            double z = 0.0;
            string descripcion = leerLinea("Descripcion: ");

            if (id.empty() || codigo.empty() || nombre.empty() || tipo.empty() || descripcion.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (buscarNodo(&grafo, id) != nullptr) {
                cout << "Error: el ID del nodo ya existe." << endl;
            } else if (!leerDouble("X: ", x) || !leerDouble("Y: ", y) || !leerDouble("Z: ", z)) {
                cout << "Error: coordenadas invalidas." << endl;
            } else if (x < 0 || y < 0 || z < 0) {
                cout << "Error: no se permiten valores negativos." << endl;
            } else {
                agregarNodo(&grafo, id, codigo, nombre, tipo, x, y, z, descripcion);
                cout << "Nodo agregado." << endl;
            }
        } else if (opNodo == 2) {
            imprimirNodos(&grafo);
        } else if (opNodo == 3) {
            string id = leerLinea("ID: ");
            if (id.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (eliminarNodo(&grafo, id)) {
                cout << "Nodo eliminado." << endl;
            } else {
                cout << "Error: el nodo no existe." << endl;
            }
        } else if (opNodo == 4) {
            string id = leerLinea("ID: ");
            string codigo = leerLinea("Codigo: ");
            string nombre = leerLinea("Nombre: ");
            string tipo = leerLinea("Tipo: ");
            double x = 0.0;
            double y = 0.0;
            double z = 0.0;
            string descripcion = leerLinea("Descripcion: ");

            if (id.empty() || codigo.empty() || nombre.empty() || tipo.empty() || descripcion.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (!buscarNodo(&grafo, id)) {
                cout << "Error: el nodo no existe." << endl;
            } else if (!leerDouble("X: ", x) || !leerDouble("Y: ", y) || !leerDouble("Z: ", z)) {
                cout << "Error: coordenadas invalidas." << endl;
            } else if (x < 0 || y < 0 || z < 0) {
                cout << "Error: no se permiten valores negativos." << endl;
            } else if (modificarNodo(&grafo, id, codigo, nombre, tipo, x, y, z, descripcion)) {
                cout << "Nodo modificado." << endl;
            } else {
                cout << "Error: no se pudo modificar el nodo." << endl;
            }
        }

        if (opNodo != 0) pausar();
    } while (opNodo != 0);
}

void menuAristas() {
    int opArista;
    do {
        cout << "" << endl;
        cout << "=== Aristas ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Agregar arista" << endl;
        cout << "2. Imprimir aristas" << endl;
        cout << "3. Eliminar arista" << endl;
        cout << "4. Modificar arista" << endl;
        cout << "0. Volver" << endl;
        opArista = leerOpcion(0, 4);

        if (opArista == 1) {
            cout << "Si se agrega informacion antes de de cargar el grafo desde la API, no se podra descargar info desde el API." << endl;
            string id = leerLinea("ID: ");
            string origen = leerLinea("Origen ID: ");
            string destino = leerLinea("Destino ID: ");
            string tipo = leerLinea("Tipo: ");
            double costo = 0.0;
            double tiempo = 0.0;
            bool activa = false;

            if (id.empty() || origen.empty() || destino.empty() || tipo.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (existeAristaId(&grafo, id)) {
                cout << "Error: el ID de la arista ya existe." << endl;
            } else if (!buscarNodo(&grafo, origen) || !buscarNodo(&grafo, destino)) {
                cout << "Error: origen o destino no existe." << endl;
            } else if (!leerDouble("Costo: ", costo) || !leerDouble("Tiempo (dias): ", tiempo)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (costo < 0 || tiempo < 0) {
                cout << "Error: no se permiten valores negativos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else {
                agregarArista(&grafo, id, origen, destino, tipo, costo, tiempo, activa);
                cout << "Arista agregada." << endl;
            }
        } else if (opArista == 2) {
            imprimirAristas(&grafo);
        } else if (opArista == 3) {
            string id = leerLinea("ID: ");
            if (id.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (eliminarArista(&grafo, id)) {
                cout << "Arista eliminada." << endl;
            } else {
                cout << "Error: la arista no existe." << endl;
            }
        } else if (opArista == 4) {
            string id = leerLinea("ID: ");
            string origen = leerLinea("Origen ID: ");
            string destino = leerLinea("Destino ID: ");
            string tipo = leerLinea("Tipo: ");
            double costo = 0.0;
            double tiempo = 0.0;
            bool activa = false;

            if (id.empty() || origen.empty() || destino.empty() || tipo.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (!existeAristaId(&grafo, id)) {
                cout << "Error: la arista no existe." << endl;
            } else if (!buscarNodo(&grafo, origen) || !buscarNodo(&grafo, destino)) {
                cout << "Error: origen o destino no existe." << endl;
            } else if (!leerDouble("Costo: ", costo) || !leerDouble("Tiempo (dias): ", tiempo)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (costo < 0 || tiempo < 0) {
                cout << "Error: no se permiten valores negativos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else if (modificarArista(&grafo, id, origen, destino, tipo, costo, tiempo, activa)) {
                cout << "Arista modificada." << endl;
            } else {
                cout << "Error: no se pudo modificar la arista." << endl;
            }
        }

        if (opArista != 0) pausar();
    } while (opArista != 0);
}

void menuApi() {
    int op;
    const string urlBase = "https://galaxias-mock-api.onrender.com/";
    const string urlGrafo = urlBase + "grafo";
    do {
        cout << "" << endl;
        cout << "=== API ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Ping a la API" << endl;
        cout << "2. Cargar grafo desde la API" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 2);

        if (op == 1) {
            if (pingApi(urlBase)) {
                cout << "Ping exitoso." << endl;
            } else {
                cout << "Ping fallido." << endl;
            }
        } else if (op == 2) {
            if (cargarGrafoDesdeUrl(urlGrafo, &grafo)) {
                cout << "Grafo cargado." << endl;
            } else {
                cout << "Error cargando el grafo." << endl;
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

void menuMantenimiento() {
    int op;
    do {
        cout << "" << endl;
        cout << "=== Mantenimiento ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Limpiar grafo" << endl;
        cout << "2. Gestion de nodos" << endl;
        cout << "3. Gestion de aristas" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 3);

        if (op == 1) {
            limpiarGrafo(&grafo);
            cout << "Grafo limpiado." << endl;
        } else if (op == 2) {
            menuNodos();
        } else if (op == 3) {
            menuAristas();
        }

        if (op != 0) pausar();
    } while (op != 0);
}


void menuPrincipal() {
    int op;
    do {
        cout << "=================================" << endl;
        cout << "░█▀▀░█▀█░█░░░█▀█░█░█░▀█▀░█▀█░█▀▀" << endl;
        cout << "░█░█░█▀█░█░░░█▀█░▄▀▄░░█░░█▀█░▀▀█" << endl;
        cout << "░▀▀▀░▀░▀░▀▀▀░▀░▀░▀░▀░▀▀▀░▀░▀░▀▀▀" << endl;
        cout << "=================================" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Consultas" << endl;
        cout << "2. Reportes" << endl;
        cout << "3. API" << endl;
        cout << "4. Mantenimiento" << endl;
        cout << "0. Salir" << endl;
        op = leerOpcion(0, 4);

        if (op == 1){
            menuConsultas();
        } else if (op == 2) {
            menuReportes();
        } else if (op == 3) {
            menuApi();
        } else if (op == 4) {
            menuMantenimiento();
        }
    } while (op != 0);

    cout << "Saliendo del programa. ¡Hasta luego!" << endl;
}