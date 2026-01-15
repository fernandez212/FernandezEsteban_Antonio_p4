/**
 * @file main.cpp
 * @brief Programa principal para  T.D.A. Evento y ArbolEventos

 */

#include "../include/arboleventos.h"
#include <iostream>
#include <string>

using namespace std;

void mostrarMenu() {
    cout << "\n==========================================" << endl;
    cout << "     GESTION DE EVENTOS" << endl;
    cout << "==========================================" << endl;
    cout << "1. Cargar eventos desde archivo" << endl;
    cout << "2. Insertar evento manualmente" << endl;
    cout << "3. Eliminar evento por fecha" << endl;
    cout << "4. Buscar evento por fecha" << endl;
    cout << "5. Mostrar todos los eventos (ordenados)" << endl;
    cout << "6. Mostrar altura del arbol" << endl;
    cout << "7. Mostrar numero de eventos" << endl;
    cout << "8. Guardar eventos en archivo" << endl;
    cout << "9. Limpiar todos los eventos" << endl;
    cout << "10. Recorrer con iterador" << endl;
    cout << "11. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

void cargarDesdeArchivo(ArbolEventos& arbol) {
    string nombreArchivo;
    cout << "\n Cargar eventos desde archivo " << endl;
    cout << "Nombre del archivo (ej: datos/eventos.txt): ";
    cin.ignore();
    getline(cin, nombreArchivo);
    
    int cargados = arbol.cargarDesdeArchivo(nombreArchivo);
    cout << "Se cargaron " << cargados << " eventos desde el archivo." << endl;
}

void insertarEvento(ArbolEventos& arbol) {
    cout << "\n Insertar nuevo evento " << endl;
    
    int d, m, a;
    string descripcion;
    
    cout << "Dia : ";
    cin >> d;
    cout << "Mes : ";
    cin >> m;
    cout << "Anio: ";
    cin >> a;
    cout << "Descripcion: ";
    cin.ignore();
    getline(cin, descripcion);
    
    try {
        Evento evento(d, m, a, descripcion);
        if (arbol.insertar(evento)) {
            cout << "Evento insertado" << endl;
        } else {
            cout << "Error: Ya existe un evento con esa fecha" << endl;
        }
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void eliminarEvento(ArbolEventos& arbol) {
    cout << "\n Eliminar evento " << endl;
    
    int d, m, a;
    cout << "Dia del evento a eliminar ";
    cin >> d;
    cout << "Mes: ";
    cin >> m;
    cout << "Anio: ";
    cin >> a;
    
    if (arbol.eliminar(d, m, a)) {
        cout << "Evento eliminado " << endl;
    } else {
        cout << "No se encontro ningun evento con esa fecha." << endl;
    }
}

void buscarEvento(ArbolEventos& arbol) {
    cout << "\n Buscar evento " << endl;
    
    int d, m, a;
    cout << "Dia del evento a buscar ";
    cin >> d;
    cout << "Mes: ";
    cin >> m;
    cout << "Anio: ";
    cin >> a;
    
    Evento* evento = arbol.buscar(d, m, a);
    
    if (evento != nullptr) {
        cout << "Evento encontrado" << *evento << endl;
    } else {
        cout << "No se encontro ningun evento con esa fecha" << endl;
    }
}

void mostrarEventos(const ArbolEventos& arbol) {
    cout << "\n Eventos ordenados  " << endl;
    
    if (arbol.vacio()) {
        cout << "El arbol esta vacio" << endl;
    } else {
        arbol.mostrarEnOrden();
    }
}

void mostrarAltura(const ArbolEventos& arbol) {
    cout << "\n Altura del arbol " << endl;
    cout << "Altura: " << arbol.altura() << " niveles" << endl;
}

void mostrarNumeroEventos(const ArbolEventos& arbol) {
    cout << "\n Numero de eventos " << endl;
    cout << "Total de eventos " << arbol.tamanio() << endl;
}

void guardarEnArchivo(const ArbolEventos& arbol) {
    string nombreArchivo;
    cout << "\n Guardar eventos en archivo " << endl;
    cout << "Nombre del archivo (ej: datos/eventos.txt)";
    cin.ignore();
    getline(cin, nombreArchivo);
    
    if (arbol.guardarEnArchivo(nombreArchivo)) {
        cout << "Eventos guardados " << endl;
    } else {
        cout << "Error al guardar los eventos" << endl;
    }
}

void recorrerConIterador(const ArbolEventos& arbol) {
    cout << "\n Recorrido con iterador " << endl;
    
    if (arbol.vacio()) {
        cout << "El arbol esta vacio" << endl;
        return;
    }
    
    cout << "Recorriendo eventos con iterador" << endl;
    int contador = 1;
    for (IteradorABB it = arbol.begin(); it != arbol.end(); ++it) {
        cout << contador << ". " << *it << endl;
        contador++;
    }
}

int main() {
    ArbolEventos arbol;
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        
        switch (opcion) {
            case 1:
                cargarDesdeArchivo(arbol);
                break;
                
            case 2:
                insertarEvento(arbol);
                break;
                
            case 3:
                eliminarEvento(arbol);
                break;
                
            case 4:
                buscarEvento(arbol);
                break;
                
            case 5:
                mostrarEventos(arbol);
                break;
                
            case 6:
                mostrarAltura(arbol);
                break;
                
            case 7:
                mostrarNumeroEventos(arbol);
                break;
                
            case 8:
                guardarEnArchivo(arbol);
                break;
                
            case 9:
                arbol.limpiar();
                cout << "\nTodos los eventos han sido eliminados" << endl;
                break;
                
            case 10:
                recorrerConIterador(arbol);
                break;
                
            case 11:
                cout << "\nSaliendo del programa" << endl;
                break;
                
            default:
                cout << "\nOpcion no valida. Intente de nuevo." << endl;
        }
        
    } while (opcion != 11);
    
    return 0;
}