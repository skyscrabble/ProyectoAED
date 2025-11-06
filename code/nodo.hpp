#ifndef _NODO_HPP
#define _NODO_HPP
#include <iostream>
#include <list>
#include "pagina.hpp"

using namespace std;

class Nodo{
	private:
		Nodo *hijoIzquierdo;
		Nodo *hijoDerecho;
		list<Pagina*> listaRef;
		string palabra;
		int altura;
		
	public:
		Nodo (string s){
			palabra = s;
			hijoIzquierdo = nullptr;
			hijoDerecho = nullptr;
			altura = 0;
		}
		
		~Nodo (){
			delete hijoIzquierdo;
			delete hijoDerecho;
			// La lista no se destruye porque tiene su propio destructor implícito
		}
		
		string getPalabra (){
			return palabra;
		}
		
		int getAltura(){
			return altura;
		}
		
		void setAltura(int nAltura){
			altura = nAltura;
		}
		
		Nodo *&getHijoIzquierdo(){
			return hijoIzquierdo;
		}
		
		Nodo *&getHijoDerecho(){
			return hijoDerecho;
		}
		
		void setHijoIzquierdo(Nodo *&pnodo){
			hijoIzquierdo = pnodo;
		}
		
		void setHijoDerecho(Nodo *&pnodo){
			hijoDerecho = pnodo;
		}
		
		void insertarPagina(Pagina *pagina);
		
		list<Pagina*> getListaRef(){
			return listaRef;
		}
		
};


#endif
