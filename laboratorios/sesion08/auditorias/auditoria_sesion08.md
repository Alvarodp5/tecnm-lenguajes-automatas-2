# Auditoría - Sesión 08

## Objetivo
Implementar las reglas de promoción y pérdida de tipos.

## Fase 1: El Artesano
Se implementaron manualmente las funciones promover(), hay_perdida() y nombre_tipo().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA, respetando el contrato api_sesion08.h.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| promover(CHAR,INT) | OK |
| promover(INT,FLOAT) | OK |
| promover(FLOAT,FLOAT) | OK |
| promover(ERROR,INT) | OK |
| hay_perdida(CHAR,INT) | OK |
| hay_perdida(INT,CHAR) | OK |

## Reporte crítico y caso límite
Se comprobó que la promoción entre tipos devuelve el tipo de mayor rango.
También se verificó el tratamiento del tipo de error y la detección de pérdida de información al convertir entre tipos.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor.
Se comprobó el funcionamiento de las reglas de promoción y pérdida de tipos.
