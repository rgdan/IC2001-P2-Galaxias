#include "graph.hpp"
#include "systemio.hpp"

#include "json.hpp"

#include <curl/curl.h>
#include <string>

using namespace std;
using json = nlohmann::json;

/*
░█▀▀░█░█░█▀▄░█░░░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█░░░█░█░█▀▄░█░░░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀▀▀░▀▀▀░▀░▀░▀▀▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

// Acumula la respuesta HTTP en un string.
size_t escribirRespuesta(void* contenido, size_t tam, size_t nmemb, void* usuario) {
	size_t total = tam * nmemb;
	string* salida = static_cast<string*>(usuario);
	salida->append(static_cast<char*>(contenido), total);
	return total;
}

// Descarga el cuerpo HTTP de la URL y lo guarda en salida.
bool descargarJsonDesdeUrl(const string& url, string& salida) {
	CURL* curl = curl_easy_init();
	if (!curl) {
		return false;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, escribirRespuesta);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &salida);

	CURLcode res = curl_easy_perform(curl);
	long httpCode = 0;
	if (res == CURLE_OK) {
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
	}
	curl_easy_cleanup(curl);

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
░█▀▀░▀█▀░█░░░█▀▀░█▀▀░█░█░█▀▀░▀█▀░█▀▀░█▄█░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█▀▀░░█░░█░░░█▀▀░▀▀█░░█░░▀▀█░░█░░█▀▀░█░█░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀░░░▀▀▀░▀▀▀░▀▀▀░▀▀▀░░▀░░▀▀▀░░▀░░▀▀▀░▀░▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀
*/

// CODE FOR CREATING FILES AND STUFF, WILL BE USED FOR REPORTES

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
