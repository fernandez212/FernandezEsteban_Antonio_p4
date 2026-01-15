/**
 * @file arboleventos.h
 * @brief T.D.A. ArbolEventos - Árbol binario de búsqueda para eventos
 */

#ifndef ARBOLEVENTOS_H
#define ARBOLEVENTOS_H

#include "evento.h"
#include <iostream>
#include <string>

/**
 * @struct Nodo
 * @brief Nodo del arbol binario de búsqueda
 * 
 * Representa un nodo en el arbol binario de búsqueda.
 * Cada nodo contiene un evento y punteros a sus hijos izquierdo y derecho.
 */
struct Nodo {
    Evento evento;  
    Nodo* izq;      
    Nodo* der;      
    
    /**
     * @brief Constructor del nodo
     * @param e Evento a almacenar en el nodo
     */
    Nodo(const Evento& e) : evento(e), izq(nullptr), der(nullptr) {}
};

/**
 * @class IteradorABB
 * @brief Iterador para recorrer un arbol binario de búsqueda en orden
 * 
 * Permite recorrer los eventos del arbol en orden cronológico.
 * Implementa un recorrido inorden iterativo utilizando una pila.
 */
class IteradorABB {
private:
    Nodo* actual;  
    Nodo** pila;      
    int tope;          
    int capacidad;    
    
    /**
     * @brief Empuja un nodo en la pila
     * @param nodo Nodo a empujar en la pila
     */
    void push(Nodo* nodo);
    
    /**
     * @brief Saca un nodo de la pila
     * @return Nodo sacado de la pila
     */
    Nodo* pop();
    
public:
    /**
     * @brief Constructor del iterador
     * @param raiz Raíz del arbol a recorrer
     */
    IteradorABB(Nodo* raiz);
    
    /**
     * @brief Destructor del iterador
     */
    ~IteradorABB();
    
    /**
     * @brief Operador de pre-incremento
     * @return Referencia al iterador avanzado
     */
    IteradorABB& operator++();
    
    /**
     * @brief Operador de post-incremento
     * @return Iterador antes del avance
     */
    IteradorABB operator++(int);
    
    /**
     * @brief Operador de acceso
     * @return Referencia al evento actual
     */
    Evento& operator*() const;
    
    /**
     * @brief Operador de acceso mediante flecha
     * @return Puntero al evento actual
     */
    Evento* operator->() const;
    
    /**
     * @brief Operador de comparación
     * @param otro Otro iterador a comparar
     * @return true si los iteradores son iguales
     */
    bool operator==(const IteradorABB& otro) const;
    
    /**
     * @brief Operador de desigualdad
     * @param otro Otro iterador a comparar
     * @return true si los iteradores son diferentes
     */
    bool operator!=(const IteradorABB& otro) const;
};

/**
 * @class ArbolEventos
 * @brief Tipo de dato abstracto que representa un arbol binario de búsqueda
 * 
 * Los eventos se almacenan ordenados por fecha.
 * 
 * Función de abstracción:
 * Un arbol binario de búsqueda representa una colección ordenada de eventos
 * La raíz contiene un evento con fecha intermedia
 * Los subárboles izquierdo y derecho contienen eventos anteriores y posteriores respectivamente
 * 
 * Invariante de representación:
 * Para cada nodo, todos los eventos en el subarbol izquierdo tienen fecha anterior
 * Para cada nodo, todos los eventos en el subarbol derecho tienen fecha posterior
 * No hay eventos con la misma fecha 
 */
class ArbolEventos {
private:
    Nodo* raiz;       ///< Raíz del arbol
    int numEventos;   ///< Número de eventos en el arbol
    
    /**
     * @brief Inserta un evento en el arbol (recursivo)
     * @param nodo Nodo actual
     * @param e Evento a insertar
     * @return Nuevo subarbol con el evento insertado
     */
    Nodo* insertarRecursivo(Nodo* nodo, const Evento& e);
    
    /**
     * @brief Busca un evento por fecha (recursivo)
     * @param nodo Nodo actual
     * @param d Día del evento a buscar
     * @param m Mes del evento a buscar
     * @param a Año del evento a buscar
     * @return Puntero al evento si se encuentra
     */
    Evento* buscarRecursivo(Nodo* nodo, int d, int m, int a) const;
    
