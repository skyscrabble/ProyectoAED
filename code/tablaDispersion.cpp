#include <iostream>
#include "tablaDispersion.hpp"
#include "pagina.hpp"
using namespace std;

unsigned int TablaHash::fDispersion(string k){
	
	// djb2:
	
	unsigned int res = 5381;
	for (int i = 0; i < k.length(); i++){
		res = res*33;
		res = res + (unsigned char) k[i];
	}
	return (unsigned int) res % B;
	
	
	/**
	// Suma posicional:	

	unsigned int res = 0;
	for (int i = 0; i < k.length(); i++){
		res = (res * 31 + (unsigned char) k[i]);
	}
	return (unsigned int) res % B;
	**/
}


// CONSTRUCTOR
TablaHash::TablaHash(){
	
	B = 20000;							// Tamaño de cubetas inicial
	nElem = 0;							// Se inicializa la tabla vacía. El contador se actualiza cada vez que se inserte una clave
	T = new list<Pagina*>[B];			// Inicializamos el array dinámico de listas de tipo página. La tabla tiene B cubetas
}

TablaHash::~TablaHash(){
	for (int i = 0; i < B; i++) {
        for (auto it = T[i].begin(); it != T[i].end(); ++it) {
            delete *it;
        }
    }
    delete[] T;
}

//Pagina* TablaHash::insertar(Pagina * nueva){
Pagina* TablaHash::insertar(Pagina nueva){
	if(nElem >= 2*B){
		reestructurar();
	}
	
	//int indice = fDispersion(nueva->getURL());
	int indice = fDispersion(nueva.getURL());

	list<Pagina*>::iterator it = T[indice].begin();
	
	//while (it != T[indice].end() && (*it)->getURL() != nueva->getURL()){
	while (it != T[indice].end() && (*it)->getURL() != nueva.getURL()){
		it++;
	}
	//if (it != T[indice].end() && (*it)->getURL() == nueva->getURL()) {
	if (it != T[indice].end() && (*it)->getURL() == nueva.getURL()) {
    	//(*it)->setRelevancia(nueva->getRelevancia());
    	//(*it)->setTitulo(nueva->getTitulo());
    	(*it)->setRelevancia(nueva.getRelevancia());
    	(*it)->setTitulo(nueva.getTitulo());
    	return *it;
	}

	//T[indice].push_back(nueva);
	T[indice].push_back(new Pagina(nueva));
	nElem++;
	return T[indice].back();
}

Pagina* TablaHash::consultar(string url){
	
	if(nElem >= 2*B){
		reestructurar();
	}
	
	int indice = fDispersion(url);
	
	list<Pagina*>::iterator it = T[indice].begin();
	
	while (it != T[indice].end() && (*it)->getURL() != url){
		it++;
	}
	
	if (it == T[indice].end()){
		return nullptr;
	} else {
		return *it;
	}
}


void TablaHash::reestructurar(){
	int antiguoB = B;
	B = B*2;
	list<Pagina*> *nuevoT;
	nuevoT = new list<Pagina*>[B];
	
	for (int i = 0; i < antiguoB; i++){
		// El iterador también se puede inicializar con auto it = T[i].begin()
		for (list<Pagina*>::iterator it = T[i].begin(); it != T[i].end(); it++){
			int nuevoIndice = fDispersion((*it)->getURL());
			nuevoT[nuevoIndice].push_back(*it);
		}
	}
	delete[] T;		// Liberamos la memoria de la anterior tabla.
	T = nuevoT;
}
