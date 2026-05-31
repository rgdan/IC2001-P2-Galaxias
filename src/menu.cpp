#include "menu.hpp"

#include "graph.hpp"
#include "systemio.hpp"

#include <iostream>
#include <limits>

using namespace std;

static Grafo grafo;

// MISMO CODIGO DEL PROYECTO DE CLASH ROYALE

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
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 1);

        if (op == 1) {
            limpiarGrafo(&grafo);
            cout << "Grafo limpiado." << endl;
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