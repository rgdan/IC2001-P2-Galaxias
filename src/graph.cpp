#include "graph.hpp"
#include <iostream>

/// @brief Busca un nodo en el grafo por su ID
/// @param g El grafo donde buscar
/// @param id El ID del nodo a buscar
/// @return El nodo encontrado o nullptr si no existe
Nodo* buscarNodo(Grafo* g, string id) {

    //iterate through till it finds the node with a matching id
    for (auto n : g->nodos) {
        if (n->id == id) {
            return n;
        }
    }
    return nullptr;
}

/// @brief Verifica si existe una arista con el ID dado
/// @param g El grafo donde buscar
/// @param id El ID de la arista
/// @return true si existe, false en caso contrario
bool existeAristaId(Grafo* g, string id) {
    if (!g) {
        return false;
    }

    // check if any arista has the id
    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        while (actual) {
            if (actual->id == id) {
                return true;
            }
            actual = actual->siguiente;
        }
    }
    return false;
}

/// @brief Valida los datos de un nodo y opcionalmente verifica duplicados
/// @param g El grafo donde verificar duplicados
/// @param id El ID del nodo
/// @param codigo El codigo del nodo
/// @param nombre El nombre del nodo
/// @param tipo El tipo del nodo
/// @param x Coordenada X
/// @param y Coordenada Y
/// @param z Coordenada Z
/// @param descripcion Descripcion del nodo
/// @param validarDuplicado true para rechazar IDs repetidos
/// @return true si es valido, false en caso contrario
bool validarNodoDatos(Grafo* g, string id, string codigo, string nombre, string tipo, double x, double y, double z, string descripcion, bool validarDuplicado) {
    if (id.empty() || codigo.empty() || nombre.empty() || tipo.empty() || descripcion.empty()) {
        return false;
    }

    // cant do negative check bc theres negative cords

    // sometimes dont have to check if the id is duplicated, in modify for example
    if (validarDuplicado && buscarNodo(g, id) != nullptr) {
        return false;
    }
    return true;
}

/// @brief Valida los datos de una arista y opcionalmente verifica duplicados
/// @param g El grafo donde verificar duplicados
/// @param id El ID de la arista
/// @param origen_id ID del nodo origen
/// @param destino_id ID del nodo destino
/// @param tipo Tipo de arista
/// @param costo Costo de la arista
/// @param tiempo_dias Tiempo en dias
/// @param validarDuplicado true para rechazar IDs repetidos
/// @return true si es valido, false en caso contrario
bool validarAristaDatos(Grafo* g, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool validarDuplicado) {
    if (id.empty() || origen_id.empty() || destino_id.empty() || tipo.empty()) {
        return false;
    }
    if (costo < 0 || tiempo_dias < 0) {
        return false;
    }
    // sometimes dont have to check if the id is duplicated, in modify for example
    if (validarDuplicado && existeAristaId(g, id)) {
        return false;
    }
    return true;
}

/// @brief Agrega un nodo al grafo
/// @param g El grafo donde agregar
/// @param id El ID del nodo
/// @param codigo El codigo del nodo
/// @param nombre El nombre del nodo
/// @param tipo El tipo del nodo
/// @param x Coordenada X
/// @param y Coordenada Y
/// @param z Coordenada Z
/// @param descripcion Descripcion del nodo
bool agregarNodo(Grafo* g, string id, string codigo, string nombre, string tipo, double x, double y, double z, string descripcion) {
    if (!g) {
        return false;
    }
    if (!validarNodoDatos(g, id, codigo, nombre, tipo, x, y, z, descripcion, true)) {
        return false;
    }

    Nodo* nuevo = new Nodo;
    nuevo->id = id;
    nuevo->codigo = codigo;
    nuevo->nombre = nombre;
    nuevo->tipo = tipo;
    nuevo->x = x;
    nuevo->y = y;
    nuevo->z = z;
    nuevo->descripcion = descripcion;
    nuevo->listaAristas = nullptr;
    nuevo->visitado = false;
    g->nodos.push_back(nuevo);
    return true;
}

