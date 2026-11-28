# Auditoría - Sesión 15

## Objetivo
Implementar push y pop de ámbitos enlazados.

## Fase 1: El Artesano
Se implementaron las funciones push_ambito() y pop_ambito().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| Nombre del ámbito nuevo | OK |
| Profundidad con dos push | OK |
| Pop devuelve el padre | OK |
| Pop sobre la raíz | OK |
| Push con padre NULL | OK |
| Profundidad tras pop | OK |

## Reporte crítico
Se verificó que pop_ambito() no debe liberar el ámbito raíz, ya que no fue reservado dinámicamente. También se comprobó que push_ambito() debe rechazar un padre NULL.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor.
Se comprobó la creación de ámbitos, el enlace con el padre y la liberación correcta al cerrar un bloque.
