#include "lists.hpp"
#include <iostream>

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

/*
░█░█░▀█▀░█▀█░▀▀█░█▀▀░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░▀▄▀░░█░░█▀█░░░█░█▀▀░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░░▀░░▀▀▀░▀░▀░▀▀░░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/