/// @brief Agrega una arista al grafo
/// @param g El grafo donde agregar
/// @param id El ID de la arista
/// @param origen_id ID del nodo origen
/// @param destino_id ID del nodo destino
/// @param tipo Tipo de arista
/// @param costo Costo de la arista
/// @param tiempo_dias Tiempo en dias
/// @param activa Indica si la arista esta activa
bool agregarArista(Grafo* g, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa) {
    if (!g) {
        return false;
    }
    if (!validarAristaDatos(g, id, origen_id, destino_id, tipo, costo, tiempo_dias, true)) {
        return false;
    }
    Nodo* nOrigen = buscarNodo(g, origen_id);
    Nodo* nDestino = buscarNodo(g, destino_id);

    if (!nOrigen || !nDestino) {
        return false;
    }

    Arista* nuevaArista = new Arista;
    nuevaArista->id = id;
    nuevaArista->origen_id = origen_id;
    nuevaArista->destino_id = destino_id;
    nuevaArista->tipo = tipo;
    nuevaArista->costo = costo;
    nuevaArista->tiempo_dias = tiempo_dias;
    nuevaArista->activa = activa;
    nuevaArista->siguiente = nOrigen->listaAristas;
    nOrigen->listaAristas = nuevaArista;
    return true;
}

/// @brief Elimina un nodo por ID y sus aristas asociadas
/// @param g El grafo donde eliminar
/// @param id El ID del nodo
/// @return true si se elimino, false si no existe
bool eliminarNodo(Grafo* g, string id) {
    if (!g) {
        return false;
    }

    bool eliminado = false;
    auto it = g->nodos.begin();
    while (it != g->nodos.end()) {
        if ((*it)->id == id) {
            Nodo* nodo = *it;
            // Free all outgoing edges from the node being removed.
            Arista* actual = nodo->listaAristas;
            while (actual) {
                Arista* siguiente = actual->siguiente;
                delete actual;
                actual = siguiente;
            }
            // Remove the node itself from the graph.
            delete nodo;
            it = g->nodos.erase(it);
            eliminado = true;
            break;
        }
        ++it;
    }

    if (!eliminado) {
        return false;
    }

    // Remove any remaining edges that reference the deleted node.
    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        Arista* anterior = nullptr;
        while (actual) {
            if (actual->destino_id == id || actual->origen_id == id) {
                Arista* aEliminar = actual;
                if (anterior) {
                    anterior->siguiente = actual->siguiente;
                } else {
                    nodo->listaAristas = actual->siguiente;
                }
                actual = actual->siguiente;
                delete aEliminar;
            } else {
                anterior = actual;
                actual = actual->siguiente;
            }
        }
    }

    return true;
}

