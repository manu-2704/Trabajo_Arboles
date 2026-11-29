# Trabajo_Arboles

## Estructura del proyecto
- `src/`: codigo fuente del proyecto.
- `bin/`: ejecutable compilado y archivos de datos (`.csv`).
- `README.md`: documentacion del proyecto.

## Reglas principales
- Carga de miembros desde `.csv` hacia un arbol binario (sin usar vectores).
- Visualizacion de la linea de sucesion actual (solo miembros vivos).
- Asignacion automatica de jefe por muerte, edad mayor a 70 o ingreso a prision.
- Edicion de datos de nodos (excepto `id` y `id_boss`).
- Ejecucion continua hasta que el usuario decida salir.

## Campos del archivo CSV (`datos_familia.csv`)

Cada fila representa a un miembro de la familia con las siguientes columnas:

- `id`: identificador numérico único de cada persona dentro del árbol/familia.
- `name`: nombre del miembro.
- `last_name`: apellido del miembro.
- `gender`: género de la persona (`H` para hombre o `M` para mujer).
- `age`: edad actual en años.
- `id_boss`: indica quién está por encima de esa persona.
- `is_dead`: indica si la persona falleció (`1` = sí, `0` = no).
- `in_jail`: indica si la persona está en prisión (`1` = sí, `0` = no).
- `was_boss`: indica si la persona fue jefe anteriormente (`1` = sí, `0` = no).
- `is_boss`: indica si la persona es el jefe actual (`1` = sí, `0` = no).

## Comando de compilacion
```powershell
g++ -std=c++17 src/main.cpp src/nodo_familia.cpp -o bin/sucesion.exe
```
## Ejecutar
```powershell
.\bin\sucesion.exe
```