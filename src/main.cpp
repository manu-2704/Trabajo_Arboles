#include "nodo_familia.h"
#include <iostream>

using namespace std;

int main() {
    string ruta_csv = "bin/datos_familia.csv";
    ListaNodos* lista = cargar_csv_a_lista(ruta_csv);

    if (!lista) {
        cerr << "No se pudieron cargar los datos de la familia.\n";
        return 1;
    }

    NodoFamilia* raiz = construir_arbol_desde_lista(lista);

    cout << "=== ANTES DE APLICAR REGLAS DE SUCESION ===\n\n";
    mostrar_linea_sucesion_vivos(raiz);

    aplicar_reglas_sucesion(raiz, lista);

    cout << "\n=== DESPUES DE APLICAR REGLAS DE SUCESION (SOLO VIVOS) ===\n\n";
    mostrar_linea_sucesion_vivos(raiz);

    liberar_todos_nodos(lista);
    return 0;   
}