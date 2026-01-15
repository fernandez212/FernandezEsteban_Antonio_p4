/**
 * @file evento.h
 * @brief T.D.A. Evento - Representa un evento con fecha y descripcion

 */

#ifndef EVENTO_H
#define EVENTO_H

#include <iostream>
#include <string>

/**
 * @class Evento
 * @brief Tipo de dato abstracto que representa un evento
 * 
 * El Evento está compuesto por una fecha (dia, mes, año) y una descripcion.
 * Se ordenan  por fecha.
 * 
 * Invariante de representacion:
 *  Día entre 1-31
 *  Mes entre 1-12
 *  Año > 0
 *  La descripcion no puede estar vacia
 */
class Evento {
private:
    int dia;               
    int mes;                
    int anio;               
    std::string descripcion; 

    /**
     * @brief Valida una fecha
     * @param d Día
     * @param m Mes
     * @param a Año
     * @return true si la fecha es valida
     */
    bool validarFecha(int d, int m, int a) const;

public:
    /**
     * @brief Constructor por defecto
     * @post Crea un evento con fecha y descripcion vacía
     */
    Evento();
    
    /**
     * @brief Constructor con parametros
     * @param d Día
     * @param m Mes
     * @param a Año
     * @param desc Descripcion
     */
    Evento(int d, int m, int a, const std::string& desc);
    
    /**
     * @brief Obtiene el dia del evento
     * @return Dia del evento
     */
    int getDia() const;
    
    /**
     * @brief Obtiene el mes del evento
     * @return Mes del evento
     */
    int getMes() const;
    
    /**
     * @brief Obtiene el año del evento
     * @return Año del evento
     */
    int getAnio() const;
    
    /**
     * @brief Obtiene la descripcion del evento
     * @return Descripcion del evento
     */
    std::string getDescripcion() const;
    
    /**
     * @brief Establece la fecha del evento
     * @param d Nuevo día
     * @param m Nuevo mes
     * @param a Nuevo año
     */
    void setFecha(int d, int m, int a);
    
    /**
     * @brief Establece la descripcion del evento
     * @param desc Nueva descripcion
     */
    void setDescripcion(const std::string& desc);
    
    /**
     * @brief Compara si este evento es menor que otro (por fecha)
     * @return true si este evento es anterior
     */
    bool operator<(const Evento& otro) const;
    
    /**
     * @brief Compara si este evento es igual que otro (por fecha)
     * @return true si los eventos tienen la misma fecha
     */
    bool operator==(const Evento& otro) const;
    
    /**
     * @brief Compara si este evento es mayor que otro (por fecha)
     * @return true si este evento es posterior
     */
    bool operator>(const Evento& otro) const;
    
    /**
     * @brief Imprime el evento
     * @param os Flujo de salida
     * @param evento Evento a imprimir
     * @return Flujo de salida
     */
    friend std::ostream& operator<<(std::ostream& os, const Evento& evento);
    
    /**
     * @brief Lee un evento desde flujo de entrada
     * @param is Flujo de entrada
     * @param evento Evento a leer
     * @return Flujo de entrada
     */
    friend std::istream& operator>>(std::istream& is, Evento& evento);
};

#endif 