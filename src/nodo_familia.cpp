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

void imprimir_ficha_vivo(const NodoFamilia* nodo, int nivel) {
    if (!nodo) {
        return;
    }

    if (esta_vivo(nodo)) {
        for (int i = 0; i < nivel; ++i) {
            cout << "    ";
        }

        cout << "|-- [" << nodo->id << "] "
             << nodo->name << " " << nodo->last_name
             << " (" << nodo->gender << ", " << nodo->age << " anos)";

        if (nodo->is_boss == 1) {
            cout << " [JEFE ACTUAL]";
        } else if (nodo->was_boss == 1) {
            cout << " [EX-JEFE]";
        }

        if (nodo->in_jail == 1) {
            cout << " [EN PRISION]";
        }

        if (nodo->jefe) {
            cout << " (Jefe: " << nodo->jefe->name << " " << nodo->jefe->last_name << ")";
        }

        cout << "\n";
    }
} 
    bool ya_se_imprimio_en_subarbol(const NodoFamilia* subarbol, const NodoFamilia* buscado) {
    if (!subarbol || !buscado) {
        return false;
    }
    if (subarbol == buscado) {
        return true;
    }
    return ya_se_imprimio_en_subarbol(subarbol->primer_sucesor, buscado) ||
           ya_se_imprimio_en_subarbol(subarbol->segundo_sucesor, buscado);
    }

    void mostrar_linea_sucesion_vivos(NodoFamilia* raiz, int nivel, ListaNodos* cabeza) {
    if (raiz) {
        if (esta_vivo(raiz)) {
            imprimir_ficha_vivo(raiz, nivel);
        }

        int siguiente_nivel = esta_vivo(raiz) ? nivel + 1 : nivel;
        mostrar_linea_sucesion_vivos(raiz->primer_sucesor, siguiente_nivel, nullptr);
        mostrar_linea_sucesion_vivos(raiz->segundo_sucesor, siguiente_nivel, nullptr);
    }

    if (nivel == 0 && cabeza) {
        ListaNodos* actual = cabeza;
        while (actual) {
            NodoFamilia* n = actual->nodo;
            if (n && esta_vivo(n) && !ya_se_imprimio_en_subarbol(raiz, n)) {
                imprimir_ficha_vivo(n, 0);
            }
            actual = actual->siguiente;
        }
    }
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
NodoFamilia* buscar_nodo_en_arbol(NodoFamilia* raiz, int id) {
    if (!raiz) {
        return nullptr;
    }
    if (raiz->id == id) {
        return raiz;
    }
    NodoFamilia* izq = buscar_nodo_en_arbol(raiz->primer_sucesor, id);
    if (izq) {
        return izq;
    }
    return buscar_nodo_en_arbol(raiz->segundo_sucesor, id);
}

bool editar_nodo_familia(ListaNodos* cabeza, int id) {
    NodoFamilia* objetivo = buscar_por_id(cabeza, id);
    if (!objetivo) {
        cout << "No se encontro ningun miembro con ID " << id << ".\n";
        return false;
    }

    int opcion = -1;
    do {
        cout << "\n--- Editando miembro [ID: " << objetivo->id
             << " | id_boss actual: " << objetivo->id_boss << "] ---\n";
        cout << "1. Nombre (" << objetivo->name << ")\n";
        cout << "2. Apellido (" << objetivo->last_name << ")\n";
        cout << "3. Genero (" << objetivo->gender << ")\n";
        cout << "4. Edad (" << objetivo->age << ")\n";
        cout << "5. Fallecido is_dead (" << objetivo->is_dead << ")\n";
        cout << "6. En prision in_jail (" << objetivo->in_jail << ")\n";
        cout << "7. Fue jefe was_boss (" << objetivo->was_boss << ")\n";
        cout << "8. Es jefe actual is_boss (" << objetivo->is_boss << ")\n";
        cout << "0. Terminar edicion de este miembro\n";
        cout << "Nota: 'id' e 'id_boss' no se pueden modificar directamente.\n";
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida.\n";
            opcion = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (opcion) {
            case 1:
                cout << "Nuevo nombre: ";
                getline(cin, objetivo->name);
                break;
            case 2:
                cout << "Nuevo apellido: ";
                getline(cin, objetivo->last_name);
                break;
            case 3: {
                char nuevo_genero;
                cout << "Nuevo genero (H / M): ";
                cin >> nuevo_genero;
                cin.ignore(10000, '\n');
                if (nuevo_genero == 'H' || nuevo_genero == 'h') {
                    objetivo->gender = 'H';
                } else if (nuevo_genero == 'M' || nuevo_genero == 'm') {
                    objetivo->gender = 'M';
                } else {
                    cout << "Genero no valido. Use H o M.\n";
                }
                break;
            }
            case 4: {
                int nueva_edad;
                cout << "Nueva edad: ";
                if (cin >> nueva_edad && nueva_edad >= 0) {
                    objetivo->age = nueva_edad;
                } else {
                    cin.clear();
                    cout << "Edad invalida.\n";
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 5: {
                int val;
                cout << "is_dead (0 = no, 1 = si): ";
                if (cin >> val && (val == 0 || val == 1)) {
                    objetivo->is_dead = val;
                } else {
                    cin.clear();
                    cout << "Valor invalido.\n";
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 6: {
                int val;
                cout << "in_jail (0 = no, 1 = si): ";
                if (cin >> val && (val == 0 || val == 1)) {
                    objetivo->in_jail = val;
                } else {
                    cin.clear();
                    cout << "Valor invalido.\n";
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 7: {
                int val;
                cout << "was_boss (0 = no, 1 = si): ";
                if (cin >> val && (val == 0 || val == 1)) {
                    objetivo->was_boss = val;
                } else {
                    cin.clear();
                    cout << "Valor invalido.\n";
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 8: {
                int val;
                cout << "is_boss (0 = no, 1 = si): ";
                if (cin >> val && (val == 0 || val == 1)) {
                    objetivo->is_boss = val;
                } else {
                    cin.clear();
                    cout << "Valor invalido.\n";
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 0:
                cout << "Edicion finalizada.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }
    } while (opcion != 0);

    return true;
}

void mostrar_menu_sucesion(NodoFamilia*& raiz, ListaNodos* cabeza) {
    int opcion = -1;
    do {
        cout << "\n================ MENU FAMILIA / SUCESION ================\n";
        cout << "1. Mostrar linea de sucesion actual (solo miembros vivos)\n";
        cout << "2. Aplicar / actualizar reglas de sucesion\n";
        cout << "3. Editar datos de un miembro (excepto id e id_boss)\n";
        cout << "4. Guardar cambios en datos_familia.csv\n";
        cout << "5. Mostrar recorridos del arbol (preorden, inorden, postorden)\n";
        cout << "0. Salir\n";
        cout << "Elija una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida.\n";
            opcion = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (opcion) {
            case 1:
                cout << "\n--- LINEA DE SUCESION ACTUAL (SOLO MIEMBROS VIVOS) ---\n\n";
                if (!raiz) {
                    cout << "El arbol esta vacio.\n";
                } else {
                    mostrar_linea_sucesion_vivos(raiz, 0, cabeza);
                }
                break;
            case 2:
                aplicar_reglas_sucesion(raiz, cabeza);
                cout << "\nReglas de sucesion actualizadas.\n";
                mostrar_linea_sucesion_vivos(raiz, 0, cabeza);
                break;
            case 3: {
                mostrar_todos_los_familiares(cabeza);
                int id_buscado;
                cout << "Ingrese el ID del miembro a editar: ";
                if (cin >> id_buscado) {
                    cin.ignore(10000, '\n');
                    if (editar_nodo_familia(cabeza, id_buscado)) {
                    aplicar_reglas_sucesion(raiz, cabeza);
                    cout << "\nSucesion reevaluada tras la edicion:\n";
                    mostrar_linea_sucesion_vivos(raiz, 0, cabeza);
                }
                } else {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "ID invalido.\n";
                }
                break;
            }
            case 5:
                cout << "\n--- RECORRIDOS DEL ARBOL ---\n";
                cout << "Preorden:\n";
                recorrido_preorden(raiz);
                cout << "\nInorden:\n";
                recorrido_inorden(raiz);
                cout << "\nPostorden:\n";
                recorrido_postorden_impresion(raiz);
                break;
            case 4:
                if (guardar_lista_en_csv("bin/datos_familia.csv", cabeza)) {
                    cout << "Cambios guardados exitosamente en bin/datos_familia.csv.\n";
                }
                break;
            case 0:
                cout << "Saliendo del programa y liberando memoria...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }      
    } while (opcion != 0);
}

bool guardar_lista_en_csv(const string& ruta_csv, ListaNodos* cabeza) {
    ofstream archivo(ruta_csv);
    if (!archivo.is_open()) {
        cerr << "Error al guardar el archivo CSV: " << ruta_csv << "\n";
        return false;
    }

    archivo << "id,name,last_name,gender,age,id_boss,is_dead,in_jail,was_boss,is_boss\n";

    ListaNodos* actual = cabeza;
    while (actual) {
        if (actual->nodo) {
            NodoFamilia* n = actual->nodo;
            archivo << n->id << ","
                    << n->name << ","
                    << n->last_name << ","
                    << n->gender << ","
                    << n->age << ","
                    << n->id_boss << ","
                    << n->is_dead << ","
                    << n->in_jail << ","
                    << n->was_boss << ","
                    << n->is_boss << "\n";
        }
        actual = actual->siguiente;
    }

    archivo.close();
    return true;
}
void mostrar_todos_los_familiares(ListaNodos* cabeza) {
    cout << "\n--- LISTA DE TODOS LOS FAMILIARES ---\n";
    if (!cabeza) {
        cout << "No hay familiares registrados.\n";
        return;
    }

    ListaNodos* actual = cabeza;
    while (actual) {
        if (actual->nodo) {
            NodoFamilia* n = actual->nodo;
            cout << "[" << n->id << "] "
                 << n->name << " " << n->last_name
                 << " | Genero: " << n->gender
                 << " | Edad: " << n->age
                 << " | id_boss: " << n->id_boss
                 << " | Vivo: " << (n->is_dead == 0 ? "Si" : "No")
                 << " | Prision: " << (n->in_jail == 1 ? "Si" : "No");

            if (n->is_boss == 1) {
                cout << " | [JEFE ACTUAL]";
            } else if (n->was_boss == 1) {
                cout << " | [EX-JEFE]";
            }
            cout << "\n";
        }
        actual = actual->siguiente;
    }
}

void sincronizar_enlaces_arbol(NodoFamilia*& raiz, ListaNodos* cabeza) {
    if (!cabeza) {
        raiz = nullptr;
        return;
    }

    ListaNodos* actual = cabeza;
    while (actual) {
        if (actual->nodo) {
            actual->nodo->jefe = nullptr;
            actual->nodo->primer_sucesor = nullptr;
            actual->nodo->segundo_sucesor = nullptr;
        }
        actual = actual->siguiente;
    }

    NodoFamilia* jefe_actual = nullptr;
    NodoFamilia* primera_raiz_posible = nullptr;

    actual = cabeza;
    while (actual) {
        NodoFamilia* n = actual->nodo;
        if (n) {
            if (!primera_raiz_posible) {
                primera_raiz_posible = n;
            }
            if (n->is_boss == 1 && !no_puede_mandar(n) && !jefe_actual) {
                jefe_actual = n;
            }
        }
        actual = actual->siguiente;
    }

    if (jefe_actual) {
        raiz = jefe_actual;
        raiz->id_boss = 0;
    } else if (!raiz || no_puede_mandar(raiz)) {
        raiz = primera_raiz_posible;
    }

    actual = cabeza;
    while (actual) {
        NodoFamilia* hijo = actual->nodo;
        if (hijo && hijo != raiz) {
            NodoFamilia* padre = buscar_por_id(cabeza, hijo->id_boss);
            if (!padre || padre == hijo) {
                padre = raiz;
                hijo->id_boss = raiz ? raiz->id : 0;
            }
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
}

void imprimir_info_nodo_recorrido(const NodoFamilia* nodo) {
    if (!nodo) return;
    cout << "[" << nodo->id << "] " << nodo->name << " " << nodo->last_name
         << " (Edad: " << nodo->age
         << ", Vivo: " << (nodo->is_dead == 0 ? "Si" : "No")
         << ", Prision: " << (nodo->in_jail == 1 ? "Si" : "No");
    if (nodo->is_boss == 1) {
        cout << ", JEFE";
    } else if (nodo->was_boss == 1) {
        cout << ", EX-JEFE";
    }
    cout << ")\n";
}

void recorrido_preorden(NodoFamilia* raiz) {
    if (!raiz) return;
    imprimir_info_nodo_recorrido(raiz);
    recorrido_preorden(raiz->primer_sucesor);
    recorrido_preorden(raiz->segundo_sucesor);
}

void recorrido_inorden(NodoFamilia* raiz) {
    if (!raiz) return;
    recorrido_inorden(raiz->primer_sucesor);
    imprimir_info_nodo_recorrido(raiz);
    recorrido_inorden(raiz->segundo_sucesor);
}

void recorrido_postorden_impresion(NodoFamilia* raiz) {
    if (!raiz) return;
    recorrido_postorden_impresion(raiz->primer_sucesor);
    recorrido_postorden_impresion(raiz->segundo_sucesor);
    imprimir_info_nodo_recorrido(raiz);
}