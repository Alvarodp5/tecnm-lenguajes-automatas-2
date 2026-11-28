# Auditoría - Sesión 11

## Objetivo
Implementar una tabla hash con encadenamiento.

## Fase 1: El Artesano
Se implementó manualmente la función hash_djb2 y la inserción de símbolos.

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| hash_djb2("") | OK |
| hash_djb2("abc") | OK |
| Insertar x dos veces | OK |
| Dos claves, una cubeta | OK |
| Offset de beta en cadena | OK |
| Insertar en tabla NULL | OK |

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor.
Se comprobó el funcionamiento de la función hash,
la inserción de símbolos y el manejo de colisiones.
