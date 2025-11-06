#include <iostream>
#include "pagina.hpp"
#include "diccionario.hpp"
using namespace std;

DicPaginas dic;

// Con el cast a unsigned char dividimos el string en bytes
string normalizar(string entrada){
	string salida;
	for(unsigned int i = 0; i < entrada.length(); i++){
		if((entrada[i] >= 'A') && (entrada[i] <= 'Z')){
			salida += tolower(entrada[i]);
		} else if ((unsigned char) entrada[i] == 0xC3){
			// Si se cumple que sea un carácter especial, ocupa dos bytes, el primero siendo C3
			switch((unsigned char)entrada[i+1])
			{
				case 0xA1: 
					salida += (unsigned char) 97;
					i++;
					break;
				case 0xA9: 
					salida += (unsigned char) 101;
					i++;
					break;
				case 0xAD: 
					salida += (unsigned char) 105;
					i++;
					break;
				case 0xB3: 
					salida += (unsigned char) 111;
					i++;
					break;
				case 0xBA: 
					salida += (unsigned char) 117;
					i++;
					break;
				case 0xBC: 
					salida += (unsigned char) 117;
					i++;
					break;
				case 0x81: 
					salida += (unsigned char) 97;
					i++;
					break;
				case 0x89: 
					salida += (unsigned char) 101;
					i++;
					break;
				case 0x8D: 
					salida += (unsigned char) 105;
					i++;
					break;
				case 0x93: 
					salida += (unsigned char) 111;
					i++;
					break;
				case 0x9A: 
					salida += (unsigned char) 117;
					i++;
					break;
				case 0x9C: 
					salida += (unsigned char) 117;
					i++;
					break;
				case 0xB1: 
					salida += (unsigned char) 0xC3;
					salida += (unsigned char) 0xB1;
					i++;
					break;
				case 0x91: 
					salida += (unsigned char) 0xC3;
					salida += (unsigned char) 0xB1;
					i++;
					break;
				default:
					salida += entrada[i];
			}
		} else {
			salida += entrada[i];
		}
	}
	return salida;
}

void INSERTAR(){
	//Pagina * nueva = new Pagina();		// Trabajar con ref, no con esta.
	Pagina nueva;
	nueva.leer();
	Pagina *ref = dic.insertar(nueva);
	
	string palabra;
    int contPalabras = 0;
    cin >> palabra;
    palabra = normalizar(palabra);
	
	while (palabra != "findepagina"){
		contPalabras++;
		dic.insertarPalabra(normalizar(palabra), ref);
		cin >> palabra;
		palabra = normalizar(palabra);
	}
	cout << dic.numElem();
	//nueva->escribir();
	ref->escribir();
	cout << contPalabras << " palabras" << endl;
	
}

void BUSCAR_URL(){
	string URL;
	int resultados;
	cin >> URL;
	Pagina* pag = dic.consultar(URL);
	cout << "u " << URL << endl;
	if (pag != nullptr){
		resultados = 1;
		cout << "1";
		pag->escribir();
	} else {
		resultados = 0;
	}
	cout << "Total: " << resultados << " resultados" << endl;
}

void BUSCAR_PALABRA(){
	int resultados = 0;
    string palabra;
    cin >> palabra;
    list<Pagina*> listaRef = dic.buscarPalabra(normalizar(palabra));
	if(!listaRef.empty()){
		cout << "b " << normalizar(palabra) << endl;
		list<Pagina*>::iterator it = listaRef.begin();
		while (it != listaRef.end()){
			resultados++;
			cout << resultados;
			(*it)->escribir();
			it++;
		}
    cout << "Total: " << resultados << " resultados" << endl;
	} else {
		cout << "b " << normalizar(palabra) << endl << "Total: 0 resultados" << endl;
	}
}

void BUSCAR_AND (){
    string palabra;
    cout << "a"; 

    while (cin >> palabra && cin.peek() != '\n') {
        palabra = normalizar(palabra);
        cout << " " << palabra; 
    }

    if (cin) {
        palabra = normalizar(palabra);
        cout << " " << palabra; 
    }

    
    cout << endl << "Total: 0 resultados" << endl;
}


void BUSCAR_OR (){
    string palabra;
    cout << "o"; 

    while (cin >> palabra && cin.peek() != '\n') {
        palabra = normalizar(palabra);
        cout << " " << palabra; 
    }

    if (cin) {
        palabra = normalizar(palabra);
        cout << " " << palabra; 
    }

    
    cout << endl << "Total: 0 resultados" << endl;
}

void AUTOCOMPLETAR(){
    string prefijo;
    cin >> prefijo;
    prefijo = normalizar(prefijo);
    cout << "p " << prefijo << endl << "Total: 0 resultados" << endl;
}

void Interprete(string comando){	
    if (comando == "i")
        INSERTAR();
    else if (comando == "u")
        BUSCAR_URL();
    else if (comando == "b")
        BUSCAR_PALABRA();
    else if (comando == "a")
        BUSCAR_AND();
    else if (comando == "o")
        BUSCAR_OR();
    else if (comando == "p")
        AUTOCOMPLETAR();
}

int main(){

    string comando;
    while (cin >> comando && comando!="s"){
        Interprete(comando);
    }
	if (comando=="s")
		cout << "Saliendo..." << endl;

    return 0;
}
