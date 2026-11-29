# Auditoría - Sesión 17

## Objetivo
Comprobar los tipos de retorno y las rutas de control de las funciones.

## Fase 1: El Artesano
Se implementó manualmente la función diagnosticar_retorno().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| int con int y dos rutas | OK |
| void devuelve valor | OK |
| ruta sin retorno | OK |
| double acepta int | OK |
| int no acepta double | OK |
| cero rutas de ejecución | OK |

## Reporte crítico
Se comprobó que primero se debe validar la compatibilidad de tipos antes de revisar las rutas de retorno. También se deben controlar los valores NULL y los conteos incoherentes.

Un caso importante es cuando existe un tipo incompatible y además falta un retorno: debe reportarse primero el error de tipo.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se verificó la compatibilidad de tipos y el cumplimiento de las rutas de retorno.
