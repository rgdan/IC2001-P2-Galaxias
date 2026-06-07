#include "graph.hpp"
#include "lists.hpp"
#include "systemio.hpp"

#include "json.hpp"

#include <curl/curl.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
using json = nlohmann::json;

/*
░█▀▀░█░█░█▀▄░█░░░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█░░░█░█░█▀▄░█░░░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀▀▀░▀▀▀░▀░▀░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

/// @brief Handles the chunks of data curl gets
/// @param contenido Pointer to the data received from the HTTP response
/// @param tam Size of each data element
/// @param nmemb Number of data elements
/// @param usuario Pointer to the data
/// @return Number of bytes processed
size_t escribirRespuesta(void* contenido, size_t tam, size_t nmemb, void* usuario) {
	size_t total = tam * nmemb;
	string* salida = static_cast<string*>(usuario);
	salida->append(static_cast<char*>(contenido), total);
	return total;
}

/// @brief Downloads the HTTP body from the URL and saves it in salida.
/// @param url URL to download the JSON from
/// @param salida String to store the downloaded JSON
/// @return true if the download was successful, false otherwise
bool descargarJsonDesdeUrl(const string& url, string& salida) {
	CURL* curl = curl_easy_init();
	if (!curl) {
		return false;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url.c_str()); // link
	curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L); // follow redirects
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, escribirRespuesta); // use the function to process data
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &salida); // pass arg to the res function

	CURLcode res = curl_easy_perform(curl); // the call

	long httpCode = 0;

	// if the thing went through, get the http code
	if (res == CURLE_OK) {
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
	}
	curl_easy_cleanup(curl); // closes conection

	return res == CURLE_OK && httpCode >= 200 && httpCode < 300;
}

// Hace un ping sencillo a la API para “despertarla”.
bool pingApi(const string& url) {
	CURL* curl = curl_easy_init();
	if (!curl) {
		return false;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

	CURLcode res = curl_easy_perform(curl);
	long httpCode = 0;
	if (res == CURLE_OK) {
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
	}
	curl_easy_cleanup(curl);

	return res == CURLE_OK && httpCode >= 200 && httpCode < 300;
}

/*
░▀▀█░█▀▀░█▀█░█▀█░░░█▀█░█▀█░█▀▄░█▀▀░▀█▀░█▀█░█▀▀░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░░░█░▀▀█░█░█░█░█░░░█▀▀░█▀█░█▀▄░▀▀█░░█░░█░█░█░█░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀▀░░▀▀▀░▀▀▀░▀░▀░░░▀░░░▀░▀░▀░▀░▀▀▀░▀▀▀░▀░▀░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

/// @brief Carga el grafo desde un texto JSON
/// @param jsonTexto Texto JSON con la estructura del grafo
/// @param g Grafo donde se cargará la información
/// @return true si se cargó correctamente, false en caso de error
bool cargarGrafoDesdeJson(const string& jsonTexto, Grafo* g) {
    // intentar parsear el JSON y cargar el grafo, si hay cualquier error retornamos false
	try {
        // parseamos el JSON
		json j = json::parse(jsonTexto); 

        // validamos que tenga las partes necesarias
		if (!j.contains("nodos") || !j["nodos"].is_array()) {
			return false;
		}
		if (!j.contains("aristas") || !j["aristas"].is_array()) {
			return false;
		}

        // iteramos sobre los nodos y aristas del JSON para agregarlos al grafo
		for (const auto& item : j["nodos"]) {
			agregarNodo(g, item.at("id").get<string>(), item.at("codigo").get<string>(), item.at("nombre").get<string>(), item.at("tipo").get<string>(), item.at("x").get<double>(), item.at("y").get<double>(), item.at("z").get<double>(), item.at("descripcion").get<string>());
		}

		for (const auto& item : j["aristas"]) {
			agregarArista(g, item.at("id").get<string>(), item.at("origen_id").get<string>(), item.at("destino_id").get<string>(), item.at("tipo").get<string>(), item.at("costo").get<double>(), item.at("tiempo_dias").get<double>(), item.at("activa").get<bool>());
		}
	} catch (const exception&) {
		return false;
	}

	return true;
}

/// @brief Carga el grafo desde una URL que devuelve un JSON con la estructura esperada
/// @param url URL de donde descargar el JSON del grafo
/// @param g Grafo donde se cargará la información descargada
/// @return true si se cargó correctamente, false en caso de error
bool cargarGrafoDesdeUrl(const string& url, Grafo* g) {
    // si el grafo ya tiene datos, no lo cargamos para evitar sobreescribir
	if (!g) {
		return false;
	}

    // variable para almacenar el JSON descargado
	string jsonTexto;

    // si no se pudo descargar el JSON, retornamos false
	if (!descargarJsonDesdeUrl(url, jsonTexto)) {
		return false;
	}

    // intentar cargar el el grafo desde el json
	return cargarGrafoDesdeJson(jsonTexto, g);
}

/// @brief Carga las naves desde un texto JSON
/// @param jsonTexto Texto JSON con el arreglo de naves
/// @param head Puntero al inicio de la lista de naves
/// @return true si se cargó correctamente, false en caso de error
bool cargarNavesDesdeJson(const string& jsonTexto, Nave*& head) {
	if (head) {
		return false;
	}

	try {
		json j = json::parse(jsonTexto);
		if (!j.is_array()) {
			return false;
		}

		for (const auto& item : j) {
			if (!agregarNave(head, item.at("id").get<string>(), item.at("codigo").get<string>(), item.at("nombre").get<string>(), item.at("capacidad").get<int>(), item.at("velocidad_max").get<int>(), item.at("activa").get<bool>())) {
				return false;
			}
		}
	} catch (const exception&) {
		return false;
	}

	return true;
}

/// @brief Carga las naves desde una URL que devuelve un JSON con el arreglo de naves
/// @param url URL de donde descargar el JSON
/// @param head Puntero al inicio de la lista de naves
/// @return true si se cargó correctamente, false en caso de error
bool cargarNavesDesdeUrl(const string& url, Nave*& head) {
	string jsonTexto;
	if (!descargarJsonDesdeUrl(url, jsonTexto)) {
		return false;
	}

	return cargarNavesDesdeJson(jsonTexto, head);
}

/// @brief Carga el historial de viajes desde un texto JSON
/// @param jsonTexto Texto JSON con el arreglo de viajes
/// @param head Puntero al inicio de la lista de naves
/// @return true si se cargó correctamente, false en caso de error
bool cargarHistorialDesdeJson(const string& jsonTexto, Nave* head) {
	if (!head) {
		return false;
	}

	try {
		json j = json::parse(jsonTexto);
		if (!j.is_array()) {
			return false;
		}

		for (const auto& item : j) {
			if (!agregarViaje(head, item.at("id").get<string>(), item.at("nave_id").get<string>(), item.at("ruta_id").get<string>(), item.at("fecha").get<string>(), item.at("costo_real").get<double>(), item.at("exitoso").get<bool>(), item.at("nave_nombre").get<string>(), item.at("origen_nombre").get<string>(), item.at("destino_nombre").get<string>())) {
				return false;
			}
		}
	} catch (const exception&) {
		return false;
	}

	return true;
}

/// @brief Carga el historial de viajes desde una URL que devuelve un JSON con el arreglo de viajes
/// @param url URL de donde descargar el JSON
/// @param head Puntero al inicio de la lista de naves
/// @return true si se cargó correctamente, false en caso de error
bool cargarHistorialDesdeUrl(const string& url, Nave* head) {
	string jsonTexto;
	if (!descargarJsonDesdeUrl(url, jsonTexto)) {
		return false;
	}

	return cargarHistorialDesdeJson(jsonTexto, head);
}

/// @brief Takes the JSON from the api and load the kruskal artistas
/// @param jsonTexto Json text
/// @param head head of the kruskal artistas list
/// @return In case theres an error it returns false, true otherwise
bool cargarKruskalDesdeJson(const string& jsonTexto, Arista*& head) {
	if (head) {
		return false;
	}

	try {
		json j = json::parse(jsonTexto);
		if (!j.is_object() || !j.contains("aristas") || !j["aristas"].is_array()) {
			return false;
		}

		for (const auto& item : j["aristas"]) {
			if (!agregarAristaKruskal(head, item.at("id").get<string>(), item.at("origen_id").get<string>(), item.at("destino_id").get<string>(), item.at("tipo").get<string>(), item.at("costo").get<double>(), item.at("tiempo_dias").get<double>(), item.at("activa").get<bool>())) {
				return false;
			}
		}
	} catch (const exception&) {
		return false;
	}

	return true;
}

/// @brief function to pull down the json from the api for krusla
/// @param url url to yoink from
/// @param head head of list
/// @return true if it works, false if it fails
bool cargarKruskalDesdeUrl(const string& url, Arista*& head) {
	string jsonTexto;
	if (!descargarJsonDesdeUrl(url, jsonTexto)) {
		return false;
	}

	return cargarKruskalDesdeJson(jsonTexto, head);
}

/// @brief saves the kruskal tree to a txt file
/// @param resultado 
/// @param costoTotal 
/// @param nombreArchivo 
/// @return true if it works, false if it fails
bool guardarResultadoKruskalTxt(const vector<Arista*>& resultado, double costoTotal, const string& nombreArchivo) {
	ofstream archivo(nombreArchivo);
	if (!archivo.is_open()) {
		return false;
	}

	archivo << "Aristas del arbol resultante (Kruskal aleatorio):\n";
	for (Arista* arista : resultado) {
		archivo << arista->origen_id << " --> " << arista->destino_id << "  costo: " << arista->costo << "  tiempo: " << arista->tiempo_dias << " dias"<< "  [" << arista->tipo << "]\n";
	}
	archivo << "Costo total: " << costoTotal << "\n";
	return true;
}

/// @brief Takes list of galaxias with the ammount of their aristas and saves it to txt
/// @param galaxiasConectividad 
/// @param nombreArchivo 
/// @return true if it works, false if it fails
bool guardarGalaxiasConectividadTxt(const vector<pair<string, int>>& galaxiasConectividad, const string& nombreArchivo) {
	ofstream archivo(nombreArchivo);
	if (!archivo.is_open()) {
		return false;
	}

	archivo << "Galaxias con mayor conectividad:\n";
	for (const auto& galaxia : galaxiasConectividad) {
		archivo << galaxia.first << " - aristas: " << galaxia.second << "\n";
	}

	return true;
}

