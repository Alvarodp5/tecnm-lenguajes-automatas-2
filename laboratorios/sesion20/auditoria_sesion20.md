# Auditoría - Sesión 20

## Objetivo
Implementar la resolución de nombres y el conteo de símbolos visibles.

## Fase 1: El Artesano
Se implementaron las funciones profundidad_de() y contar_visibles().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| Nombre en el ámbito actual | OK |
| Nombre dos niveles arriba | OK |
| Shadowing gana el interno | OK |
| Nombre no visible | OK |
| Visibles sin repetir | OK |
| Ámbito NULL | OK |

## Reporte crítico
Se verificó que el ámbito más cercano tiene prioridad cuando existen nombres repetidos. También se comprobó que los argumentos NULL se controlan correctamente.

Un caso importante fue el conteo de nombres repetidos en distintos ámbitos, ya que cada nombre debe contarse una sola vez.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó la búsqueda jerárquica, el shadowing y el conteo de símbolos visibles.
