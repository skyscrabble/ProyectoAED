#include <iostream>
using namespace std;

#ifndef _PAGINA_HPP
#define _PAGINA_HPP

class Pagina {
	private:
		int relevancia;
		string URL, titulo;
	public:
		int getRelevancia(){
			return relevancia;
		}
		
		string getURL(){
			return URL;
		}
		
		string getTitulo(){
			return titulo;
		}
		
		void setRelevancia(int relevancia){
			this->relevancia = relevancia;
		}
		
		void setURL(string URL){
			this->URL = URL;
		}
		
		void setTitulo(string titulo){
			this->titulo = titulo;
		}
		
		void leer();
		void escribir();
};

#endif
