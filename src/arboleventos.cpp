/**
 * @file arboleventos.cpp
 * @brief Implementación del T.D.A. ArbolEventos
 */

#include "../include/arboleventos.h"
#include <fstream>
#include <stack>
#include <stdexcept>

using namespace std;

//Implementación de IteradorABB 

IteradorABB::IteradorABB(Nodo* raiz) : actual(nullptr), tope(-1), capacidad(100) {
    pila = new Nodo*[capacidad];
    
    Nodo* nodo = raiz;
    while (nodo != nullptr) {
        push(nodo);
        nodo = nodo->izq;
    }
    
    if (tope >= 0) {
        actual = pop();
    }
}


IteradorABB::~IteradorABB() {
    delete[] pila;
}

void IteradorABB::push(Nodo* nodo) {
    if (tope >= capacidad - 1) {
        capacidad *= 2;
        Nodo** nuevaPila = new Nodo*[capacidad];
        for (int i = 0; i <= tope; i++) {
            nuevaPila[i] = pila[i];
        }
        delete[] pila;
        pila = nuevaPila;
    }
    pila[++tope] = nodo;
}


Nodo* IteradorABB::pop() {
    if (tope < 0) return nullptr;
    return pila[tope--];
}


IteradorABB& IteradorABB::operator++() {
    if (actual == nullptr) return *this;
    
    Nodo* nodo = actual->der;
    while (nodo != nullptr) {
        push(nodo);
        nodo = nodo->izq;
    }
    
    if (tope >= 0) {
        actual = pop();
    } else {
        actual = nullptr;
    }
    
    return *this;
}

IteradorABB IteradorABB::operator++(int) {
    IteradorABB temp = *this;
    ++(*this);
    return temp;
}


Evento& IteradorABB::operator*() const {
    if (actual == nullptr) {
        throw runtime_error("Iterador no válido");
    }
    return actual->evento;
}

Evento* IteradorABB::operator->() const {
    if (actual == nullptr) {
        throw runtime_error("Iterador no válido");
    }
    return &(actual->evento);
}


bool IteradorABB::operator==(const IteradorABB& otro) const {
    return actual == otro.actual;
}


bool IteradorABB::operator!=(const IteradorABB& otro) const {
    return !(*this == otro);
}

//Implementación de ArbolEventos 

ArbolEventos::ArbolEventos() : raiz(nullptr), numEventos(0) {}


ArbolEventos::ArbolEventos(const ArbolEventos& otro) : raiz(nullptr), numEventos(0) {
    raiz = copiarRecursivo(otro.raiz);
    numEventos = otro.numEventos;
}


ArbolEventos& ArbolEventos::operator=(const ArbolEventos& otro) {
    if (this != &otro) {
        liberarRecursivo(raiz);
        raiz = copiarRecursivo(otro.raiz);
        numEventos = otro.numEventos;
    }
    return *this;
}


ArbolEventos::~ArbolEventos() {
    liberarRecursivo(raiz);
}

Nodo* ArbolEventos::insertarRecursivo(Nodo* nodo, const Evento& e) {
    if (nodo == nullptr) {
        numEventos++;
        return new Nodo(e);
    }
    
    if (e < nodo->evento) {
        nodo->izq = insertarRecursivo(nodo->izq, e);
    } else if (e > nodo->evento) {
        nodo->der = insertarRecursivo(nodo->der, e);
    }
    
    return nodo;
}

bool ArbolEventos::insertar(const Evento& e) {
    int eventosAntes = numEventos;
    raiz = insertarRecursivo(raiz, e);
    return numEventos > eventosAntes;
}


Evento* ArbolEventos::buscarRecursivo(Nodo* nodo, int d, int m, int a) const {
    if (nodo == nullptr) return nullptr;
    
    // Obtener fecha del nodo actual
    int nodoDia = nodo->evento.getDia();
    int nodoMes = nodo->evento.getMes();
    int nodoAnio = nodo->evento.getAnio();
    
    // Comparar directamente las fechas sin crear Evento
    if (a < nodoAnio) {
        return buscarRecursivo(nodo->izq, d, m, a);
    } else if (a > nodoAnio) {
        return buscarRecursivo(nodo->der, d, m, a);
    } else {
        // Mismo año, comparar mes
        if (m < nodoMes) {
            return buscarRecursivo(nodo->izq, d, m, a);
        } else if (m > nodoMes) {
            return buscarRecursivo(nodo->der, d, m, a);
        } else {
            // Mismo mes, comparar día
            if (d < nodoDia) {
                return buscarRecursivo(nodo->izq, d, m, a);
            } else if (d > nodoDia) {
                return buscarRecursivo(nodo->der, d, m, a);
            } else {
                // Fecha encontrada
                return &(nodo->evento);
            }
        }
    }
}


Evento* ArbolEventos::buscar(int d, int m, int a) const {
    return buscarRecursivo(raiz, d, m, a);
}


Nodo* ArbolEventos::encontrarMinimo(Nodo* nodo) const {
    while (nodo != nullptr && nodo->izq != nullptr) {
        nodo = nodo->izq;
    }
    return nodo;
}

