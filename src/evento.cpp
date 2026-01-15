/**
 * @file evento.cpp
 * @brief Implementación del T.D.A. Evento
 */

#include "../include/evento.h"
#include <sstream>
#include <stdexcept>

using namespace std;


bool Evento::validarFecha(int d, int m, int a) const {
    if (d < 1 || d > 31) return false;
    if (m < 1 || m > 12) return false;
    if (a <= 0) return false;
    return true;
}


Evento::Evento() : dia(1), mes(1), anio(2000), descripcion("") {}


Evento::Evento(int d, int m, int a, const string& desc) 
    : dia(d), mes(m), anio(a), descripcion(desc) {
    
    if (!validarFecha(d, m, a)) {
        throw invalid_argument("Fecha inválida");
    }
    if (desc.empty()) {
        throw invalid_argument("La descripción no puede estar vacía");
    }
}


int Evento::getDia() const { return dia; }
int Evento::getMes() const { return mes; }
int Evento::getAnio() const { return anio; }
string Evento::getDescripcion() const { return descripcion; }


void Evento::setFecha(int d, int m, int a) {
    if (!validarFecha(d, m, a)) {
        throw invalid_argument("Fecha inválida");
    }
    dia = d;
    mes = m;
    anio = a;
}

void Evento::setDescripcion(const string& desc) { 
    if (desc.empty()) {
        throw invalid_argument("La descripción no puede estar vacía");
    }
    descripcion = desc; 
}


bool Evento::operator<(const Evento& otro) const {
    if (anio != otro.anio) return anio < otro.anio;
    if (mes != otro.mes) return mes < otro.mes;
    return dia < otro.dia;
}


bool Evento::operator==(const Evento& otro) const {
    return (dia == otro.dia) && (mes == otro.mes) && (anio == otro.anio);
}


bool Evento::operator>(const Evento& otro) const {
    return !(*this < otro) && !(*this == otro);
}


ostream& operator<<(ostream& os, const Evento& evento) {
    os << evento.dia << "/" << evento.mes << "/" << evento.anio 
       << " - " << evento.descripcion;
    return os;
}


istream& operator>>(istream& is, Evento& evento) {
    
    is >> evento.dia >> evento.mes >> evento.anio;
    
    
    if (evento.dia < 1 || evento.dia > 31 || 
        evento.mes < 1 || evento.mes > 12 || 
        evento.anio <= 0) {
        is.setstate(ios::failbit);
        return is;
    }
    
    // Leer descripción (puede contener espacios)
    is.ignore(); // Ignorar el espacio después del año
    getline(is, evento.descripcion);
    
    if (evento.descripcion.empty()) {
        is.setstate(ios::failbit);
    }
    
    return is;
}