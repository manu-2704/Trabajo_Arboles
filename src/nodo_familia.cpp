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

bool no_puede_mandar(const NodoFamilia* nodo) {
    if (!nodo) {
        return true;
    }
    return (nodo->is_dead == 1) || (nodo->age > 70) || (nodo->in_jail == 1);
}

NodoFamilia* buscar_sucesor_disponible(NodoFamilia* subarbol, const NodoFamilia* excluido) {
    if (!subarbol) {
        return nullptr;
    }

    if (subarbol != excluido && !no_puede_mandar(subarbol)) {
        return subarbol;
    }

    NodoFamilia* por_primero = buscar_sucesor_disponible(subarbol->primer_sucesor, excluido);
    if (por_primero) {
        return por_primero;
    }

    return buscar_sucesor_disponible(subarbol->segundo_sucesor, excluido);
}

static void desvincular_de_padre(NodoFamilia* hijo) {
    if (!hijo || !hijo->jefe) {
        return;
    }
    NodoFamilia* padre = hijo->jefe;
    if (padre->primer_sucesor == hijo) {
        padre->primer_sucesor = nullptr;
    } else if (padre->segundo_sucesor == hijo) {
        padre->segundo_sucesor = nullptr;
    }
    hijo->jefe = nullptr;
}

static void asignar_hijo_a_padre(NodoFamilia* padre, NodoFamilia* hijo) {
    if (!padre || !hijo || padre == hijo) {
        return;
    }
    desvincular_de_padre(hijo);
    hijo->jefe = padre;
    hijo->id_boss = padre->id;

    if (!padre->primer_sucesor) {
        padre->primer_sucesor = hijo;
    } else if (!padre->segundo_sucesor) {
        padre->segundo_sucesor = hijo;
    }
}

void aplicar_reglas_sucesion(NodoFamilia*& raiz, ListaNodos* cabeza) {
    if (!raiz || !cabeza) {
        return;
    }

    ListaNodos* actual = cabeza;
    while (actual) {
        NodoFamilia* candidato = actual->nodo;
        if (candidato && candidato->is_boss == 1 && no_puede_mandar(candidato)) {
            candidato->is_boss = 0;
            candidato->was_boss = 1;

            NodoFamilia* sucesor = buscar_sucesor_disponible(candidato->primer_sucesor, candidato);
            if (!sucesor) {
                sucesor = buscar_sucesor_disponible(candidato->segundo_sucesor, candidato);
            }
            if (!sucesor) {
                sucesor = buscar_sucesor_disponible(raiz, candidato);
            }

            if (sucesor) {
                NodoFamilia* jefe_anterior = candidato->jefe;
                NodoFamilia* primer_ant = candidato->primer_sucesor;
                NodoFamilia* segundo_ant = candidato->segundo_sucesor;

                if (primer_ant == sucesor) {
                    primer_ant = nullptr;
                }
                if (segundo_ant == sucesor) {
                    segundo_ant = nullptr;
                }

                desvincular_de_padre(sucesor);

                if (raiz == candidato) {
                    raiz = sucesor;
                    sucesor->jefe = nullptr;
                    sucesor->id_boss = 0;
                } else if (jefe_anterior) {
                    if (jefe_anterior->primer_sucesor == candidato) {
                        jefe_anterior->primer_sucesor = sucesor;
                    } else if (jefe_anterior->segundo_sucesor == candidato) {
                        jefe_anterior->segundo_sucesor = sucesor;
                    }
                    sucesor->jefe = jefe_anterior;
                    sucesor->id_boss = jefe_anterior->id;
                }

                candidato->primer_sucesor = nullptr;
                candidato->segundo_sucesor = nullptr;

                if (primer_ant) {
                    asignar_hijo_a_padre(sucesor, primer_ant);
                }
                if (segundo_ant) {
                    asignar_hijo_a_padre(sucesor, segundo_ant);
                }

                sucesor->is_boss = 1;
            }
        }
        actual = actual->siguiente;
    }

    bool hay_jefe = false;
    actual = cabeza;
    while (actual) {
        if (actual->nodo && actual->nodo->is_boss == 1) {
            hay_jefe = true;
            break;
        }
        actual = actual->siguiente;
    }

    if (!hay_jefe) {
        NodoFamilia* nuevo_jefe = buscar_sucesor_disponible(raiz, nullptr);
        if (nuevo_jefe) {
            nuevo_jefe->is_boss = 1;
            if (raiz != nuevo_jefe) {
                desvincular_de_padre(nuevo_jefe);
                nuevo_jefe->primer_sucesor = raiz;
                if (raiz) {
                    raiz->jefe = nuevo_jefe;
                    raiz->id_boss = nuevo_jefe->id;
                }
                raiz = nuevo_jefe;
                raiz->id_boss = 0;
            }
        }
    }
}