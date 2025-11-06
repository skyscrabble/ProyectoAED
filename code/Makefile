a.out: interprete.o tablaDispersion.o arbol.o pagina.o nodo.o
	g++ interprete.o tablaDispersion.o arbol.o pagina.o nodo.o
	
pagina.o: pagina.hpp pagina.cpp
	g++ -c pagina.cpp
	
tablaDispersion.o: pagina.hpp tablaDispersion.hpp tablaDispersion.cpp
	g++ -c tablaDispersion.cpp

arbol.o: pagina.hpp nodo.hpp arbol.hpp arbol.cpp 
	g++ -c arbol.cpp

nodo.o: nodo.hpp nodo.cpp pagina.hpp
	g++ -c nodo.cpp
	
interprete.o: pagina.hpp diccionario.hpp interprete.cpp tablaDispersion.hpp nodo.hpp arbol.hpp
	g++ -c interprete.cpp
