#ifndef CONSULTAS_HPP
#define CONSULTAS_HPP

#include "graph.hpp"
#include "lists.hpp"

void consulta_rutasPosiblesDesdeGalaxia(Grafo* g);
void consulta_rutaMenorCostoEntreGalaxias(Grafo* g);
void consulta_arbolKruskal(Grafo* g);
void consulta_historialViajesPorNave(Nave* head);


#endif