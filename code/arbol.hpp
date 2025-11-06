#ifndef _ARBOL_HPP
#define _ARBOL_HPP
#include <iostream>
#include "pagina.hpp"
#include "nodo.hpp"

using namespace std;

class Arbol{
	private:
		int nElem;
		Nodo *raiz;
		void insertar_priv(string pa, Pagina *pp, Nodo *&pnodo);
		list<Pagina*> buscar_priv(string palabra, Nodo *pnodo);
		//int getAlturaArbol(Nodo *pnodo);
		static int getAlturaArbol(Nodo *pnodo);
		//int maximaAltura(int izq, int der);
		static int maximaAltura(int izq, int der);
		void RSI(Nodo *&A);
		void RSD(Nodo *&A);
		void RDI(Nodo *&A);
		void RDD(Nodo *&A);
	public:
		Arbol (){
			raiz = nullptr;
			nElem = 0;
		}
		~Arbol (){
			delete raiz;
		}
		void insertar (string palabra, Pagina *pag);
		list<Pagina*> buscar(string palabra);
		int numElem (void) {return nElem;}
};

#endif
