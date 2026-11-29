#ifndef NODO_FAMILIA_H
#define NODO_FAMILIA_H

#include <string>

struct NodoFamilia {
    int id;
    std::string name;
    std::string last_name;
    char gender;     
    int age;
    int id_boss;
    int is_dead;      
    int in_jail;      
    int was_boss;     
    int is_boss;      

    NodoFamilia* jefe;             // Superior/padre segun id_boss
    NodoFamilia* primer_sucesor;   // Primer sucesor/hijo en el arbol binario
    NodoFamilia* segundo_sucesor;  // Segundo sucesor/hijo en el arbol binario

    NodoFamilia()
        : id(0), name(""), last_name(""), gender('H'), age(0), id_boss(0),
          is_dead(0), in_jail(0), was_boss(0), is_boss(0),
          jefe(nullptr), primer_sucesor(nullptr), segundo_sucesor(nullptr) {}
};

struct ListaNodos {
    NodoFamilia* nodo;
    ListaNodos* siguiente;
};

void agregar_a_lista(ListaNodos*& cabeza, NodoFamilia* nodo);
void liberar_lista(ListaNodos*& cabeza);
NodoFamilia* buscar_por_id(ListaNodos* cabeza, int id);
ListaNodos* cargar_csv_a_lista(const std::string& ruta_csv);
NodoFamilia* construir_arbol_desde_lista(ListaNodos* cabeza);
void liberar_arbol_postorden(NodoFamilia* raiz);
void liberar_todos_nodos(ListaNodos*& cabeza);

bool esta_vivo(const NodoFamilia* nodo);
void imprimir_ficha_vivo(const NodoFamilia* nodo, int nivel);
void mostrar_linea_sucesion_vivos(NodoFamilia* raiz, int nivel = 0, ListaNodos* cabeza = nullptr);

bool no_puede_mandar(const NodoFamilia* nodo);
NodoFamilia* buscar_sucesor_disponible(NodoFamilia* subarbol, const NodoFamilia* excluido);
void aplicar_reglas_sucesion(NodoFamilia*& raiz, ListaNodos* cabeza);

NodoFamilia* buscar_nodo_en_arbol(NodoFamilia* raiz, int id);
bool editar_nodo_familia(ListaNodos* cabeza, int id);
void mostrar_menu_sucesion(NodoFamilia*& raiz, ListaNodos* cabeza);

bool guardar_lista_en_csv(const std::string& ruta_csv, ListaNodos* cabeza);

void mostrar_todos_los_familiares(ListaNodos* cabeza);

void sincronizar_enlaces_arbol(NodoFamilia*& raiz, ListaNodos* cabeza);
void imprimir_info_nodo_recorrido(const NodoFamilia* nodo);
void recorrido_preorden(NodoFamilia* raiz);
void recorrido_inorden(NodoFamilia* raiz);
void recorrido_postorden_impresion(NodoFamilia* raiz);
#endif