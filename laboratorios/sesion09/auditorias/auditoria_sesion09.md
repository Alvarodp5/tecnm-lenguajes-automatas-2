# Auditoría - Sesión 09

## Objetivo
Implementar un formateador de diagnósticos con archivo, línea y columna.

## Fase 1: El Artesano
Se implementó manualmente la función reportar() en C.

Resultado: 4/4 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA,
respetando el contrato api_sesion09.h.

Resultado: 4/4 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| main.c:14:5 | OK |
| a.c:1:1 | OK |
| linea 0 | OK |
| cap=10 trunca | OK |

## Reporte crítico
Se comprobó que el formato del diagnóstico coincide
con el esperado. También se verificó que el buffer
respete su capacidad y termine correctamente.

## Conclusión
Las dos implementaciones superaron las cuatro pruebas
del auditor. Se comprobó el formato de errores y el
control de longitud del buffer.
