#include <iostream>
#include "arbol.hpp"
#include "nodo.hpp"
#include "pagina.hpp"
#include <assert.h>


int Arbol::getAlturaArbol(Nodo *pnodo) {
    if(pnodo == nullptr){
        return -1;
    } else {
        return pnodo->getAltura();
    }
}

int Arbol::maximaAltura(int izq, int der) {
    if(izq > der){
        return izq;
    } else {
        return der;
    }
}

void Arbol::RSI(Nodo *&A) {
    Nodo *B = A->getHijoIzquierdo();
    A->setHijoIzquierdo(B->getHijoDerecho());
    B->setHijoDerecho(A);

    A->setAltura(1 + maximaAltura(getAlturaArbol(A->getHijoIzquierdo()), getAlturaArbol(A->getHijoDerecho())));
    B->setAltura(1 + maximaAltura(getAlturaArbol(B->getHijoIzquierdo()), getAlturaArbol(A)));

    A = B;
}

void Arbol::RSD(Nodo *&A) {
    Nodo *B = A->getHijoDerecho();
    A->setHijoDerecho(B->getHijoIzquierdo());
    B->setHijoIzquierdo(A);

    A->setAltura(1 + maximaAltura(getAlturaArbol(A->getHijoIzquierdo()), getAlturaArbol(A->getHijoDerecho())));
    B->setAltura(1 + maximaAltura(getAlturaArbol(B->getHijoDerecho()), getAlturaArbol(A)));

    A = B;
}

void Arbol::RDI(Nodo *&A) {
    RSD(A->getHijoIzquierdo()); 	// Rotación simple derecha en el hijo izquierdo
    RSI(A);                     	// Rotación simple izquierda en el nodo actual
}

void Arbol::RDD(Nodo *&A) {
    RSI(A->getHijoDerecho()); 		// Rotación simple izquierda en el hijo derecho
    RSD(A);                   		// Rotación simple derecha en el nodo actual
}


void Arbol::insertar_priv(string pa, Pagina *pp, Nodo *&pnodo) {
    // Nodo vacío
    if (pnodo == nullptr) {

        pnodo = new Nodo(pa);
        pnodo->insertarPagina(pp);
    // Palabra repetida
    } else if (pa == pnodo->getPalabra()) {

        pnodo->insertarPagina(pp);

    } else if (pa < pnodo->getPalabra()) {
        // Insertar por la izquierda
        insertar_priv(pa, pp, pnodo->getHijoIzquierdo());

        if ((getAlturaArbol(pnodo->getHijoIzquierdo()) - getAlturaArbol(pnodo->getHijoDerecho())) > 1) {

            if (pa < pnodo->getHijoIzquierdo()->getPalabra()){
                RSI(pnodo);
            } else {
                RDI(pnodo);
            }
        }
    } else {
        // Insertar por la derecha
        insertar_priv(pa, pp, pnodo->getHijoDerecho());

        if ((getAlturaArbol(pnodo->getHijoDerecho()) - getAlturaArbol(pnodo->getHijoIzquierdo())) > 1) {

            if (pa > pnodo->getHijoDerecho()->getPalabra()) {
                RSD(pnodo);
            } else {
                RDD(pnodo);
            }
        }
    }
    pnodo->setAltura(1 + maximaAltura(getAlturaArbol(pnodo->getHijoIzquierdo()), getAlturaArbol(pnodo->getHijoDerecho())));
}

list<Pagina*> Arbol::buscar_priv(string palabra, Nodo *pnodo) {
    if (pnodo == nullptr) {
        return list<Pagina*>();
    }
    if (palabra == pnodo->getPalabra()){
        return pnodo->getListaRef();
    } 
    if (palabra < pnodo->getPalabra()){
        return buscar_priv(palabra, pnodo->getHijoIzquierdo());
    } 
    return buscar_priv(palabra, pnodo->getHijoDerecho());
}

list<Pagina*> Arbol::buscar(string palabra) {
    return buscar_priv(palabra, raiz); 		// Llama a la función recursiva privada
}

void Arbol::insertar(string palabra, Pagina *pag) {
    insertar_priv(palabra, pag, raiz); 		// Llama a la función recursiva privada
}

