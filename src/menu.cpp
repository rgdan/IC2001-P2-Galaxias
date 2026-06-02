#include "menu.hpp"

#include "graph.hpp"
#include "lists.hpp"

#include "systemio.hpp"
#include "utils.hpp"

#include "consultas.hpp"
#include "reportes.hpp"

#include <iostream>
#include <vector>

using namespace std;

static Grafo grafo;
static Nave* navesHead = nullptr;
static Arista* kruskalAristasHead = nullptr;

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
            consulta_rutasPosiblesDesdeGalaxia(&grafo);
        } else if (op == 2) {
            consulta_rutaMenorCostoEntreGalaxias(&grafo);
        } else if (op == 3) {
            if (!kruskalAristasHead) {
                cout << "No hay aristas Kruskal cargadas." << endl;
            } else {

                vector<Arista*> aristasKruskal;

                for (Arista* actual = kruskalAristasHead; actual; actual = actual->siguiente) {
                    aristasKruskal.push_back(actual);
                }
                
                kruskalAleatorio(aristasKruskal, 0);
            }
        } else if (op == 4) {
            consulta_historialViajesPorNave(navesHead);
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
            if (!kruskalAristasHead) {
                cout << "No hay aristas Kruskal cargadas." << endl;
            } else {
                // the kruskal thing works with a vector of aristas so we change the list to a vector
                vector<Arista*> aristasKruskal;

                for (Arista* actual = kruskalAristasHead; actual; actual = actual->siguiente) {
                    aristasKruskal.push_back(actual);
                }

                kruskalAleatorio(aristasKruskal, 1);

                cout << "Reporte Kruskal generado en kruskal.txt." << endl;
            }
        } else if (op == 3) {
            if (!kruskalAristasHead) {
                cout << "No hay aristas Kruskal cargadas." << endl;
            } else {
                vector<Arista*> aristasKruskal;

                for (Arista* actual = kruskalAristasHead; actual; actual = actual->siguiente) {
                    aristasKruskal.push_back(actual);
                }

                reporte_cantidadRutasCalculadas(aristasKruskal);
            }
        } else if (op == 4) {
            reporte_galaxiasMayorConectividad(&grafo);
        } else if (op == 5) {
            if (!kruskalAristasHead) {
                cout << "No hay aristas Kruskal cargadas." << endl;
            } else {
                vector<Arista*> aristasKruskal;

                for (Arista* actual = kruskalAristasHead; actual; actual = actual->siguiente) {
                    aristasKruskal.push_back(actual);
                }

                reporte_comparacionRutasOriginalesOptimizada(&grafo, aristasKruskal);
            }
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

            if (!leerDouble("X: ", x) || !leerDouble("Y: ", y) || !leerDouble("Z: ", z)) {
                cout << "Error: coordenadas invalidas." << endl;
            } else if (agregarNodo(&grafo, id, codigo, nombre, tipo, x, y, z, descripcion)) {
                cout << "Nodo agregado." << endl;
            } else {
                cout << "Error: datos invalidos o ID duplicado." << endl;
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

            if (!leerDouble("X: ", x) || !leerDouble("Y: ", y) || !leerDouble("Z: ", z)) {
                cout << "Error: coordenadas invalidas." << endl;
            } else if (modificarNodo(&grafo, id, codigo, nombre, tipo, x, y, z, descripcion)) {
                cout << "Nodo modificado." << endl;
            } else {
                cout << "Error: datos invalidos o nodo no existe." << endl;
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

            if (!leerDouble("Costo: ", costo) || !leerDouble("Tiempo (dias): ", tiempo)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else if (agregarArista(&grafo, id, origen, destino, tipo, costo, tiempo, activa)) {
                cout << "Arista agregada." << endl;
            } else {
                cout << "Error: datos invalidos o ID duplicado." << endl;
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

            if (!leerDouble("Costo: ", costo) || !leerDouble("Tiempo (dias): ", tiempo)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else if (modificarArista(&grafo, id, origen, destino, tipo, costo, tiempo, activa)) {
                cout << "Arista modificada." << endl;
            } else {
                cout << "Error: datos invalidos o arista no existe." << endl;
            }
        }

        if (opArista != 0) pausar();
    } while (opArista != 0);
}

void menuApiKruskal(const string& urlKruskal) {
    int op;
    do {
        cout << "" << endl;
        cout << "=== API Kruskal ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Cargar aristas Kruskal desde la API" << endl;
        cout << "2. Imprimir aristas Kruskal en memoria" << endl;
        cout << "3. Limpiar aristas Kruskal en memoria" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 3);

        if (op == 1) {
            if (cargarKruskalDesdeUrl(urlKruskal, kruskalAristasHead)) {
                cout << "Aristas Kruskal cargadas." << endl;
            } else {
                cout << "Error cargando aristas Kruskal (revise si ya estaban cargadas o si la API fallo)." << endl;
            }
        } else if (op == 2) {
            imprimirAristasKruskal(kruskalAristasHead);
        } else if (op == 3) {
            limpiarAristasKruskal(kruskalAristasHead);
            cout << "Aristas Kruskal limpiadas." << endl;
        }

        if (op != 0) pausar();
    } while (op != 0);
}

void menuApi() {
    int op;
    const string urlBase = "https://galaxias-mock-api.onrender.com/";
    const string urlGrafo = urlBase + "grafo";
    const string urlNaves = urlBase + "naves";
    const string urlHistorial = urlBase + "historial";
    const string urlKruskal = urlGrafo + "/kruskal";
    do {
        cout << "" << endl;
        cout << "=== API ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Ping a la API" << endl;
        cout << "2. Cargar grafo desde la API" << endl;
        cout << "3. Cargar naves y historial desde la API" << endl;
        cout << "4. Submenu Kruskal" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 4);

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
        } else if (op == 3) {
            if (cargarNavesDesdeUrl(urlNaves, navesHead) && cargarHistorialDesdeUrl(urlHistorial, navesHead)) {
                cout << "Naves y historial cargados." << endl;
            } else {
                cout << "Error cargando naves y historial." << endl;
            }
        } else if (op == 4) {
            menuApiKruskal(urlKruskal);
        }

        if (op != 0) pausar();
    } while (op != 0);
}