    /**
     * @brief Elimina un nodo del arbol (recursivo)
     * @param nodo Nodo actual
     * @param d Día del evento a eliminar
     * @param m Mes del evento a eliminar
     * @param a Año del evento a eliminar
     * @return Nuevo subarbol sin el evento eliminado
     */
    Nodo* eliminarRecursivo(Nodo* nodo, int d, int m, int a);
    
    /**
     * @brief Encuentra el mínimo de un subarbol
     * @param nodo Raíz del subarbol
     * @return Nodo con el evento de fecha más temprana
     */
    Nodo* encontrarMinimo(Nodo* nodo) const;
    
    /**
     * @brief Libera toda la memoria del arbol (recursivo)
     * @param nodo Nodo actual
     */
    void liberarRecursivo(Nodo* nodo);
    
    /**
     * @brief Copia un arbol (recursivo)
     * @param nodo Nodo a copiar
     * @return Copia del subarbol
     */
    Nodo* copiarRecursivo(Nodo* nodo) const;
    
    /**
     * @brief Muestra el arbol en orden (recursivo)
     * @param nodo Nodo actual
     * @param os Flujo de salida
     */
    void mostrarEnOrdenRecursivo(Nodo* nodo, std::ostream& os) const;
    
    /**
     * @brief Calcula la altura del arbol (recursivo)
     * @param nodo Nodo actual
     * @return Altura del subarbol
     */
    int alturaRecursivo(Nodo* nodo) const;

public:
    /**
     * @brief Constructor por defecto
     */
    ArbolEventos();
    
    /**
     * @brief Constructor de copia
     */
    ArbolEventos(const ArbolEventos& otro);
    
    /**
     * @brief Operador de asignación
     * @param otro Otro arbol a asignar
     * @return Referencia a este arbol
     */
    ArbolEventos& operator=(const ArbolEventos& otro);
    
    /**
     * @brief Destructor
     * @post Libera toda la memoria del arbol
     */
    ~ArbolEventos();
    
    /**
     * @brief Inserta un evento en el arbol
     * @param e Evento a insertar
     * @return true si se inserto
     */
    bool insertar(const Evento& e);
    
    /**
     * @brief Elimina un evento por fecha
     * @param d Día del evento a eliminar
     * @param m Mes del evento a eliminar
     * @param a Año del evento a eliminar
     * @return true si se elimino
     */
    bool eliminar(int d, int m, int a);
    
    /**
     * @brief Busca un evento por fecha
     * @param d Día del evento a buscar
     * @param m Mes del evento a buscar
     * @param a Año del evento a buscar
     * @return Puntero al evento si existe
     */
    Evento* buscar(int d, int m, int a) const;
    
    /**
     * @brief Verifica si el arbol esta vacio
     * @return true si esta vacio
     */
    bool vacio() const;
    
    /**
     * @brief Obtiene el número de eventos en el arbol
     * @return Número de eventos
     */
    int tamanio() const;
    
    /**
     * @brief Obtiene la altura del arbol
     * @return Altura del arbol
     */
    int altura() const;
    
    /**
     * @brief Muestra todos los eventos en orden cronológico
     * @param os Flujo de salida
     */
    void mostrarEnOrden(std::ostream& os = std::cout) const;
    
    /**
     * @brief Carga eventos desde un archivo
     * @param nombreArchivo Nombre del archivo a cargar
     */
    int cargarDesdeArchivo(const std::string& nombreArchivo);
    
    /**
     * @brief Guarda eventos en un archivo (en orden)
     * @param nombreArchivo Nombre del archivo para guardar
     * @return true si se guardó correctamente
     */
    bool guardarEnArchivo(const std::string& nombreArchivo) const;
    
    /**
     * @brief Limpia el arbol (elimina todos los eventos)
     * @post El arbol queda vacio
     */
    void limpiar();
    
    /**
     * @brief Obtiene un iterador al primer elemento (más temprano)
     */
    IteradorABB begin();
    
    /**
     * @brief Obtiene un iterador al final (después del último)
     */
    IteradorABB end();
    
    /**
     * @brief Obtiene un iterador constante al primer elemento
     */
    IteradorABB begin() const;
    
    /**
     * @brief Obtiene un iterador constante al final
     */
    IteradorABB end() const;
    
    /**
     * @brief Imprime el arbol
     * @param os Flujo de salida
     * @param arbol Árbol a imprimir
     * @return Flujo de salida
     */
    friend std::ostream& operator<<(std::ostream& os, const ArbolEventos& arbol);
};

#endif // ARBOLEVENTOS_H