/// @brief Elimina una arista por ID
/// @param g El grafo donde eliminar
/// @param id El ID de la arista
/// @return true si se elimino, false si no existe
bool eliminarArista(Grafo* g, string id) {
    if (!g) {
        return false;
    }
    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        Arista* anterior = nullptr;
        while (actual) {
            if (actual->id == id) {
                if (anterior) {
                    anterior->siguiente = actual->siguiente;
                } else {
                    nodo->listaAristas = actual->siguiente;
                }
                delete actual;
                return true;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
    }
    return false;
}

/// @brief Modifica los datos de un nodo existente (excepto su ID)
/// @param g El grafo donde modificar
/// @param id El ID del nodo a modificar
/// @return true si se modifico, false si no existe
bool modificarNodo(Grafo* g, string id, string codigo, string nombre, string tipo, double x, double y, double z, string descripcion) {
    if (!g) {
        return false;
    }
    if (!validarNodoDatos(g, id, codigo, nombre, tipo, x, y, z, descripcion, false)) {
        return false;
    }
    Nodo* nodo = buscarNodo(g, id);
    if (!nodo) {
        return false;
    }
    nodo->codigo = codigo;
    nodo->nombre = nombre;
    nodo->tipo = tipo;
    nodo->x = x;
    nodo->y = y;
    nodo->z = z;
    nodo->descripcion = descripcion;
    return true;
}

/// @brief Modifica una arista existente
/// @param g El grafo donde modificar
/// @param id El ID de la arista a modificar
/// @return true si se modifico, false si no existe o nodos invalidos
bool modificarArista(Grafo* g, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa) {
    if (!g) {
        return false;
    }
    if (!validarAristaDatos(g, id, origen_id, destino_id, tipo, costo, tiempo_dias, false)) {
        return false;
    }

    Nodo* nuevoOrigen = buscarNodo(g, origen_id);
    Nodo* nuevoDestino = buscarNodo(g, destino_id);
    if (!nuevoOrigen || !nuevoDestino) {
        return false;
    }

    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        Arista* anterior = nullptr;
        while (actual) {
            if (actual->id == id) {
                bool cambiaOrigen = (actual->origen_id != origen_id);
                if (cambiaOrigen) {
                    if (anterior) {
                        anterior->siguiente = actual->siguiente;
                    } else {
                        nodo->listaAristas = actual->siguiente;
                    }
                    actual->siguiente = nuevoOrigen->listaAristas;
                    nuevoOrigen->listaAristas = actual;
                }
                actual->origen_id = origen_id;
                actual->destino_id = destino_id;
                actual->tipo = tipo;
                actual->costo = costo;
                actual->tiempo_dias = tiempo_dias;
                actual->activa = activa;
                return true;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
    }

    return false;
}

/// @brief Imprime los nodos del grafo en consola
/// @param g El grafo a imprimir
void imprimirNodos(Grafo* g) {
    if (!g) {
        return;
    }
    for (auto nodo : g->nodos) {
        cout << "ID: " << nodo->id << " | Codigo: " << nodo->codigo << " | Nombre: " << nodo->nombre << " | Tipo: " << nodo->tipo << " | X: " << nodo->x << " | Y: " << nodo->y << " | Z: " << nodo->z << " | Descripcion: " << nodo->descripcion << endl;
    }
}

/// @brief Imprime las aristas del grafo en consola
/// @param g El grafo a imprimir
void imprimirAristas(Grafo* g) {
    if (!g) {
        return;
    }
    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        while (actual) {
            cout << "ID: " << actual->id << " | Origen: " << actual->origen_id << " | Destino: " << actual->destino_id << " | Tipo: " << actual->tipo << " | Costo: " << actual->costo << " | Tiempo: " << actual->tiempo_dias << " | Activa: " << (actual->activa ? "true" : "false") << endl;
            actual = actual->siguiente;
        }
    }
}

/// @brief Resetea el estado de visitado de todos los nodos del grafo
/// @param g El grafo donde resetear los estados
void resetVisitados(Grafo* g) {
    for (auto n : g->nodos) {
        n->visitado = false;
    }
}

/// @brief Libera nodos y aristas del grafo y lo deja vacio
/// @param g El grafo a limpiar
void limpiarGrafo(Grafo* g) {
    if (!g) {
        return;
    }

    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        while (actual) {
            Arista* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        delete nodo;
    }

    g->nodos.clear();
}

// --- KRUSKAL ---

/// @brief Verifica si existe una arista con un ID específico en la lista de aristas de Kruskal
/// @param head Puntero al inicio de la lista de aristas
/// @param id ID de la arista a buscar
/// @return true si la arista existe, false en caso contrario
static bool existeAristaKruskalId(Arista* head, string& id) {
    Arista* actual = head;
    while (actual) {
        if (actual->id == id) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

/// @brief Agrega una arista a la lista de aristas de Kruskal, validando los datos y evitando IDs duplicados
/// @param g El grafo donde agregar
/// @param id El ID de la arista
/// @param origen_id ID del nodo origen
/// @param destino_id ID del nodo destino
/// @param tipo Tipo de arista
/// @param costo Costo de la arista
/// @param tiempo_dias Tiempo en dias
/// @param activa Indica si la arista esta activa
/// @return true si la arista se agregó correctamente, false en caso contrario
bool agregarAristaKruskal(Arista*& head, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa) {
    if (id.empty() || origen_id.empty() || destino_id.empty() || tipo.empty()) {
        return false;
    }
    if (costo < 0 || tiempo_dias < 0) {
        return false;
    }
    if (existeAristaKruskalId(head, id)) {
        return false;
    }

    Arista* nueva = new Arista;
    nueva->id = id;
    nueva->origen_id = origen_id;
    nueva->destino_id = destino_id;
    nueva->tipo = tipo;
    nueva->costo = costo;
    nueva->tiempo_dias = tiempo_dias;
    nueva->activa = activa;
    nueva->siguiente = nullptr;

    if (!head) {
        head = nueva;
        return true;
    }

    Arista* actual = head;
    while (actual->siguiente) {
        actual = actual->siguiente;
    }
    actual->siguiente = nueva;
    return true;
}

/// @brief Imprime las aristas de Kruskal en consola
/// @param head 
void imprimirAristasKruskal(Arista* head) {
	if (!head) {
		cout << "No hay aristas de Kruskal cargadas." << endl;
		return;
	}

	cout << "=== Aristas Kruskal (orden API) ===" << endl;
    Arista* actual = head;
	while (actual) {
		cout << "ID: " << actual->id << endl;
		cout << "  Origen: " << actual->origen_id << endl;
		cout << "  Destino: " << actual->destino_id << endl;
		cout << "  Tipo: " << actual->tipo << endl;
		cout << "  Costo: " << actual->costo << endl;
		cout << "  Tiempo (dias): " << actual->tiempo_dias << endl;
		cout << "  Activa: " << (actual->activa ? "true" : "false") << endl;
		actual = actual->siguiente;
	}
}

/// @brief Wipe all kruskal edges
/// @param head Puntero al inicio de la lista de aristas
void limpiarAristasKruskal(Arista*& head) {
	while (head) {
		Arista* eliminar = head;
		head = head->siguiente;
		delete eliminar;
	}
}
