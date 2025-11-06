#include <iostream>
#include "pagina.hpp"
using namespace std;



void Pagina::leer(){
	cin >> relevancia;
    cin >> URL;
    cin.ignore(); 
    getline(cin, titulo);
}

void Pagina::escribir(){
	cout << ". " << URL << ", " << titulo << ", Rel. " << relevancia << endl;
}
