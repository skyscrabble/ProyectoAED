#include <iostream>
#include "nodo.hpp"
#include "pagina.hpp"
using namespace std;

// Con insert, se inserta el elemento antes de la posición del iterador, y simplificamos condiciones
// No hace falta actualizar relevancia, trabajamos con punteros, si se actualizan en la tabla de dispersión también se actualizarán en el árbol

void Nodo::insertarPagina(Pagina *pagina) {
    auto it = listaRef.begin();

    // Iterar hasta encontrar una posición donde insertar
    while (it != listaRef.end() && 
          ((*it)->getRelevancia() > pagina->getRelevancia() || 
          ((*it)->getRelevancia() == pagina->getRelevancia() && (*it)->getURL() < pagina->getURL()))) {
        it++;
    }

    // Insertar solo si no existe ya una página con la misma URL
    if (it == listaRef.end() || (*it)->getURL() != pagina->getURL()) {
        listaRef.insert(it, pagina);
    }
}

