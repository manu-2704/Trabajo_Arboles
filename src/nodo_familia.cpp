#include "nodo_familia.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

void agregar_a_lista(ListaNodos*& cabeza, NodoFamilia* nodo) {
    ListaNodos* nuevo = new ListaNodos{nodo, nullptr};
    if (!cabeza) {
        cabeza = nuevo;
        return;
    }
    ListaNodos* actual = cabeza;
    while (actual->siguiente) {
        actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
}

void liberar_lista(ListaNodos*& cabeza) {
    while (cabeza) {
        ListaNodos* temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
    }
}

NodoFamilia* buscar_por_id(ListaNodos* cabeza, int id) {
    ListaNodos* actual = cabeza;
    while (actual) {
        if (actual->nodo && actual->nodo->id == id) {
            return actual->nodo;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

static int parse_int(const string& s) {
    try {
        return stoi(s);
    } catch (...) {
        return 0;
    }
}

ListaNodos* cargar_csv_a_lista(const string& ruta_csv) {
    ifstream archivo(ruta_csv);
    if (!archivo.is_open()) {
        cerr << "Error al abrir el archivo CSV: " << ruta_csv << "\n";
        return nullptr;
    }

    ListaNodos* cabeza = nullptr;
    string linea;
    bool es_encabezado = true;

    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }
        if (es_encabezado) {
            es_encabezado = false;
            continue;
        }

        stringstream ss(linea);
        string campo;
        NodoFamilia* n = new NodoFamilia();

        if (getline(ss, campo, ',')) n->id = parse_int(campo);
        if (getline(ss, campo, ',')) n->name = campo;
        if (getline(ss, campo, ',')) n->last_name = campo;
        if (getline(ss, campo, ',')) n->gender = campo.empty() ? 'H' : campo[0];
        if (getline(ss, campo, ',')) n->age = parse_int(campo);
        if (getline(ss, campo, ',')) n->id_boss = parse_int(campo);
        if (getline(ss, campo, ',')) n->is_dead = parse_int(campo);
        if (getline(ss, campo, ',')) n->in_jail = parse_int(campo);
        if (getline(ss, campo, ',')) n->was_boss = parse_int(campo);
        if (getline(ss, campo, ',')) n->is_boss = parse_int(campo);

        agregar_a_lista(cabeza, n);
    }

    archivo.close();
    return cabeza;
}

NodoFamilia* construir_arbol_desde_lista(ListaNodos* cabeza) {
    NodoFamilia* raiz = nullptr;
    ListaNodos* actual = cabeza;

    while (actual) {
        actual->nodo->jefe = nullptr;
        actual->nodo->primer_sucesor = nullptr;
        actual->nodo->segundo_sucesor = nullptr;
        actual = actual->siguiente;
    }

    actual = cabeza;
    while (actual) {
        NodoFamilia* hijo = actual->nodo;
        if (hijo->id_boss == 0 || hijo->id_boss == hijo->id) {
            if (!raiz) {
                raiz = hijo;
            }
        } else {
            NodoFamilia* padre = buscar_por_id(cabeza, hijo->id_boss);
            hijo->jefe = padre;
            if (padre) {
                if (!padre->primer_sucesor) {
                    padre->primer_sucesor = hijo;
                } else if (!padre->segundo_sucesor) {
                    padre->segundo_sucesor = hijo;
                }
            }
        }
        actual = actual->siguiente;
    }

    if (!raiz && cabeza) {
        raiz = cabeza->nodo;
    }
    return raiz;
}

void liberar_arbol_postorden(NodoFamilia* raiz) {
    if (!raiz) return;
    liberar_arbol_postorden(raiz->primer_sucesor);
    liberar_arbol_postorden(raiz->segundo_sucesor);
    delete raiz;
}

void liberar_todos_nodos(ListaNodos*& cabeza) {
    ListaNodos* actual = cabeza;
    while (actual) {
        NodoFamilia* n = actual->nodo;
        ListaNodos* sig = actual->siguiente;
        delete n;
        delete actual;
        actual = sig;
    }
    cabeza = nullptr;
}

bool esta_vivo(const NodoFamilia* nodo) {
    return nodo != nullptr && nodo->is_dead == 0;
}

void mostrar_linea_sucesion_vivos(NodoFamilia* raiz, int nivel) {
    if (!raiz) {
        return;
    }

    if (esta_vivo(raiz)) {
        for (int i = 0; i < nivel; ++i) {
            cout << "    ";
        }

        cout << "|-- [" << raiz->id << "] "
             << raiz->name << " " << raiz->last_name
             << " (" << raiz->gender << ", " << raiz->age << " anos)";

        if (raiz->is_boss == 1) {
            cout << " [JEFE ACTUAL]";
        } else if (raiz->was_boss == 1) {
            cout << " [EX-JEFE]";
        }

        if (raiz->in_jail == 1) {
            cout << " [EN PRISION]";
        }

        if (raiz->jefe) {
            cout << " (Jefe: " << raiz->jefe->name << " " << raiz->jefe->last_name << ")";
        }

        cout << "\n";
    }

    int siguiente_nivel = esta_vivo(raiz) ? nivel + 1 : nivel;
    mostrar_linea_sucesion_vivos(raiz->primer_sucesor, siguiente_nivel);
    mostrar_linea_sucesion_vivos(raiz->segundo_sucesor, siguiente_nivel);
}