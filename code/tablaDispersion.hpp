#ifndef _TABLADISPERSION__HPP
#define _TABLADISPERSION__HPP

#include "pagina.hpp"
#include <iostream>
#include <list>
using namespace std;

// Dispersión abierta tamaño variable

class TablaHash{
	private:
		int B;										// Número de cubetas
		int nElem;									// Número de páginas almacenadas
		list<Pagina*> *T;							// Dispersión abierta con tamaño variable. T es un array de listas de tipo página
		unsigned int fDispersion(string k);			// Donde k es la clave
		void reestructurar ();

	public:
		// CONSTRUCTOR
		TablaHash();
		
		// DESTRUCTOR
		~TablaHash();
		
		//MÉTODOS
		//Pagina* insertar (Pagina * nueva);
		Pagina* insertar (Pagina nueva);
		
		Pagina* consultar (string url);
		
		int numElem (void) {
			return nElem;
		}
};

#endif
