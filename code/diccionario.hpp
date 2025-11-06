#ifndef _DICCIONARIO_HPP
#define _DICCIONARIO_HPP

#include "pagina.hpp"
#include "tablaDispersion.hpp"
#include "arbol.hpp"
#include <iostream>
#include <list>
using namespace std;

class DicPaginas{
	private:
		TablaHash tabla;
		Arbol arbol;
	public:

		
		// MÉTODOS
		//Pagina* insertar(Pagina * nueva){
		Pagina* insertar(Pagina nueva){
			return tabla.insertar(nueva);
		}
		Pagina* consultar(string url){
			return tabla.consultar(url);
		}
		int numElem(void){
			return tabla.numElem();
		}
		
		void insertarPalabra(string pal, Pagina* pp){
			arbol.insertar(pal, pp);
		}
		
		list<Pagina*> buscarPalabra(string palabra){
			return arbol.buscar(palabra);
		}
};


#endif