void menuMantenimientoGrafo() {
    int op;
    do {
        cout << "" << endl;
        cout << "=== Mantenimiento (Grafo) ===" << endl;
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

void menuMantenimientoNaves() {
    int op;
    do {
        cout << "" << endl;
        cout << "=== Mantenimiento (Naves e Historial) ===" << endl;
        cout << "Por favor, digite el numero de la opcion deseada." << endl;
        cout << "1. Agregar nave" << endl;
        cout << "2. Imprimir naves" << endl;
        cout << "3. Eliminar nave" << endl;
        cout << "4. Modificar nave" << endl;
        cout << "5. Agregar viaje" << endl;
        cout << "6. Imprimir viajes" << endl;
        cout << "7. Eliminar viaje" << endl;
        cout << "8. Modificar viaje" << endl;
        cout << "9. Eliminar todas las naves" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 9);

        if (op == 1) {
            string id = leerLinea("ID: ");
            string codigo = leerLinea("Codigo: ");
            string nombre = leerLinea("Nombre: ");
            int capacidad = 0;
            int velocidad_maxima = 0;
            bool activa = false;

            if (!leerInt("Capacidad: ", capacidad) || !leerInt("Velocidad maxima: ", velocidad_maxima)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else if (agregarNave(navesHead, id, codigo, nombre, capacidad, velocidad_maxima, activa)) {
                cout << "Nave agregada." << endl;
            } else {
                cout << "Error: datos invalidos o ID duplicado." << endl;
            }
        } else if (op == 2) {
            imprimirNaves(navesHead);
        } else if (op == 3) {
            string id = leerLinea("ID: ");
            if (id.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (eliminarNave(navesHead, id)) {
                cout << "Nave eliminada." << endl;
            } else {
                cout << "Error: la nave no existe." << endl;
            }
        } else if (op == 4) {
            string id = leerLinea("ID: ");
            string codigo = leerLinea("Codigo: ");
            string nombre = leerLinea("Nombre: ");
            int capacidad = 0;
            int velocidad_maxima = 0;
            bool activa = false;

            if (!leerInt("Capacidad: ", capacidad) || !leerInt("Velocidad maxima: ", velocidad_maxima)) {
                cout << "Error: valores numericos invalidos." << endl;
            } else if (!leerBool("Activa (true/false): ", activa)) {
                cout << "Error: use true o false." << endl;
            } else if (modificarNave(navesHead, id, codigo, nombre, capacidad, velocidad_maxima, activa)) {
                cout << "Nave modificada." << endl;
            } else {
                cout << "Error: datos invalidos o nave no existe." << endl;
            }
        } else if (op == 5) {
            string id = leerLinea("ID: ");
            string nave_id = leerLinea("Nave ID: ");
            string ruta_id = leerLinea("Ruta ID: ");
            string fecha = leerLinea("Fecha: ");
            double costo_real = 0.0;
            bool exitoso = false;
            string nave_nombre = leerLinea("Nave nombre: ");
            string origen_nombre = leerLinea("Origen nombre: ");
            string destino_nombre = leerLinea("Destino nombre: ");

            if (!leerDouble("Costo real: ", costo_real)) {
                cout << "Error: costo real invalido." << endl;
            } else if (!leerBool("Exitoso (true/false): ", exitoso)) {
                cout << "Error: use true o false." << endl;
            } else if (agregarViaje(navesHead, id, nave_id, ruta_id, fecha, costo_real, exitoso, nave_nombre, origen_nombre, destino_nombre)) {
                cout << "Viaje agregado." << endl;
            } else {
                cout << "Error: datos invalidos o nave no existe." << endl;
            }
        } else if (op == 6) {
            imprimirViajes(navesHead);
        } else if (op == 7) {
            string id = leerLinea("ID: ");
            if (id.empty()) {
                cout << "Error: no se permiten campos vacios." << endl;
            } else if (eliminarViaje(navesHead, id)) {
                cout << "Viaje eliminado." << endl;
            } else {
                cout << "Error: el viaje no existe." << endl;
            }
        } else if (op == 8) {
            string id = leerLinea("ID: ");
            string nave_id = leerLinea("Nave ID: ");
            string ruta_id = leerLinea("Ruta ID: ");
            string fecha = leerLinea("Fecha: ");
            double costo_real = 0.0;
            bool exitoso = false;
            string nave_nombre = leerLinea("Nave nombre: ");
            string origen_nombre = leerLinea("Origen nombre: ");
            string destino_nombre = leerLinea("Destino nombre: ");

            if (!leerDouble("Costo real: ", costo_real)) {
                cout << "Error: costo real invalido." << endl;
            } else if (!leerBool("Exitoso (true/false): ", exitoso)) {
                cout << "Error: use true o false." << endl;
            } else if (modificarViaje(navesHead, id, nave_id, ruta_id, fecha, costo_real, exitoso, nave_nombre, origen_nombre, destino_nombre)) {
                cout << "Viaje modificado." << endl;
            } else {
                cout << "Error: datos invalidos o viaje no existe." << endl;
            }
        } else if (op == 9) {
            eliminarTodasLasNaves(navesHead);
            cout << "Todas las naves fueron eliminadas." << endl;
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
        cout << "1. Gestion de grafo (galaxias)" << endl;
        cout << "2. Gestion de naves e historial" << endl;
        cout << "0. Volver" << endl;
        op = leerOpcion(0, 2);

        if (op == 1) {
            menuMantenimientoGrafo();
        } else if (op == 2) {
            menuMantenimientoNaves();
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