Nodo* ArbolEventos::eliminarRecursivo(Nodo* nodo, int d, int m, int a) {
    if (nodo == nullptr) return nullptr;
    
    // Obtener fecha del nodo actual
    int nodoDia = nodo->evento.getDia();
    int nodoMes = nodo->evento.getMes();
    int nodoAnio = nodo->evento.getAnio();
    
    // Comparar directamente las fechas
    if (a < nodoAnio) {
        nodo->izq = eliminarRecursivo(nodo->izq, d, m, a);
    } else if (a > nodoAnio) {
        nodo->der = eliminarRecursivo(nodo->der, d, m, a);
    } else {
        // Mismo año, comparar mes
        if (m < nodoMes) {
            nodo->izq = eliminarRecursivo(nodo->izq, d, m, a);
        } else if (m > nodoMes) {
            nodo->der = eliminarRecursivo(nodo->der, d, m, a);
        } else {
            // Mismo mes, comparar día
            if (d < nodoDia) {
                nodo->izq = eliminarRecursivo(nodo->izq, d, m, a);
            } else if (d > nodoDia) {
                nodo->der = eliminarRecursivo(nodo->der, d, m, a);
            } else {
                // Fecha encontrada - eliminar nodo
                if (nodo->izq == nullptr) {
                    Nodo* temp = nodo->der;
                    delete nodo;
                    numEventos--;
                    return temp;
                } else if (nodo->der == nullptr) {
                    Nodo* temp = nodo->izq;
                    delete nodo;
                    numEventos--;
                    return temp;
                } else {
                    // Nodo con dos hijos
                    Nodo* temp = encontrarMinimo(nodo->der);
                    nodo->evento = temp->evento;
                    nodo->der = eliminarRecursivo(nodo->der, 
                                                 temp->evento.getDia(),
                                                 temp->evento.getMes(),
                                                 temp->evento.getAnio());
                }
            }
        }
    }
    
    return nodo;
}


bool ArbolEventos::eliminar(int d, int m, int a) {
    int eventosAntes = numEventos;
    raiz = eliminarRecursivo(raiz, d, m, a);
    return numEventos < eventosAntes;
}


void ArbolEventos::liberarRecursivo(Nodo* nodo) {
    if (nodo != nullptr) {
        liberarRecursivo(nodo->izq);
        liberarRecursivo(nodo->der);
        delete nodo;
    }
}


Nodo* ArbolEventos::copiarRecursivo(Nodo* nodo) const {
    if (nodo == nullptr) return nullptr;
    
    Nodo* nuevo = new Nodo(nodo->evento);
    nuevo->izq = copiarRecursivo(nodo->izq);
    nuevo->der = copiarRecursivo(nodo->der);
    
    return nuevo;
}


void ArbolEventos::mostrarEnOrdenRecursivo(Nodo* nodo, ostream& os) const {
    if (nodo != nullptr) {
        mostrarEnOrdenRecursivo(nodo->izq, os);
        os << nodo->evento << endl;
        mostrarEnOrdenRecursivo(nodo->der, os);
    }
}


int ArbolEventos::alturaRecursivo(Nodo* nodo) const {
    if (nodo == nullptr) return 0;
    
    int alturaIzq = alturaRecursivo(nodo->izq);
    int alturaDer = alturaRecursivo(nodo->der);
    
    return 1 + max(alturaIzq, alturaDer);
}


bool ArbolEventos::vacio() const {
    return raiz == nullptr;
}

int ArbolEventos::tamanio() const {
    return numEventos;
}


int ArbolEventos::altura() const {
    return alturaRecursivo(raiz);
}


void ArbolEventos::mostrarEnOrden(ostream& os) const {
    mostrarEnOrdenRecursivo(raiz, os);
}


int ArbolEventos::cargarDesdeArchivo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        return 0;
    }
    
    int cargados = 0;
    Evento evento;
    
    while (archivo >> evento) {
        if (insertar(evento)) {
            cargados++;
        }
    }
    
    archivo.close();
    return cargados;
}


bool ArbolEventos::guardarEnArchivo(const string& nombreArchivo) const {
    ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        return false;
    }
    
    for (IteradorABB it = begin(); it != end(); ++it) {
        archivo << it->getDia() << " "
                << it->getMes() << " "
                << it->getAnio() << " "
                << it->getDescripcion() << endl;
    }
    
    archivo.close();
    return true;
}


void ArbolEventos::limpiar() {
    liberarRecursivo(raiz);
    raiz = nullptr;
    numEventos = 0;
}


IteradorABB ArbolEventos::begin() {
    return IteradorABB(raiz);
}


IteradorABB ArbolEventos::end() {
    return IteradorABB(nullptr);
}


IteradorABB ArbolEventos::begin() const {
    return IteradorABB(raiz);
}


IteradorABB ArbolEventos::end() const {
    return IteradorABB(nullptr);
}


ostream& operator<<(ostream& os, const ArbolEventos& arbol) {
    arbol.mostrarEnOrden(os);
    return os;
}