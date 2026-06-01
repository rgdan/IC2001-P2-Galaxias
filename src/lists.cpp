#include "lists.hpp"
#include <iostream>

/*
░█░█░▀█▀░█▀█░▀▀█░█▀▀░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░▀▄▀░░█░░█▀█░░░█░█▀▀░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░░▀░░▀▀▀░▀░▀░▀▀░░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

/// @brief Busca un viaje en la lista de naves
/// @param head Puntero al inicio de la lista de naves
/// @param id ID del viaje a buscar
/// @return Puntero al viaje encontrado, nullptr si no se encuentra
Viaje* buscarViaje(Nave* head, string id) {
    if (head == nullptr || id.empty()) {
        return nullptr;
    }

    Nave* actualNave = head;
    while (actualNave != nullptr) {
        Viaje* actualViaje = actualNave->viajes;
        while (actualViaje != nullptr) {
            if (actualViaje->id == id) {
                return actualViaje;
            }
            actualViaje = actualViaje->siguiente;
        }
        actualNave = actualNave->siguiente;
    }
    return nullptr;
}

/// @brief Valida los datos de un viaje
/// @param head Puntero al inicio de la lista de naves
/// @param id ID del viaje
/// @param nave_id ID de la nave
/// @param ruta_id ID de la ruta
/// @param fecha Fecha del viaje
/// @param costo_real Costo real del viaje
/// @param exitoso Estado de éxito del viaje
/// @param nave_nombre Nombre de la nave
/// @param origen_nombre Nombre del origen
/// @param destino_nombre Nombre del destino
/// @param validarDuplicado Bandera para validar duplicados
/// @return true si los datos son válidos, false en caso contrario
bool validateDataViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre, bool validarDuplicado) {
    if (id.empty() || nave_id.empty() || ruta_id.empty() || fecha.empty() || nave_nombre.empty() || origen_nombre.empty() || destino_nombre.empty()) {
        return false;
    }

    if (costo_real < 0) {
        return false;
    }

    if (validarDuplicado && buscarViaje(head, id) != nullptr) {
        return false;
    }

    return true;
}

/// @brief Agrega un nuevo viaje a una nave
/// @param head Puntero al inicio de la lista de naves
/// @param id ID del viaje
/// @param nave_id ID de la nave
/// @param ruta_id ID de la ruta
/// @param fecha Fecha del viaje
/// @param costo_real Costo real del viaje
/// @param exitoso Estado de éxito del viaje
/// @param nave_nombre Nombre de la nave
/// @param origen_nombre Nombre del origen
/// @param destino_nombre Nombre del destino
/// @return true si el viaje se agregó correctamente, false en caso de datos inválidos
bool agregarViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre) {
    if (!validateDataViaje(head, id, nave_id, ruta_id, fecha, costo_real, exitoso, nave_nombre, origen_nombre, destino_nombre, true)) {
        return false;
    }

    Nave* nave = buscarNave(head, nave_id);

    if (!nave) {
        return false;
    }

    Viaje* nuevoViaje = new Viaje(id, nave_id, ruta_id, fecha, costo_real, exitoso, nave_nombre, origen_nombre, destino_nombre);
    nuevoViaje->siguiente = nave->viajes;
    nave->viajes = nuevoViaje;
    return true;
}

/// @brief Elimina un viaje de la lista de naves
/// @param head Puntero al inicio de la lista de naves
/// @param id ID del viaje a eliminar
/// @return true si el viaje se eliminó correctamente, false en caso contrario
bool eliminarViaje(Nave* head, string id) {
    if (head == nullptr || id.empty()) {
        return false;
    }

    Nave* actualNave = head;
    while (actualNave != nullptr) {
        Viaje* actualViaje = actualNave->viajes;
        Viaje* anteriorViaje = nullptr;
        while (actualViaje != nullptr) {
            if (actualViaje->id == id) {
                if (anteriorViaje) {
                    anteriorViaje->siguiente = actualViaje->siguiente;
                } else {
                    actualNave->viajes = actualViaje->siguiente;
                }
                delete actualViaje;
                return true;
            }
            anteriorViaje = actualViaje;
            actualViaje = actualViaje->siguiente;
        }
        actualNave = actualNave->siguiente;
    }
    return false;
}

/// @brief Modifica los datos de un viaje existente
/// @param head Puntero al inicio de la lista de naves
/// @param id ID del viaje a modificar
/// @param nave_id ID de la nave
/// @param ruta_id ID de la ruta
/// @param fecha Fecha del viaje
/// @param costo_real Costo real del viaje
/// @return true si el viaje se modificó correctamente, false en caso de datos inválidos
bool modificarViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre) {
    if (!validateDataViaje(head, id, nave_id, ruta_id, fecha, costo_real, exitoso, nave_nombre, origen_nombre, destino_nombre, false)) {
        return false;
    }

    Viaje* viaje = buscarViaje(head, id);

    if (!viaje) {
        return false;
    }

    viaje->nave_id = nave_id;
    viaje->ruta_id = ruta_id;
    viaje->fecha = fecha;
    viaje->costo_real = costo_real;
    viaje->exitoso = exitoso;
    viaje->nave_nombre = nave_nombre;
    viaje->origen_nombre = origen_nombre;
    viaje->destino_nombre = destino_nombre;
    return true;
}

/// @brief Imprime los viajes de una nave específica
/// @param head Puntero al inicio de la lista de naves
/// @param nave_id ID de la nave cuyos viajes se imprimirán
void imprimirViaje(Nave* head, string nave_id) {
    if (head == nullptr || nave_id.empty()) {
        return;
    }

    Nave* nave = buscarNave(head, nave_id);
    if (!nave) {
        return;
    }

    Viaje* actual = nave->viajes;
    while (actual != nullptr) {
        cout << "ID: " << actual->id << " | Nave ID: " << actual->nave_id << " | Ruta ID: " << actual->ruta_id << " | Fecha: " << actual->fecha << " | Costo Real: " << actual->costo_real << " | Exitoso: " << (actual->exitoso ? "true" : "false") << " | Nave Nombre: " << actual->nave_nombre << " | Origen Nombre: " << actual->origen_nombre << " | Destino Nombre: " << actual->destino_nombre << endl;
        actual = actual->siguiente;
    }
}

/// @brief Imprime todos los viajes de todas las naves
/// @param head Puntero al inicio de la lista de naves
void imprimirViajes(Nave* head) {
    if (!head) {
        return;
    }
    Nave* actualNave = head;
    while (actualNave) {
        Viaje* actualViaje = actualNave->viajes;
        while (actualViaje) {
            cout << "ID: " << actualViaje->id << " | Nave ID: " << actualViaje->nave_id << " | Ruta ID: " << actualViaje->ruta_id << " | Fecha: " << actualViaje->fecha << " | Costo Real: " << actualViaje->costo_real << " | Exitoso: " << (actualViaje->exitoso ? "true" : "false") << " | Nave Nombre: " << actualViaje->nave_nombre << " | Origen Nombre: " << actualViaje->origen_nombre << " | Destino Nombre: " << actualViaje->destino_nombre << endl;
            actualViaje = actualViaje->siguiente;
        }
        actualNave = actualNave->siguiente;
    }
}

/// @brief Elimina todos los viajes de una nave
/// @param nave 
bool eliminarViajesDeNave(Nave* nave) {
    if (!nave) {
        return false;
    }
    Viaje* actual = nave->viajes;
    while (actual) {
        Viaje* siguiente = actual->siguiente;
        delete actual;
        actual = siguiente;
    }
    nave->viajes = nullptr;
    return true;
}

/*
░█▀█░█▀█░█░█░█▀▀░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█░█░█▀█░▀▄▀░█▀▀░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀░▀░▀░▀░░▀░░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

/// @brief Busca una nave en la lista por su ID
/// @param head Puntero al inicio de la lista de naves
/// @param id ID de la nave a buscar
/// @return Puntero a la nave encontrada o nullptr si no se encuentra
Nave* buscarNave(Nave* head, string id) {

    if (head == nullptr || id.empty()) {
        return nullptr;
    }

    Nave* actual = head;
    while (actual != nullptr) {
        if (actual->id == id) {
            return actual;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

/// @brief Valida los datos de una nueva nave
/// @param head Puntero al inicio de la lista de naves
/// @param id ID de la nueva nave
/// @param codigo Código de la nueva nave
/// @param nombre Nombre de la nueva nave
/// @param capacidad Capacidad de la nueva nave
/// @param velocidad_maxima Velocidad máxima de la nueva nave
/// @param activa Estado de actividad de la nueva nave
/// @param validarDuplicado true para rechazar IDs repetidos
/// @return true si los datos son válidos, false en caso contrario
bool validarNaveDatos(Nave* head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa, bool validarDuplicado) {
    if (id.empty() || codigo.empty() || nombre.empty()) {
        return false;
    }

    if (capacidad < 0 || velocidad_maxima < 0) {
        return false;
    }

    if (validarDuplicado && buscarNave(head, id) != nullptr) {
        return false;
    }

    return true;
}

/// @brief Agrega una nueva nave a la lista
/// @param head Puntero al inicio de la lista de naves
/// @param id ID de la nueva nave
/// @param codigo Código de la nueva nave
/// @param nombre Nombre de la nueva nave
/// @param capacidad Capacidad de la nueva nave
/// @param velocidad_maxima Velocidad máxima de la nueva nave
/// @param activa Estado de actividad de la nueva nave
/// @return true si la nave se agregó correctamente, false en caso de datos inválidos
bool agregarNave(Nave*& head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa) {
    if (!validarNaveDatos(head, id, codigo, nombre, capacidad, velocidad_maxima, activa, true)) {
        return false;
    }
    Nave* nuevaNave = new Nave(id, codigo, nombre, capacidad, velocidad_maxima, activa);
    nuevaNave->siguiente = head;
    head = nuevaNave;
    return true;
}

/// @brief Elimina una nave de la lista
/// @param head Puntero al inicio de la lista de naves
/// @param id ID de la nave a eliminar
/// @return true si la nave se eliminó correctamente, false en caso contrario
bool eliminarNave(Nave*& head, string id) {
    if (!head || id.empty()) {
        return false;
    }
    Nave* actual = head;
    Nave* anterior = nullptr;

    // buscamos la nave a eliminar
    while (actual->siguiente != nullptr) {
        if (actual->id == id) {
            if (anterior) {
                anterior->siguiente = actual->siguiente;
            } else {
                head = actual->siguiente;
            }
            eliminarViajesDeNave(actual);
            delete actual;
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }

    // verificamos el último nodo
    if (actual->id == id) {
        if (anterior) {
            anterior->siguiente = nullptr;
        } else {
            head = nullptr;
        }
        eliminarViajesDeNave(actual);
        delete actual;
        return true;
    }

    // no se encontró la nave
    return false;
}

/// @brief Modifica los datos de una nave en la lista
/// @param head Puntero al inicio de la lista de naves
/// @param id ID de la nave a modificar
/// @param codigo Nuevo código de la nave
/// @param nombre Nuevo nombre de la nave
/// @param capacidad Nueva capacidad de la nave
/// @param velocidad_maxima Nueva velocidad máxima de la nave
/// @param activa Nuevo estado de actividad de la nave
/// @return true si la nave se modificó correctamente, false en caso contrario
bool modificarNave(Nave* head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa) {
    if (!head) {
        return false;
    }

    if (!validarNaveDatos(head, id, codigo, nombre, capacidad, velocidad_maxima, activa, false)) {
        return false;
    }

    Nave* actual = head;

    while (actual->siguiente != nullptr) {
        if (actual->id == id) {
            actual->codigo = codigo;
            actual->nombre = nombre;
            actual->capacidad = capacidad;
            actual->velocidad_maxima = velocidad_maxima;
            actual->activa = activa;
            return true;
        }
        actual = actual->siguiente;
    }

    if (actual->id == id) {
        actual->codigo = codigo;
        actual->nombre = nombre;
        actual->capacidad = capacidad;
        actual->velocidad_maxima = velocidad_maxima;
        actual->activa = activa;
        return true;
    }

    return false;

}

/// @brief Imprime las naves a consola
/// @param head Puntero al inicio de la lista de naves
void imprimirNaves(Nave* head) {
    if (!head) {
        cout << "No hay naves para mostrar." << endl;
        return;
    }
    Nave* actual = head;
    while (actual) {
        cout << "ID: " << actual->id << " | Codigo: " << actual->codigo << " | Nombre: " << actual->nombre << " | Capacidad: " << actual->capacidad << " | Velocidad Maxima: " << actual->velocidad_maxima << " | Activa: " << (actual->activa ? "Si" : "No") << endl;
        actual = actual->siguiente;
    }
}

/// @brief Elimina todas las naves de la lista
/// @param head Puntero al inicio de la lista de naves
void eliminarTodasLasNaves(Nave*& head) {
    Nave* actual = head;
    while (actual) {
        Nave* siguiente = actual->siguiente;
        eliminarViajesDeNave(actual);
        delete actual;
        actual = siguiente;
    }
    head = nullptr;
}