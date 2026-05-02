# Practicas AED en C (dockerizado)

Proyecto en C con resoluciones de enunciados de arboles y grafos.

## Enunciados detallados cubiertos

### Practica 1 - Arboles binarios
- Calculo de numero de nodos.
- Calculo de altura de arbol.
- Profundidad de un nodo.
- Altura y profundidad como operaciones del TAD en representaciones con referencia a padre.
- Nivel de desequilibrio del arbol.
- Verificacion de arbol pseudocompleto.
- Similitud estructural entre dos arboles.
- Construccion del arbol reflejado.
- Evaluacion de arbol de expresion.
- Representacion vectorial basada en recorrido inorden.

### Practica 2 - Grafos I
- Dijkstra inverso sobre matriz de costes.
- Calculo de pseudocentro y diametro asociado.
- Comprobacion de aciclicidad en grafo dirigido.
- Distancias minimas entre ciudades con Floyd.
- Dijkstra sobre listas de adyacencia.

### Practica 3 - Grafos II
- Viaje mas caro en DAG sin repetir ciudad.
- Laberinto NxN con movimientos ortogonales.
- Coste minimo total de distribucion desde almacen.
- Modelo de coste para distribucion de cemento.
- Mejor coste con tres medios de transporte.
- Mejor viaje combinado tren/autobus.
- Viaje con transbordos entre dos redes.
- Viaje con un solo transbordo.
- Viaje entre dos redes con coste de taxi.
- Viaje entre tres redes con coste de taxi.
- Archipielago con puentes y minimizacion de costes agregados.
- Mejor puente unico entre dos islas costeras.
- Mejor par de puentes minimo para tres islas.

### Practica 4 - Arboles generales, ABB y estructuras especiales
- Grado de arbol general.
- Profundidad de nodo en arbol general.
- Desequilibrio de arbol general.
- Poda de arbol general desde valor x.
- Eliminacion de subarbol en ABB.
- Conversion ABB -> arbol binario.
- Equilibrado de ABB por inorden + mediana.
- Union de conjuntos sobre ABB equilibrado.
- Interseccion de conjuntos sobre ABB equilibrado.
- Operador diamante de conjuntos sobre pertenencia.
- Eliminacion de valor en monticulo minimo.
- Validacion de monticulo min-max.
- Eliminacion logaritmica del maximo en monticulo min-max.
- Verificacion de arbol estrictamente ternario.
- Medicion de area negra en arbol cuaternario.

## Estructura

- include/aed.h: tipos y prototipos.
- src/aed.c: implementaciones.
- tests/main.c: pruebas de humo.
- Dockerfile y docker-compose.yml: ejecucion en contenedor.

## Compilacion local (Windows con gcc)

```powershell
if (!(Test-Path build)) { New-Item -ItemType Directory -Path build | Out-Null }
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude src/aed.c tests/main.c -o build/aed_practicas.exe -lm
./build/aed_practicas.exe
```

## Ejecucion con Docker

```powershell
docker compose build
docker compose run --rm aed
```
